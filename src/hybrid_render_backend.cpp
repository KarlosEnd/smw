#include "hybrid_render_backend.h"
#include "event_system.h"
#include "mirror.h"
#include "palette_manager.h"
#include "player.h"
#include "sprite.h"
#include "variables.h"
#include "smw_rtl.h"
#include "snes/snes.h"
#include "snes/ppu.h"
#include "third_party/stb/stb_image.h"
#include "oam_buffer.h"
#include "pc_sprite_renderer.h"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>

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
    player_poses_.clear();
    cape_frames_.clear();
    player_override_count_ = 0;
    current_layer_index_ = 0;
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

    std::string ReadTextFile(const fs::path& path) {
        std::ifstream f(path);
        if (!f) return {};
        std::ostringstream oss;
        oss << f.rdbuf();
        return oss.str();
    }

    size_t FindKeyVal(const std::string& json, const char* key, size_t start, size_t end) {
        std::string needle = std::string("\"") + key + "\"";
        size_t pos = json.find(needle, start);
        if (pos == std::string::npos || pos >= end) return std::string::npos;
        pos = json.find(':', pos + needle.size());
        if (pos == std::string::npos || pos >= end) return std::string::npos;
        ++pos;
        while (pos < end && (json[pos] == ' ' || json[pos] == '\t' || json[pos] == '\r' || json[pos] == '\n'))
            ++pos;
        return pos;
    }

    bool ExtractStringVal(const std::string& json, const char* key, size_t start, size_t end, std::string& out) {
        size_t pos = FindKeyVal(json, key, start, end);
        if (pos == std::string::npos || pos >= end || json[pos] != '"') return false;
        ++pos;
        std::string res;
        while (pos < end && json[pos] != '"') {
            if (json[pos] == '\\' && pos + 1 < end) ++pos;
            res.push_back(json[pos++]);
        }
        if (pos >= end || json[pos] != '"') return false;
        out = std::move(res);
        return true;
    }

    bool ExtractIntVal(const std::string& json, const char* key, size_t start, size_t end, int& out) {
        size_t pos = FindKeyVal(json, key, start, end);
        if (pos == std::string::npos || pos >= end) return false;
        char* ep = nullptr;
        long v = std::strtol(json.c_str() + pos, &ep, 0);
        if (ep == json.c_str() + pos) return false;
        out = static_cast<int>(v);
        return true;
    }

    bool ParseHexPose(const std::string& s, uint8& out_pose) {
        if (s.empty()) return false;
        char* ep = nullptr;
        unsigned long v = std::strtoul(s.c_str(), &ep, 16);
        if (ep == s.c_str() || v > 0xFF) return false;
        out_pose = static_cast<uint8>(v);
        return true;
    }

    bool FindMatchingBracket(const std::string& s, size_t open_pos, char open_ch, char close_ch, size_t& out_close) {
        int depth = 0;
        for (size_t i = open_pos; i < s.size(); ++i) {
            if (s[i] == open_ch) ++depth;
            else if (s[i] == close_ch) {
                --depth;
                if (depth == 0) {
                    out_close = i;
                    return true;
                }
            }
        }
        return false;
    }

    bool LoadRawPngToTexture(const fs::path& path, HybridRenderBackend::Texture& out_tex) {
        int w = 0, h = 0, comp = 0;
        unsigned char* raw = stbi_load(path.string().c_str(), &w, &h, &comp, 4);
        if (!raw || w <= 0 || h <= 0) {
            if (raw) stbi_image_free(raw);
            return false;
        }
        out_tex.width = w;
        out_tex.height = h;
        out_tex.argb.resize(static_cast<size_t>(w) * static_cast<size_t>(h));
        for (size_t i = 0; i < out_tex.argb.size(); ++i) {
            uint32 r = raw[i * 4 + 0];
            uint32 g = raw[i * 4 + 1];
            uint32 b = raw[i * 4 + 2];
            uint32 a = raw[i * 4 + 3];
            out_tex.argb[i] = (a << 24) | (r << 16) | (g << 8) | b;
        }
        stbi_image_free(raw);
        return true;
    }
}

size_t HybridRenderBackend::LoadPlayerSheetManifest(const std::string& manifest_path,
                                                    uint8 character, uint8 powerup) {
    fs::path mp(manifest_path);
    std::string json = ReadTextFile(mp);
    if (json.empty()) return 0;

    fs::path dir = mp.parent_path();
    int default_cell_w = 64, default_cell_h = 64, default_anchor_x = 24, default_anchor_y = 16;
    ExtractIntVal(json, "cell_width", 0, json.size(), default_cell_w);
    ExtractIntVal(json, "cell_height", 0, json.size(), default_cell_h);
    ExtractIntVal(json, "anchor_x", 0, json.size(), default_anchor_x);
    ExtractIntVal(json, "anchor_y", 0, json.size(), default_anchor_y);
    std::string facing_str = "right";
    ExtractStringVal(json, "facing", 0, json.size(), facing_str);
    bool facing_right = (facing_str != "left");

    size_t sheets_pos = FindKeyVal(json, "sheets", 0, json.size());
    if (sheets_pos == std::string::npos || json[sheets_pos] != '[') return 0;
    size_t sheets_end = 0;
    if (!FindMatchingBracket(json, sheets_pos, '[', ']', sheets_end)) return 0;

    size_t loaded = 0;
    std::error_code ec;
    size_t cur = sheets_pos + 1;
    while (cur < sheets_end) {
        size_t obj_open = json.find('{', cur);
        if (obj_open == std::string::npos || obj_open >= sheets_end) break;
        size_t obj_close = 0;
        if (!FindMatchingBracket(json, obj_open, '{', '}', obj_close)) break;

        std::string sheet_name, file_name;
        ExtractStringVal(json, "name", obj_open, obj_close, sheet_name);
        ExtractStringVal(json, "file", obj_open, obj_close, file_name);

        int sheet_cw = default_cell_w, sheet_ch = default_cell_h;
        int sheet_ax = default_anchor_x, sheet_ay = default_anchor_y;
        ExtractIntVal(json, "cell_width", obj_open, obj_close, sheet_cw);
        ExtractIntVal(json, "cell_height", obj_open, obj_close, sheet_ch);
        ExtractIntVal(json, "anchor_x", obj_open, obj_close, sheet_ax);
        ExtractIntVal(json, "anchor_y", obj_open, obj_close, sheet_ay);

        if (!file_name.empty()) {
            fs::path img_path = dir / file_name;
            if (fs::exists(img_path, ec) && fs::is_regular_file(img_path, ec)) {
                Texture strip;
                if (LoadRawPngToTexture(img_path, strip)) {
                    size_t frames_pos = FindKeyVal(json, "frames", obj_open, obj_close);
                    size_t frames_end = 0;
                    if (frames_pos != std::string::npos && json[frames_pos] == '[' &&
                        FindMatchingBracket(json, frames_pos, '[', ']', frames_end)) {
                        size_t fcur = frames_pos + 1;
                        while (fcur < frames_end) {
                            size_t fo = json.find('{', fcur);
                            if (fo == std::string::npos || fo >= frames_end) break;
                            size_t fc = 0;
                            if (!FindMatchingBracket(json, fo, '{', '}', fc)) break;

                            std::string pose_str;
                            int fx = 0, fy = 0, fw = sheet_cw, fh = sheet_ch;
                            int cape_var = -1;
                            ExtractStringVal(json, "pose", fo, fc, pose_str);
                            ExtractIntVal(json, "x", fo, fc, fx);
                            ExtractIntVal(json, "y", fo, fc, fy);
                            ExtractIntVal(json, "w", fo, fc, fw);
                            ExtractIntVal(json, "h", fo, fc, fh);
                            ExtractIntVal(json, "cape_variant", fo, fc, cape_var);

                            uint8 pose_id = 0;
                            if (ParseHexPose(pose_str, pose_id) && fw > 0 && fh > 0 &&
                                fx >= 0 && fy >= 0 &&
                                fx + fw <= strip.width && fy + fh <= strip.height) {
                                Texture frame_tex;
                                frame_tex.width = fw;
                                frame_tex.height = fh;
                                frame_tex.argb.resize(static_cast<size_t>(fw) * static_cast<size_t>(fh));
                                for (int row = 0; row < fh; ++row) {
                                    std::memcpy(
                                        frame_tex.argb.data() + static_cast<size_t>(row) * fw,
                                        strip.argb.data() + static_cast<size_t>(fy + row) * strip.width + fx,
                                        static_cast<size_t>(fw) * sizeof(uint32));
                                }
                                char key_buf[64];
                                std::snprintf(key_buf, sizeof(key_buf), "__player_c%u_p%u_%02x",
                                              static_cast<unsigned>(character),
                                              static_cast<unsigned>(powerup),
                                              static_cast<unsigned>(pose_id));
                                std::string tex_id(key_buf);
                                textures_[tex_id] = std::move(frame_tex);

                                uint32 pkey = MakePlayerPoseKey(character, powerup, pose_id);
                                if (player_poses_.find(pkey) == player_poses_.end())
                                    ++player_override_count_;
                                player_poses_[pkey] = PlayerPoseFrame{
                                    tex_id, sheet_ax, sheet_ay, facing_right, current_layer_index_, cape_var
                                };
                                ++loaded;
                            }
                            fcur = fc + 1;
                        }
                    }
                }
            }
        }
        cur = obj_close + 1;
    }

    // Optional animated cape sheet ("cape_anim") for Cape Mario / Cape Luigi (4 variants x 11 frames)
    size_t cape_pos = FindKeyVal(json, "cape_anim", 0, json.size());
    if (cape_pos != std::string::npos && json[cape_pos] == '{') {
        size_t cape_end = 0;
        if (FindMatchingBracket(json, cape_pos, '{', '}', cape_end)) {
            std::string cfile;
            int ccw = 40, cch = 40, cax = 16, cay = 16, variants = 4, fpv = 11;
            ExtractStringVal(json, "file", cape_pos, cape_end, cfile);
            ExtractIntVal(json, "cell_width", cape_pos, cape_end, ccw);
            ExtractIntVal(json, "cell_height", cape_pos, cape_end, cch);
            ExtractIntVal(json, "anchor_x", cape_pos, cape_end, cax);
            ExtractIntVal(json, "anchor_y", cape_end, cape_end, cay);
            ExtractIntVal(json, "variants", cape_pos, cape_end, variants);
            ExtractIntVal(json, "frames_per_variant", cape_pos, cape_end, fpv);

            // Parse optional variant_in_front boolean array
            bool in_front[8] = { false, false, true, false, false, false, false, false };
            size_t vf_pos = FindKeyVal(json, "variant_in_front", cape_pos, cape_end);
            if (vf_pos != std::string::npos && json[vf_pos] == '[') {
                size_t vf_end = 0;
                if (FindMatchingBracket(json, vf_pos, '[', ']', vf_end)) {
                    int idx = 0;
                    size_t p = vf_pos + 1;
                    while (p < vf_end && idx < 8) {
                        while (p < vf_end && (json[p] == ' ' || json[p] == ',' || json[p] == '\t' || json[p] == '\r' || json[p] == '\n'))
                            ++p;
                        if (p >= vf_end) break;
                        if (json.compare(p, 4, "true") == 0) { in_front[idx++] = true; p += 4; }
                        else if (json.compare(p, 5, "false") == 0) { in_front[idx++] = false; p += 5; }
                        else break;
                    }
                }
            }

            if (!cfile.empty() && ccw > 0 && cch > 0) {
                fs::path cpath = dir / cfile;
                if (fs::exists(cpath, ec) && fs::is_regular_file(cpath, ec)) {
                    Texture cstrip;
                    if (LoadRawPngToTexture(cpath, cstrip)) {
                        for (int v = 0; v < variants && (v + 1) * cch <= cstrip.height; ++v) {
                            for (int ci = 0; ci < fpv && (ci + 1) * ccw <= cstrip.width; ++ci) {
                                Texture ctex;
                                ctex.width = ccw;
                                ctex.height = cch;
                                ctex.argb.resize(static_cast<size_t>(ccw) * static_cast<size_t>(cch));
                                int sx = ci * ccw;
                                int sy = v * cch;
                                for (int row = 0; row < cch; ++row) {
                                    std::memcpy(
                                        ctex.argb.data() + static_cast<size_t>(row) * ccw,
                                        cstrip.argb.data() + static_cast<size_t>(sy + row) * cstrip.width + sx,
                                        static_cast<size_t>(ccw) * sizeof(uint32));
                                }
                                char ckey[64];
                                std::snprintf(ckey, sizeof(ckey), "__cape_c%u_v%d_f%d",
                                              static_cast<unsigned>(character), v, ci);
                                std::string tid(ckey);
                                textures_[tid] = std::move(ctex);
                                cape_frames_[MakeCapeFrameKey(character, v, static_cast<uint8>(ci))] = CapeAnimFrame{
                                    tid, cax, cay, in_front[v < 8 ? v : 0], facing_right, current_layer_index_
                                };
                            }
                        }
                    }
                }
            }
        }
    }

    return loaded;
}

size_t HybridRenderBackend::ApplyPaletteOverridesToLoadedPngs() {
    if (!PaletteManager::HasAnyOverride())
        return 0;

    size_t recolored = 0;
    for (const auto& kv : player_poses_) {
        uint8 character = static_cast<uint8>((kv.first >> 16) & 1);
        uint8 powerup = static_cast<uint8>((kv.first >> 8) & 3);
        const PlayerPoseFrame& pf = kv.second;
        auto it = textures_.find(pf.texture_id);
        if (it == textures_.end())
            continue;
        if (PaletteManager::RecolorPlayerArgb(character, powerup, pf.layer_index, it->second.argb))
            ++recolored;
    }
    for (const auto& kv : cape_frames_) {
        uint8 character = static_cast<uint8>((kv.first >> 16) & 1);
        const CapeAnimFrame& cf = kv.second;
        auto it = textures_.find(cf.texture_id);
        if (it == textures_.end())
            continue;
        if (PaletteManager::RecolorPlayerArgb(character, 2, cf.layer_index, it->second.argb))
            ++recolored;
    }
    if (recolored > 0) {
        printf("[HybridRenderBackend] Recolored %zu player/cape PNG frame(s) with active palette override(s)\n",
               recolored);
    }
    return recolored;
}

bool HybridRenderBackend::TryQueuePlayerOverlay() {
    if (player_override_count_ == 0)
        return false;

    uint8 character = player.current_character() & 1;
    uint8 powerup = player.current_power_up() & 3;
    uint8 pose = player.current_pose();
    auto it = player_poses_.find(MakePlayerPoseKey(character, powerup, pose));
    if (it == player_poses_.end())
        return false;

    // Respect SMW player hide mask (cutscenes, castle doors, pipes, etc.).
    const uint8 hide_mask = player.hide_player_tile_flags();
    if (hide_mask == 0xFF)
        return true; // Fully hidden; skip legacy draw too.
    if ((hide_mask & 0x0F) == 0x0F) {
        player.hide_player_tile_flags() >>= 4;
        return true;
    }

    const PlayerPoseFrame& pf = it->second;
    int32 sx = static_cast<int16>(player.on_screen_pos_x());
    int32 sy = static_cast<int16>(player.on_screen_pos_y());
    bool facing_right = (player.facing_direction() != 0);

    SpriteDrawCmd cmd;
    cmd.texture_id = pf.texture_id;
    cmd.x = sx - pf.anchor_x;
    cmd.y = sy - pf.anchor_y;
    cmd.layer = 120;
    cmd.flip_x = (facing_right != pf.exported_facing_right);
    SubmitSpriteOverlay(cmd);

    // Composite live animated cape frame when pose uses cape_image (0..10).
    if (powerup == 2 && pf.cape_variant >= 0 && !cape_frames_.empty()) {
        uint8 ci = player.cape_image();
        if (ci > 10) ci = 10;
        auto cit = cape_frames_.find(MakeCapeFrameKey(character, pf.cape_variant, ci));
        if (cit != cape_frames_.end()) {
            const CapeAnimFrame& cf = cit->second;
            SpriteDrawCmd ccmd;
            ccmd.texture_id = cf.texture_id;
            ccmd.x = sx - cf.anchor_x;
            ccmd.y = sy - cf.anchor_y;
            ccmd.layer = cf.in_front ? 121 : 119;
            ccmd.flip_x = (facing_right != cf.exported_facing_right);
            SubmitSpriteOverlay(ccmd);
        }
    }

    // Consume the 4 player hide bits just like PlayerGFXRt_00E45D does.
    player.hide_player_tile_flags() >>= 4;
    return true;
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

    size_t loaded = 0;
    fs::path root(sprites_dir);

    // 1. Load organized player sprite sheets: sprites/player/{mario,luigi}/{small,big,fire,cape}/sheet.json
    struct CharDef { const char* name; uint8 id; };
    struct FormDef { const char* name; uint8 id; };
    static const CharDef kChars[] = { { "mario", 0 }, { "luigi", 1 } };
    static const FormDef kForms[] = { { "small", 0 }, { "big", 1 }, { "cape", 2 }, { "fire", 3 } };

    for (const auto& ch : kChars) {
        for (const auto& fm : kForms) {
            fs::path sheet_json = root / "player" / ch.name / fm.name / "sheet.json";
            if (fs::exists(sheet_json, ec) && fs::is_regular_file(sheet_json, ec)) {
                size_t n = LoadPlayerSheetManifest(sheet_json.string(), ch.id, fm.id);
                if (n > 0) {
                    printf("[HybridRenderBackend]   Loaded %zu pose(s) from %s/%s/sheet.json (layer=%d)\n",
                           n, ch.name, fm.name, current_layer_index_);
                    loaded += n;
                }
            }
        }
    }

    // 2. Recursively load standalone PNGs (e.g. sprites/enemies/sprite_XX.png).
    //    Skip PNGs inside player/{mario,luigi}/{form}/ folders that already belong to sheet.json.
    std::vector<fs::path> files;
    for (const auto& entry : fs::recursive_directory_iterator(root, ec)) {
        if (entry.is_regular_file(ec) && IsPngExtension(entry.path()))
            files.push_back(entry.path());
    }
    std::sort(files.begin(), files.end());

    for (const auto& p : files) {
        if (fs::exists(p.parent_path() / "sheet.json", ec))
            continue;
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
                                          bool flip_x, bool flip_y, uint8 opacity,
                                          int8 ppu_priority, int render_scale) {
    if (!dst_pixels || tex.width <= 0 || tex.height <= 0 || w <= 0 || h <= 0 || opacity == 0)
        return;

    int x0 = std::max(0, x);
    int y0 = std::max(0, y);
    int x1 = std::min(dst_w, x + w);
    int y1 = std::min(dst_h, y + h);
    if (x0 >= x1 || y0 >= y1)
        return;

    const int scale = render_scale > 0 ? render_scale : 1;
    // Map SNES sprite priority tier (0..3) to PPU Mode 1 priority nibble (2, 6, 10, 14).
    const int sprite_prio_nibble = (ppu_priority >= 0 && ppu_priority <= 3)
                                       ? (ppu_priority * 4 + 2)
                                       : -1;

    for (int dy = y0; dy < y1; ++dy) {
        int sy = ((dy - y) * tex.height) / h;
        if (flip_y) sy = tex.height - 1 - sy;
        sy = std::clamp(sy, 0, tex.height - 1);

        uint32* dst_row = reinterpret_cast<uint32*>(dst_pixels + dy * dst_pitch);
        const uint32* src_row = tex.argb.data() + static_cast<size_t>(sy) * tex.width;
        const int log_y = dy / scale;

        for (int dx = x0; dx < x1; ++dx) {
            if (sprite_prio_nibble >= 0) {
                const uint8 bg_prio = PcSpriteRenderer::GetPixelPriority(dx / scale, log_y);
                if (bg_prio > sprite_prio_nibble)
                    continue;
            }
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

    for (size_t k = 0; k < SpritePool::Count(); ++k) {
        Sprite spr(static_cast<int32>(k));
        if (spr.current_status() < 8)
            continue;
        const std::string& tex_id = sprite_overrides_[spr.spriteid()];
        if (tex_id.empty())
            continue;

        SpriteDrawCmd cmd;
        cmd.texture_id = tex_id;
        cmd.x = static_cast<int32>(spr.xpos()) - cam_x;
        cmd.y = static_cast<int32>(spr.ypos()) - cam_y;
        cmd.layer = 100 + static_cast<int32>(k);
        SubmitSpriteOverlay(cmd);
    }
}

void HybridRenderBackend::UploadOAM(const uint8* oam_data, uint32 size) {
    // Keep g_ppu->oam mirrored for compatibility, and feed the unlimited PC sprite draw list.
    memcpy(g_ppu->oam, oam_data, size);
    RtlPpuWrite(OAMADDH, 0x80);
    RtlPpuWrite(OAMADDL, oam_state.mirror_address_lo());
    PcSpriteRenderer::BuildDrawList(g_ppu->oam, g_ppu->highOam, oam_state.mirror_address_lo(), true);
}

void HybridRenderBackend::DrawFrame() {
    SmwDrawPpuFrame();
}

void HybridRenderBackend::SubmitSpriteOverlay(const SpriteDrawCmd& cmd) {
    pending_overlays_.push_back(cmd);
}

void HybridRenderBackend::SetSpriteOverride(uint8 sprite_id, const std::string& texture_id) {
    if (sprite_overrides_[sprite_id] != texture_id) {
        if (sprite_overrides_[sprite_id].empty() && !texture_id.empty())
            ++sprite_override_count_;
        else if (!sprite_overrides_[sprite_id].empty() && texture_id.empty())
            --sprite_override_count_;
        sprite_overrides_[sprite_id] = texture_id;
    }
}

void HybridRenderBackend::ClearSpriteOverride(uint8 sprite_id) {
    if (!sprite_overrides_[sprite_id].empty()) {
        sprite_overrides_[sprite_id] = "";
        --sprite_override_count_;
    }
}

const char* HybridRenderBackend::GetSpriteOverride(uint8 sprite_id) const {
    return sprite_overrides_[sprite_id].c_str();
}

void HybridRenderBackend::FlushOverlays(uint8* dst_pixels, int dst_pitch,
                                        int dst_w, int dst_h, int render_scale) {
    if (pending_overlays_.empty())
        return;

    // Respect SNES INIDISP forced blank (bit 7) and brightness (bits 0..3) so PNG
    // overlays fade smoothly with level transitions, pipes, and deaths.
    uint8 brightness_scale = 255;
    if (g_ppu) {
        uint8 inidisp = g_ppu->inidisp;
        uint8 bright = inidisp & 0x0F;
        if ((inidisp & 0x80) != 0 || bright == 0) {
            pending_overlays_.clear();
            return;
        }
        if (bright < 15) {
            brightness_scale = static_cast<uint8>((bright * 255) / 15);
        }
    }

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
        uint8 eff_opacity = (brightness_scale == 255)
                                ? cmd.opacity
                                : static_cast<uint8>((static_cast<uint32>(cmd.opacity) * brightness_scale) / 255u);
        BlitTextureARGB(dst_pixels, dst_pitch, dst_w, dst_h,
                        *tex, cmd.x * scale, cmd.y * scale, w, h,
                        cmd.flip_x, cmd.flip_y, eff_opacity,
                        cmd.ppu_priority, scale);
    }
    pending_overlays_.clear();
}
