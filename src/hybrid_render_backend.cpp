#include "hybrid_render_backend.h"
#include "variables.h"
#include "smw_rtl.h"
#include "snes/snes.h"
#include "snes/ppu.h"
#include "third_party/stb/stb_image.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>

namespace fs = std::filesystem;

HybridRenderBackend& HybridRenderBackend::Instance() {
    static HybridRenderBackend instance;
    return instance;
}

void HybridRenderBackend::Initialize(const std::string& mods_root) {
    textures_.clear();
    pending_overlays_.clear();
    size_t loaded = LoadTexturesFromModsDir(mods_root);
    if (loaded > 0) {
        printf("[HybridRenderBackend] Loaded %zu custom PNG texture(s) from %s/\n",
               loaded, mods_root.c_str());
    }
    RenderManager::SetBackend(this);
}

void HybridRenderBackend::ClearTextures() {
    textures_.clear();
    pending_overlays_.clear();
}

bool HybridRenderBackend::LoadTexturePng(const std::string& texture_id, const std::string& path) {
    int w = 0, h = 0, comp = 0;
    unsigned char* raw = stbi_load(path.c_str(), &w, &h, &comp, 4);
    if (!raw || w <= 0 || h <= 0) {
        printf("[HybridRenderBackend] Failed to load PNG '%s': %s\n",
               path.c_str(), stbi_failure_reason());
        if (raw) stbi_image_free(raw);
        return false;
    }

    Texture tex;
    tex.width = w;
    tex.height = h;
    tex.argb.resize(static_cast<size_t>(w) * static_cast<size_t>(h));
    for (size_t i = 0; i < tex.argb.size(); ++i) {
        uint32 r = raw[i * 4 + 0];
        uint32 g = raw[i * 4 + 1];
        uint32 b = raw[i * 4 + 2];
        uint32 a = raw[i * 4 + 3];
        tex.argb[i] = (a << 24) | (r << 16) | (g << 8) | b;
    }
    stbi_image_free(raw);

    textures_[texture_id] = std::move(tex);
    return true;
}

size_t HybridRenderBackend::LoadTexturesFromModsDir(const std::string& mods_root) {
    std::error_code ec;
    if (!fs::exists(mods_root, ec) || !fs::is_directory(mods_root, ec))
        return 0;

    std::vector<fs::path> gfx_dirs;
    fs::path direct_gfx = fs::path(mods_root) / "gfx";
    if (fs::exists(direct_gfx, ec) && fs::is_directory(direct_gfx, ec))
        gfx_dirs.push_back(direct_gfx);

    for (const auto& entry : fs::directory_iterator(mods_root, ec)) {
        if (!entry.is_directory(ec))
            continue;
        fs::path sub_gfx = entry.path() / "gfx";
        if (fs::exists(sub_gfx, ec) && fs::is_directory(sub_gfx, ec))
            gfx_dirs.push_back(sub_gfx);
    }

    size_t loaded = 0;
    for (const auto& dir : gfx_dirs) {
        for (const auto& entry : fs::directory_iterator(dir, ec)) {
            if (!entry.is_regular_file(ec))
                continue;
            fs::path p = entry.path();
            if (p.extension() != ".png" && p.extension() != ".PNG")
                continue;
            std::string id = p.stem().string();
            if (LoadTexturePng(id, p.string()))
                ++loaded;
        }
    }
    return loaded;
}

const HybridRenderBackend::Texture* HybridRenderBackend::FindTexture(const std::string& texture_id) const {
    auto it = textures_.find(texture_id);
    return it == textures_.end() ? nullptr : &it->second;
}

void HybridRenderBackend::BlitTextureARGB(uint8* dst_pixels, int dst_pitch, int dst_w, int dst_h,
                                          const Texture& tex, int x, int y, int w, int h,
                                          bool flip_x, bool flip_y, uint8 opacity) {
    if (!dst_pixels || tex.width <= 0 || tex.height <= 0 || w <= 0 || h <= 0 || opacity == 0)
        return;

    int x0 = std::max(0, x);
    int y0 = std::max(0, y);
    int x1 = std::min(dst_w, x + w);
    int y1 = std::min(dst_h, y + h);
    if (x0 >= x1 || y0 >= y1)
        return;

    for (int dy = y0; dy < y1; ++dy) {
        int sy = ((dy - y) * tex.height) / h;
        if (flip_y) sy = tex.height - 1 - sy;
        sy = std::clamp(sy, 0, tex.height - 1);

        uint32* dst_row = reinterpret_cast<uint32*>(dst_pixels + dy * dst_pitch);
        const uint32* src_row = tex.argb.data() + static_cast<size_t>(sy) * tex.width;

        for (int dx = x0; dx < x1; ++dx) {
            int sx = ((dx - x) * tex.width) / w;
            if (flip_x) sx = tex.width - 1 - sx;
            sx = std::clamp(sx, 0, tex.width - 1);

            uint32 src = src_row[sx];
            uint32 sa = ((src >> 24) & 0xFFu) * opacity / 255u;
            if (sa == 0)
                continue;
            if (sa >= 255u) {
                dst_row[dx] = src | 0xFF000000u;
                continue;
            }
            uint32 dst = dst_row[dx];
            uint32 inv = 255u - sa;
            uint32 r = (((src >> 16) & 0xFFu) * sa + ((dst >> 16) & 0xFFu) * inv) / 255u;
            uint32 g = (((src >> 8) & 0xFFu) * sa + ((dst >> 8) & 0xFFu) * inv) / 255u;
            uint32 b = ((src & 0xFFu) * sa + (dst & 0xFFu) * inv) / 255u;
            dst_row[dx] = 0xFF000000u | (r << 16) | (g << 8) | b;
        }
    }
}

void HybridRenderBackend::UploadOAM(const uint8* oam_data, uint32 size) {
    // Keep exact legacy PPU/OAM upload behavior.
    memcpy(g_ppu->oam, oam_data, size);
    RtlPpuWrite(OAMADDH, 0x80);
    RtlPpuWrite(OAMADDL, mirror_oamaddress_lo);
}

void HybridRenderBackend::DrawFrame() {
    SmwDrawPpuFrame();
}

void HybridRenderBackend::SubmitSpriteOverlay(const SpriteDrawCmd& cmd) {
    pending_overlays_.push_back(cmd);
}

void HybridRenderBackend::FlushOverlays(uint8* dst_pixels, int dst_pitch, int dst_w, int dst_h) {
    if (pending_overlays_.empty())
        return;

    std::stable_sort(pending_overlays_.begin(), pending_overlays_.end(),
                     [](const SpriteDrawCmd& a, const SpriteDrawCmd& b) {
                         return a.layer < b.layer;
                     });

    for (const auto& cmd : pending_overlays_) {
        const Texture* tex = FindTexture(cmd.texture_id);
        if (!tex)
            continue;
        BlitTextureARGB(dst_pixels, dst_pitch, dst_w, dst_h,
                        *tex, cmd.x, cmd.y, tex->width, tex->height,
                        cmd.flip_x, cmd.flip_y, 255);
    }
    pending_overlays_.clear();
}
