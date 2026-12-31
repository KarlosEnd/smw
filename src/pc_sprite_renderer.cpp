#include "pc_sprite_renderer.h"
#include "entity_manager.h"
#include "oam_buffer.h"
#include "sprite_state.h"
#include "snes/ppu.h"
#include "variables.h"
#include <cstring>

namespace {
    bool g_enabled = true;
    bool g_draw_list_ready = false;

    // Unlimited draw lists:
    // - g_captured_tiles: filled during ProcessNormalSprites() for slots 12..63.
    // - g_custom_tiles:   filled by native PC/mod sprite tile submissions.
    // - g_frame_tiles:    unified list consumed per scanline by PPU compositor.
    std::vector<PcSpriteTile> g_captured_tiles;
    std::vector<PcSpriteTile> g_custom_tiles;
    std::vector<PcSpriteTile> g_frame_tiles;
    uint8 g_bg_prio[224 * 256]{};

    // Temporary snapshot used to isolate slot >= 12 writes from oam_buf[0..127].
    bool g_in_capture = false;
    uint8 g_saved_oam[0x200];
    uint8 g_saved_sizes[0x80];

    static constexpr uint8 kSentinelX = 0x00;
    static constexpr uint8 kSentinelY = 0xF0;
    static constexpr uint8 kSentinelTile = 0xFF;
    static constexpr uint8 kSentinelFlags = 0x00;
    static constexpr uint8 kDefaultTileSize = 0x02;

    static const uint8 kSpriteSizes[8][2] = {
        {8, 16}, {8, 32}, {8, 64}, {16, 32},
        {16, 64}, {32, 64}, {16, 32}, {16, 32}
    };
}

void PcSpriteRenderer::SetEnabled(bool enabled) {
    g_enabled = enabled;
}

bool PcSpriteRenderer::IsEnabled() {
    return g_enabled;
}

bool PcSpriteRenderer::IsReady() {
    return g_draw_list_ready;
}

void PcSpriteRenderer::ClearCapturedTiles() {
    g_captured_tiles.clear();
    g_custom_tiles.clear();
}

void PcSpriteRenderer::ClearAll() {
    g_captured_tiles.clear();
    g_custom_tiles.clear();
    g_frame_tiles.clear();
    g_draw_list_ready = false;
    g_in_capture = false;
}

void PcSpriteRenderer::BeginSlotCapture(int32 /*slot*/) {
    if (!g_enabled || g_in_capture)
        return;
    g_in_capture = true;

    std::memcpy(g_saved_oam, g_ram + 0x200, sizeof(g_saved_oam));
    std::memcpy(g_saved_sizes, sprites.oamtile_size_buffer(), sizeof(g_saved_sizes));

    OamEnt* buf = oam_state.buf();
    for (int i = 0; i < 128; ++i) {
        buf[i].xpos = kSentinelX;
        buf[i].ypos = kSentinelY;
        buf[i].charnum = kSentinelTile;
        buf[i].flags = kSentinelFlags;
    }
    std::memset(sprites.oamtile_size_buffer(), kDefaultTileSize, sizeof(g_saved_sizes));
}

void PcSpriteRenderer::EndSlotCapture(int32 slot) {
    if (!g_in_capture)
        return;
    g_in_capture = false;

    // For custom Lua/Scripted entity slots, let vanilla routines execute their
    // exact state/physics/flip logic, but discard the legacy OAM tile output so
    // only the custom PNG/modern renderer draws the entity.
    if (!EntityManager::IsCustomEntitySlot(slot)) {
        const OamEnt* buf = oam_state.buf();
        const uint8* sizes = sprites.oamtile_size_buffer();
        for (int i = 0; i < 128; ++i) {
            const OamEnt& e = buf[i];
            if (e.ypos == kSentinelY)
                continue;
            if (e.xpos == kSentinelX && e.ypos == kSentinelY &&
                e.charnum == kSentinelTile && e.flags == kSentinelFlags)
                continue;

            const uint8 sz = sizes[i];
            int16 x = static_cast<int16>(e.xpos) | ((sz & 1) ? 0x100 : 0);
            if (x > 255)
                x -= 512;

            PcSpriteTile t;
            t.x = x;
            t.y = e.ypos;
            t.tile = e.charnum;
            t.flags = e.flags;
            t.size_large = (sz & 2) != 0;
            g_captured_tiles.push_back(t);
        }
    }

    std::memcpy(g_ram + 0x200, g_saved_oam, sizeof(g_saved_oam));
    std::memcpy(sprites.oamtile_size_buffer(), g_saved_sizes, sizeof(g_saved_sizes));
}

void PcSpriteRenderer::PushCustomTile(const PcSpriteTile& tile) {
    g_custom_tiles.push_back(tile);
}

void PcSpriteRenderer::BuildDrawList(const uint16* oam_words, const uint8* high_oam,
                                     uint8 oamaddl, bool oam_priority_rotation) {
    if (!g_enabled || !oam_words || !high_oam) {
        g_draw_list_ready = false;
        return;
    }

    g_frame_tiles.clear();
    g_frame_tiles.reserve(128 + g_captured_tiles.size() + g_custom_tiles.size());

    // 1. Standard 128 OAM entries in exact SNES priority order (player, Yoshi,
    //    HUD, slots 0..11, extended/bounce/minor/smoke/score sprites).
    uint8 index = oam_priority_rotation ? (oamaddl & 0xFE) : 0;
    for (int i = 0; i < 128; ++i) {
        const uint16 w0 = oam_words[index];
        const uint16 w1 = oam_words[index + 1];
        const uint8 hi = high_oam[index >> 3];
        const uint8 bit = index & 7;

        const uint8 y = static_cast<uint8>(w0 >> 8);
        if (y != 0xF0) {
            int16 x = static_cast<int16>(w0 & 0xFF) | static_cast<int16>(((hi >> bit) & 1) << 8);
            if (x > 255)
                x -= 512;

            PcSpriteTile t;
            t.x = x;
            t.y = y;
            t.tile = static_cast<uint8>(w1 & 0xFF);
            t.flags = static_cast<uint8>((w1 >> 8) & 0xFF);
            t.size_large = ((hi >> (bit + 1)) & 1) != 0;
            g_frame_tiles.push_back(t);
        }
        index += 2;
    }

    // 2. Extended dynamic vanilla sprite slots (12..63) — zero overwriting!
    if (!g_captured_tiles.empty()) {
        g_frame_tiles.insert(g_frame_tiles.end(), g_captured_tiles.begin(), g_captured_tiles.end());
    }

    // 3. Any custom PC sprite tiles submitted directly.
    if (!g_custom_tiles.empty()) {
        g_frame_tiles.insert(g_frame_tiles.end(), g_custom_tiles.begin(), g_custom_tiles.end());
    }

    g_draw_list_ready = true;
}

size_t PcSpriteRenderer::TotalTileCount() {
    return g_frame_tiles.size();
}

void PcSpriteRenderer::SetLinePriorities(int line, const uint16* bg_buf) {
    if (!bg_buf || line < 0 || line >= 224)
        return;
    uint8* dst = g_bg_prio + line * 256;
    for (int x = 0; x < 256; ++x) {
        dst[x] = static_cast<uint8>(bg_buf[x] >> 12);
    }
}

uint8 PcSpriteRenderer::GetPixelPriority(int x, int y) {
    if (x < 0 || x >= 256 || y < 0 || y >= 224)
        return 0;
    return g_bg_prio[y * 256 + x];
}

size_t PcSpriteRenderer::ExtraTileCount() {
    return g_captured_tiles.size() + g_custom_tiles.size();
}

bool PcSpriteRenderer_EvaluateLine(Ppu* ppu, int line) {
    if (!g_enabled || !g_draw_list_ready || !ppu)
        return false;

    const int obj_size_mode = ppu->obsel >> 5;
    const int obj_adr1 = (ppu->obsel & 0x07) << 13;
    const int obj_adr2 = (obj_adr1 + (((ppu->obsel & 0x18) + 8) << 9)) & 0x7FFF;
    const bool obj_interlace = (ppu->setini & 0x02) != 0;

    bool any_drawn = false;

    // NO 128-entry cap, NO 32-sprites/scanline cap, NO 34-slivers/scanline cap.
    for (const PcSpriteTile& t : g_frame_tiles) {
        const uint8 row_raw = static_cast<uint8>(line - t.y);
        const int sprite_size = kSpriteSizes[obj_size_mode][t.size_large ? 1 : 0];
        const int sprite_height = obj_interlace ? (sprite_size / 2) : sprite_size;
        if (row_raw >= sprite_height)
            continue;

        const int x = t.x;
        if (x <= -sprite_size || x >= 256)
            continue;

        int row = obj_interlace ? (row_raw * 2 + (ppu->evenFrame ? 0 : 1)) : row_raw;
        const bool h_flip = (t.flags & 0x40) != 0;
        const bool v_flip = (t.flags & 0x80) != 0;
        if (v_flip)
            row = sprite_size - 1 - row;

        const int obj_adr = (t.flags & 0x01) ? obj_adr2 : obj_adr1;
        const int pal = (t.flags >> 1) & 0x07;
        const int palette_base = 0x80 + 16 * pal;
        const int prio = SPRITE_PRIO_TO_PRIO((t.flags >> 4) & 0x03, (t.flags & 0x08) == 0);
        const PpuZbufType z = static_cast<PpuZbufType>(palette_base + (prio << 8));

        for (int col = 0; col < sprite_size; col += 8) {
            const int screen_x = col + x;
            if (screen_x <= -8 || screen_x >= 256)
                continue;

            const int used_col = h_flip ? (sprite_size - 1 - col) : col;
            const int used_tile = ((((t.tile >> 4) + (row >> 3)) << 4) |
                                   (((t.tile & 0x0F) + (used_col >> 3)) & 0x0F));
            const uint16* addr = &ppu->vram[(obj_adr + used_tile * 16 + (row & 0x07)) & 0x7FFF];
            const uint32 plane = addr[0] | (static_cast<uint32>(addr[8]) << 16);

            const int px_left = IntMax(-screen_x, 0);
            const int px_right = IntMin(256 - screen_x, 8);
            PpuZbufType* dst = ppu->objBuffer.data + screen_x + px_left;

            for (int px = px_left; px < px_right; ++px, ++dst) {
                const int shift = h_flip ? px : (7 - px);
                const uint32 bits = plane >> shift;
                const int pixel = ((bits >> 0) & 1) |
                                  ((bits >> 7) & 2) |
                                  ((bits >> 14) & 4) |
                                  ((bits >> 21) & 8);
                if (pixel != 0 && (dst[0] & 0xFF) == 0) {
                    dst[0] = static_cast<PpuZbufType>(z + pixel);
                    any_drawn = true;
                }
            }
        }
    }

    return any_drawn;
}
