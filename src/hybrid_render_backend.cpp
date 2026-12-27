#include "hybrid_render_backend.h"
#include "event_system.h"
#include "mirror.h"
#include "sprite.h"
#include "variables.h"
#include "smw_rtl.h"
#include "snes/snes.h"
#include "snes/ppu.h"
#include "third_party/stb/stb_image.h"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <filesystem>

namespace fs = std::filesystem;

HybridRenderBackend& HybridRenderBackend::Instance() {
    static HybridRenderBackend instance;
    return instance;
}

void HybridRenderBackend::Initialize(const std::string& mods_root, bool auto_scan_mods) {
    if (auto_scan_mods) {
        size_t loaded = ReloadFromModsDir(mods_root);
        if (loaded > 0) {
            printf("[HybridRenderBackend] Loaded %zu custom PNG texture(s) from %s/ (%zu sprite auto-override(s))\n",
                   loaded, mods_root.c_str(), sprite_override_count_);
        }
    } else {
        ClearTextures();
    }
    if (!frame_hook_installed_) {
        frame_hook_installed_ = true;
        EventSystem::SubscribeFrameUpdate([this]() {
            QueueAutomaticSpriteOverlays();
        });
    }
    RenderManager::SetBackend(this);
}

size_t HybridRenderBackend::ReloadFromModsDir(const std::string& mods_root) {
    ClearTextures();
    return LoadTexturesFromModsDir(mods_root);
}

void HybridRenderBackend::ClearTextures() {
    textures_.clear();
    pending_overlays_.clear();
    for (auto& s : sprite_overrides_)
        s.clear();
    sprite_override_count_ = 0;
}

void HybridRenderBackend::RegisterSpriteOverrideIfApplicable(const std::string& texture_id) {
    unsigned id = 0;
    char trailing = '\0';
    if (std::sscanf(texture_id.c_str(), "sprite_%2x%c", &id, &trailing) == 1 && id <= 0xFF) {
        if (sprite_overrides_[id].empty())
            ++sprite_override_count_;
        sprite_overrides_[id] = texture_id;
    }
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
    RegisterSpriteOverrideIfApplicable(texture_id);
    return true;
}

namespace {
    bool IsPngExtension(const fs::path& p) {
        std::string ext = p.extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
        return ext == ".png";
    }
}

size_t HybridRenderBackend::LoadTexturesFromGfxDir(const std::string& gfx_dir) {
    std::error_code ec;
    if (!fs::exists(gfx_dir, ec) || !fs::is_directory(gfx_dir, ec))
        return 0;

    size_t loaded = 0;
    for (const auto& entry : fs::directory_iterator(gfx_dir, ec)) {
        if (!entry.is_regular_file(ec))
            continue;
        fs::path p = entry.path();
        if (!IsPngExtension(p))
            continue;
        std::string id = p.stem().string();
        if (LoadTexturePng(id, p.string()))
            ++loaded;
    }
    return loaded;
}

size_t HybridRenderBackend::LoadTexturesFromSpritesDir(const std::string& sprites_dir) {
    std::error_code ec;
    if (!fs::exists(sprites_dir, ec) || !fs::is_directory(sprites_dir, ec))
        return 0;

    fs::path root(sprites_dir);
    std::vector<fs::path> files;
    for (const auto& entry : fs::recursive_directory_iterator(root, ec)) {
        if (entry.is_regular_file(ec) && IsPngExtension(entry.path()))
            files.push_back(entry.path());
    }
    std::sort(files.begin(), files.end());

    size_t loaded = 0;
    for (const auto& p : files) {
        fs::path rel = fs::relative(p, root, ec);
        if (ec) {
            ec.clear();
            continue;
        }
        rel.replace_extension();
        std::string key = rel.generic_string();
        if (LoadTexturePng(key, p.string())) {
            ++loaded;
            std::string stem = p.stem().string();
            unsigned sprite_id = 0;
            char trailing = '\0';
            if (stem != key &&
                std::sscanf(stem.c_str(), "sprite_%2x%c", &sprite_id, &trailing) == 1 &&
                sprite_id <= 0xFF) {
                textures_[stem] = textures_[key];
                RegisterSpriteOverrideIfApplicable(stem);
            }
        }
    }
    return loaded;
}

size_t HybridRenderBackend::LoadTexturesFromGfxSheetsDir(const std::string& sheets_dir) {
    std::error_code ec;
    if (!fs::exists(sheets_dir, ec) || !fs::is_directory(sheets_dir, ec))
        return 0;

    size_t loaded = 0;
    for (const auto& entry : fs::directory_iterator(sheets_dir, ec)) {
        if (!entry.is_regular_file(ec))
            continue;
        fs::path p = entry.path();
        if (!IsPngExtension(p))
            continue;
        std::string key = "gfx_sheets/" + p.stem().string();
        if (LoadTexturePng(key, p.string()))
            ++loaded;
    }
    return loaded;
}

size_t HybridRenderBackend::LoadTexturesFromModsDir(const std::string& mods_root) {
    std::error_code ec;
    if (!fs::exists(mods_root, ec) || !fs::is_directory(mods_root, ec))
        return 0;

    size_t loaded = LoadTexturesFromGfxDir((fs::path(mods_root) / "gfx").string());
    for (const auto& entry : fs::directory_iterator(mods_root, ec)) {
        if (!entry.is_directory(ec))
            continue;
        loaded += LoadTexturesFromGfxDir((entry.path() / "gfx").string());
    }
    return loaded;
}

bool HybridRenderBackend::HasTexture(const std::string& texture_id) const {
    return textures_.find(texture_id) != textures_.end();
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

void HybridRenderBackend::QueueAutomaticSpriteOverlays() {
    if (sprite_override_count_ == 0)
        return;

    const int32 cam_x = static_cast<int32>(mirror.current_layer1_xpos());
    const int32 cam_y = static_cast<int32>(mirror.current_layer1_ypos());

    for (uint8 k = 0; k < 12; ++k) {
        Sprite spr(k);
        if (spr.current_status() < 8)
            continue;
        const std::string& tex_id = sprite_overrides_[spr.spriteid()];
        if (tex_id.empty())
            continue;

        SpriteDrawCmd cmd;
        cmd.texture_id = tex_id;
        cmd.x = static_cast<int32>(spr.xpos()) - cam_x;
        cmd.y = static_cast<int32>(spr.ypos()) - cam_y;
        cmd.layer = 100 + k;
        SubmitSpriteOverlay(cmd);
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

void HybridRenderBackend::FlushOverlays(uint8* dst_pixels, int dst_pitch,
                                        int dst_w, int dst_h, int render_scale) {
    if (pending_overlays_.empty())
        return;

    const int scale = render_scale > 0 ? render_scale : 1;

    std::stable_sort(pending_overlays_.begin(), pending_overlays_.end(),
                     [](const SpriteDrawCmd& a, const SpriteDrawCmd& b) {
                         return a.layer < b.layer;
                     });

    for (const auto& cmd : pending_overlays_) {
        const Texture* tex = FindTexture(cmd.texture_id);
        if (!tex)
            continue;
        int w = (cmd.w > 0 ? cmd.w : tex->width) * scale;
        int h = (cmd.h > 0 ? cmd.h : tex->height) * scale;
        BlitTextureARGB(dst_pixels, dst_pitch, dst_w, dst_h,
                        *tex, cmd.x * scale, cmd.y * scale, w, h,
                        cmd.flip_x, cmd.flip_y, cmd.opacity);
    }
    pending_overlays_.clear();
}
