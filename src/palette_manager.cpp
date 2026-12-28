#include "palette_manager.h"
#include "assets/smw_assets.h"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <unordered_map>

namespace fs = std::filesystem;

namespace {
    struct PaletteEntry {
        std::vector<uint16> bgr555;
        std::vector<uint32> argb;
        bool overridden = false;
        int layer_index = -1;
        PaletteManager::ApplyPngMode png_mode = PaletteManager::ApplyPngMode::Auto;
    };

    struct PaletteState {
        std::array<PaletteEntry, 4> player_slots{};
        std::array<uint16, 40> player_combined{};
        bool any_player_override = false;

        PaletteEntry sky;
        PaletteEntry sprites_global;
        PaletteEntry foreground_global;
        PaletteEntry background_global;
        PaletteEntry objects_global;
        PaletteEntry layer3;

        bool any_override = false;
        bool has_global_mode = false;
        PaletteManager::ApplyPngMode global_mode = PaletteManager::ApplyPngMode::Auto;
    };

    PaletteState g_pal;

    std::string ReadTextFile(const fs::path& path) {
        std::ifstream f(path);
        if (!f) return {};
        std::ostringstream oss;
        oss << f.rdbuf();
        return oss.str();
    }

    size_t FindScopedKey(const std::string& json, const char* key, size_t start, size_t end) {
        std::string needle = std::string("\"") + key + "\"";
        size_t pos = json.find(needle, start);
        if (pos == std::string::npos || pos >= end)
            return std::string::npos;
        pos = json.find(':', pos + needle.size());
        if (pos == std::string::npos || pos >= end)
            return std::string::npos;
        ++pos;
        while (pos < end && (json[pos] == ' ' || json[pos] == '\t' || json[pos] == '\r' || json[pos] == '\n'))
            ++pos;
        return pos;
    }

    bool ExtractBoolScoped(const std::string& json, const char* key, size_t start, size_t end, bool& out) {
        size_t pos = FindScopedKey(json, key, start, end);
        if (pos == std::string::npos || pos >= end) return false;
        if (json.compare(pos, 4, "true") == 0) {
            out = true;
            return true;
        }
        if (json.compare(pos, 5, "false") == 0) {
            out = false;
            return true;
        }
        return false;
    }

    bool ParseHexColor(const std::string& s, uint8& r, uint8& g, uint8& b) {
        size_t i = 0;
        if (i < s.size() && s[i] == '#')
            ++i;
        if (s.size() - i < 6)
            return false;
        unsigned val = 0;
        if (std::sscanf(s.c_str() + i, "%6x", &val) != 1)
            return false;
        r = static_cast<uint8>((val >> 16) & 0xFF);
        g = static_cast<uint8>((val >> 8) & 0xFF);
        b = static_cast<uint8>(val & 0xFF);
        return true;
    }

    bool ExtractHexArray(const std::string& json, const char* key, size_t start, size_t end,
                         std::vector<uint16>& out_bgr, std::vector<uint32>& out_argb) {
        size_t pos = FindScopedKey(json, key, start, end);
        if (pos == std::string::npos || pos >= end)
            return false;
        size_t open = json.find('[', pos);
        if (open == std::string::npos || open >= end)
            return false;
        size_t close = json.find(']', open + 1);
        if (close == std::string::npos || close > end)
            return false;

        out_bgr.clear();
        out_argb.clear();
        size_t i = open + 1;
        while (i < close) {
            size_t q1 = json.find('"', i);
            if (q1 == std::string::npos || q1 >= close)
                break;
            size_t q2 = json.find('"', q1 + 1);
            if (q2 == std::string::npos || q2 >= close)
                break;
            std::string hex = json.substr(q1 + 1, q2 - q1 - 1);
            uint8 r = 0, g = 0, b = 0;
            if (ParseHexColor(hex, r, g, b)) {
                out_bgr.push_back(PaletteManager::RgbToBgr555(r, g, b));
                out_argb.push_back(0xFF000000u | (static_cast<uint32>(r) << 16) |
                                   (static_cast<uint32>(g) << 8) | static_cast<uint32>(b));
            }
            i = q2 + 1;
        }
        return !out_bgr.empty();
    }

    bool FindObjectRange(const std::string& json, const char* key, size_t& out_start, size_t& out_end) {
        size_t pos = FindScopedKey(json, key, 0, json.size());
        if (pos == std::string::npos || pos >= json.size() || json[pos] != '{')
            return false;
        int depth = 0;
        for (size_t i = pos; i < json.size(); ++i) {
            if (json[i] == '{') ++depth;
            else if (json[i] == '}') {
                --depth;
                if (depth == 0) {
                    out_start = pos;
                    out_end = i + 1;
                    return true;
                }
            }
        }
        return false;
    }

    void ApplySlot(PaletteEntry& entry, const std::vector<uint16>& bgr,
                   const std::vector<uint32>& argb, size_t max_count,
                   int layer_index, PaletteManager::ApplyPngMode mode) {
        if (bgr.empty()) return;
        size_t n = std::min(bgr.size(), max_count);
        entry.bgr555.assign(bgr.begin(), bgr.begin() + static_cast<std::ptrdiff_t>(n));
        entry.argb.assign(argb.begin(), argb.begin() + static_cast<std::ptrdiff_t>(n));
        entry.overridden = true;
        entry.layer_index = layer_index;
        entry.png_mode = mode;
        g_pal.any_override = true;
    }

    void RebuildCombinedPlayerPalette() {
        if (kPlayerPalettes) {
            std::memcpy(g_pal.player_combined.data(), kPlayerPalettes, 40 * sizeof(uint16));
        }
        g_pal.any_player_override = false;
        for (int s = 0; s < 4; ++s) {
            const auto& e = g_pal.player_slots[s];
            if (!e.overridden) continue;
            g_pal.any_player_override = true;
            size_t copy_n = std::min<size_t>(10, e.bgr555.size());
            std::memcpy(g_pal.player_combined.data() + s * 10, e.bgr555.data(), copy_n * sizeof(uint16));
        }
    }

    PaletteManager::PlayerPalSlot SlotForPlayer(uint8 character, uint8 powerup) {
        if (powerup == 3)
            return PaletteManager::PlayerPalSlot::Fire;
        return character == 1 ? PaletteManager::PlayerPalSlot::LuigiNormal
                              : PaletteManager::PlayerPalSlot::MarioNormal;
    }
}

uint32 PaletteManager::Bgr555ToArgb(uint16 w) {
    uint32 r5 = w & 0x1Fu;
    uint32 g5 = (w >> 5) & 0x1Fu;
    uint32 b5 = (w >> 10) & 0x1Fu;
    uint32 r = (r5 << 3) | (r5 >> 2);
    uint32 g = (g5 << 3) | (g5 >> 2);
    uint32 b = (b5 << 3) | (b5 >> 2);
    return 0xFF000000u | (r << 16) | (g << 8) | b;
}

uint16 PaletteManager::RgbToBgr555(uint8 r, uint8 g, uint8 b) {
    uint16 r5 = static_cast<uint16>(r >> 3) & 0x1F;
    uint16 g5 = static_cast<uint16>(g >> 3) & 0x1F;
    uint16 b5 = static_cast<uint16>(b >> 3) & 0x1F;
    return static_cast<uint16>(r5 | (g5 << 5) | (b5 << 10));
}

void PaletteManager::Reset() {
    g_pal = {};
}

void PaletteManager::SetGlobalApplyToPngMode(ApplyPngMode mode) {
    g_pal.has_global_mode = true;
    g_pal.global_mode = mode;
}

bool PaletteManager::LoadFromFile(const std::string& json_path, int layer_index,
                                  int pack_apply_to_png_override) {
    std::error_code ec;
    fs::path p(json_path);
    if (!fs::exists(p, ec) || !fs::is_regular_file(p, ec))
        return false;

    std::string json = ReadTextFile(p);
    if (json.find('{') == std::string::npos)
        return false;

    ApplyPngMode mode = ApplyPngMode::Auto;
    bool file_apply = false;
    if (ExtractBoolScoped(json, "apply_to_png", 0, json.size(), file_apply)) {
        mode = file_apply ? ApplyPngMode::Always : ApplyPngMode::Never;
    } else if (pack_apply_to_png_override == 1) {
        mode = ApplyPngMode::Always;
    } else if (pack_apply_to_png_override == 0) {
        mode = ApplyPngMode::Never;
    }

    size_t loaded_sections = 0;
    std::vector<uint16> bgr;
    std::vector<uint32> argb;

    // Player palettes object
    size_t ps = 0, pe = 0;
    if (FindObjectRange(json, "player", ps, pe)) {
        if (ExtractHexArray(json, "mario_normal", ps, pe, bgr, argb)) {
            ApplySlot(g_pal.player_slots[0], bgr, argb, 10, layer_index, mode);
            ++loaded_sections;
        }
        if (ExtractHexArray(json, "luigi_normal", ps, pe, bgr, argb)) {
            ApplySlot(g_pal.player_slots[1], bgr, argb, 10, layer_index, mode);
            ++loaded_sections;
        }
        if (ExtractHexArray(json, "fire", ps, pe, bgr, argb)) {
            ApplySlot(g_pal.player_slots[2], bgr, argb, 10, layer_index, mode);
            ++loaded_sections;
        }
        if (ExtractHexArray(json, "mario_extra", ps, pe, bgr, argb)) {
            ApplySlot(g_pal.player_slots[3], bgr, argb, 10, layer_index, mode);
            ++loaded_sections;
        }
        RebuildCombinedPlayerPalette();
    }

    // Global palettes
    if (ExtractHexArray(json, "sky", 0, json.size(), bgr, argb)) {
        ApplySlot(g_pal.sky, bgr, argb, 16, layer_index, mode);
        ++loaded_sections;
    }
    if (ExtractHexArray(json, "sprites_global", 0, json.size(), bgr, argb)) {
        ApplySlot(g_pal.sprites_global, bgr, argb, 84, layer_index, mode);
        ++loaded_sections;
    }
    if (ExtractHexArray(json, "foreground_global", 0, json.size(), bgr, argb)) {
        ApplySlot(g_pal.foreground_global, bgr, argb, 96, layer_index, mode);
        ++loaded_sections;
    }
    if (ExtractHexArray(json, "background_global", 0, json.size(), bgr, argb)) {
        ApplySlot(g_pal.background_global, bgr, argb, 96, layer_index, mode);
        ++loaded_sections;
    }
    if (ExtractHexArray(json, "objects_global", 0, json.size(), bgr, argb)) {
        ApplySlot(g_pal.objects_global, bgr, argb, 60, layer_index, mode);
        ++loaded_sections;
    }
    if (ExtractHexArray(json, "layer3", 0, json.size(), bgr, argb)) {
        ApplySlot(g_pal.layer3, bgr, argb, 16, layer_index, mode);
        ++loaded_sections;
    }

    if (loaded_sections > 0) {
        printf("[PaletteManager] Loaded %zu palette section(s) from '%s' (layer=%d, apply_to_png=%s)\n",
               loaded_sections, json_path.c_str(), layer_index,
               mode == ApplyPngMode::Always ? "always" : (mode == ApplyPngMode::Never ? "never" : "auto"));
    }
    return loaded_sections > 0;
}

const uint16* PaletteManager::GetPlayerPaletteOverride(int palette_offset_words) {
    if (!g_pal.any_player_override || palette_offset_words < 0 || palette_offset_words >= 40)
        return nullptr;
    int slot = palette_offset_words / 10;
    if (!g_pal.player_slots[slot].overridden)
        return nullptr;
    return g_pal.player_combined.data() + palette_offset_words;
}

const uint16* PaletteManager::GetSkyPalette() {
    return g_pal.sky.overridden && g_pal.sky.bgr555.size() >= 16 ? g_pal.sky.bgr555.data() : nullptr;
}

const uint16* PaletteManager::GetSpritesGlobalPalette() {
    return g_pal.sprites_global.overridden && g_pal.sprites_global.bgr555.size() >= 84
               ? g_pal.sprites_global.bgr555.data()
               : nullptr;
}

const uint16* PaletteManager::GetForegroundGlobalPalette() {
    return g_pal.foreground_global.overridden && g_pal.foreground_global.bgr555.size() >= 96
               ? g_pal.foreground_global.bgr555.data()
               : nullptr;
}

const uint16* PaletteManager::GetBackgroundGlobalPalette() {
    return g_pal.background_global.overridden && g_pal.background_global.bgr555.size() >= 96
               ? g_pal.background_global.bgr555.data()
               : nullptr;
}

const uint16* PaletteManager::GetObjectsGlobalPalette() {
    return g_pal.objects_global.overridden && g_pal.objects_global.bgr555.size() >= 60
               ? g_pal.objects_global.bgr555.data()
               : nullptr;
}

const uint16* PaletteManager::GetLayer3Palette() {
    return g_pal.layer3.overridden && g_pal.layer3.bgr555.size() >= 16
               ? g_pal.layer3.bgr555.data()
               : nullptr;
}

bool PaletteManager::HasAnyOverride() {
    return g_pal.any_override;
}

bool PaletteManager::HasPlayerSlotOverride(PlayerPalSlot slot) {
    int idx = static_cast<int>(slot);
    return idx >= 0 && idx < 4 && g_pal.player_slots[idx].overridden;
}

bool PaletteManager::RecolorPlayerArgb(uint8 character, uint8 powerup, int tex_layer_index,
                                       std::vector<uint32>& argb) {
    if (!g_pal.any_player_override || !kPlayerPalettes || argb.empty())
        return false;

    PlayerPalSlot slot = SlotForPlayer(character, powerup);
    int slot_idx = static_cast<int>(slot);
    const PaletteEntry& e = g_pal.player_slots[slot_idx];
    if (!e.overridden)
        return false;

    ApplyPngMode effective_mode = g_pal.has_global_mode ? g_pal.global_mode : e.png_mode;
    if (effective_mode == ApplyPngMode::Never)
        return false;
    if (effective_mode == ApplyPngMode::Auto && tex_layer_index > e.layer_index) {
        // PNG was provided in a higher layer without its own palette file: keep raw PNG colors.
        return false;
    }

    // Build exact color remap table: vanilla RGB -> new RGB
    std::unordered_map<uint32, uint32> remap;
    size_t n = std::min<size_t>(10, e.argb.size());
    for (size_t i = 0; i < n; ++i) {
        uint32 src_rgb = Bgr555ToArgb(kPlayerPalettes[slot_idx * 10 + i]) & 0x00FFFFFFu;
        uint32 dst_rgb = e.argb[i] & 0x00FFFFFFu;
        if (src_rgb != dst_rgb)
            remap[src_rgb] = dst_rgb;
    }
    if (remap.empty())
        return false;

    bool changed = false;
    for (uint32& px : argb) {
        uint32 a = px & 0xFF000000u;
        if (a == 0) continue;
        auto it = remap.find(px & 0x00FFFFFFu);
        if (it != remap.end()) {
            px = a | it->second;
            changed = true;
        }
    }
    return changed;
}
