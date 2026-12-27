#include "save_manager.h"
#include "variables.h"
#include "player.h"
#include "overworld.h"
#include "yoshi.h"
#include "misc_state.h"
#include "event_system.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>

namespace {
    constexpr size_t kEventFlagsSize = 15;
    constexpr size_t kLevelTileSettingsSize = 96;

    std::string FormatByteArray(const std::vector<uint8>& bytes) {
        std::ostringstream oss;
        oss << "[";
        for (size_t i = 0; i < bytes.size(); ++i) {
            if (i) oss << ",";
            oss << static_cast<unsigned>(bytes[i]);
        }
        oss << "]";
        return oss.str();
    }

    bool ExtractInt(const std::string& json, const char* key, int64_t& out) {
        std::string needle = std::string("\"") + key + "\"";
        size_t pos = json.find(needle);
        if (pos == std::string::npos) return false;
        pos = json.find(':', pos + needle.size());
        if (pos == std::string::npos) return false;
        ++pos;
        while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t' || json[pos] == '\r' || json[pos] == '\n'))
            ++pos;
        char* end = nullptr;
        out = std::strtoll(json.c_str() + pos, &end, 10);
        return end != json.c_str() + pos;
    }

    bool ExtractByteArray(const std::string& json, const char* key, std::vector<uint8>& out) {
        std::string needle = std::string("\"") + key + "\"";
        size_t pos = json.find(needle);
        if (pos == std::string::npos) return false;
        pos = json.find('[', pos + needle.size());
        if (pos == std::string::npos) return false;
        size_t end_bracket = json.find(']', pos + 1);
        if (end_bracket == std::string::npos) return false;
        out.clear();
        const char* cur = json.c_str() + pos + 1;
        const char* stop = json.c_str() + end_bracket;
        while (cur < stop) {
            while (cur < stop && (*cur == ' ' || *cur == ',' || *cur == '\t' || *cur == '\r' || *cur == '\n'))
                ++cur;
            if (cur >= stop) break;
            char* next = nullptr;
            long val = std::strtol(cur, &next, 10);
            if (next == cur) break;
            out.push_back(static_cast<uint8>(val & 0xFF));
            cur = next;
        }
        return true;
    }
}

SaveData SaveManager::CaptureCurrent() {
    SaveData d;
    d.version = 1;
    d.current_character = player.current_character();
    d.lives = player.current_life_count();
    d.coins = player.current_coin_count();
    d.power_up = player.current_power_up();
    d.item_box = player.current_item_box();
    d.current_level = overworld.level_number_lo();
    d.bonus_stars_mario = player.mario_bonus_stars();
    d.bonus_stars_luigi = player.luigi_bonus_stars();
    d.score_mario = static_cast<uint32>(player.mario_score_lo()) |
                    (static_cast<uint32>(player.mario_score_mid()) << 8) |
                    (static_cast<uint32>(player.mario_score_hi()) << 16);
    d.score_luigi = static_cast<uint32>(player.luigi_score_lo()) |
                    (static_cast<uint32>(player.luigi_score_mid()) << 8) |
                    (static_cast<uint32>(player.luigi_score_hi()) << 16);
    d.yoshi_carry_over = yoshi.carry_over_levels_flag();
    d.yoshi_color = yoshi.current_yoshi_color();

    d.event_flags.assign(overworld.event_flags(), overworld.event_flags() + kEventFlagsSize);
    d.level_tile_settings.assign(overworld.level_tile_settings(), overworld.level_tile_settings() + kLevelTileSettingsSize);
    return d;
}

void SaveManager::Apply(const SaveData& d) {
    player.current_character() = d.current_character;
    player.current_life_count() = d.lives;
    player.current_coin_count() = d.coins;
    player.current_power_up() = d.power_up;
    player.current_item_box() = d.item_box;
    overworld.level_number_lo() = d.current_level;
    player.mario_bonus_stars() = d.bonus_stars_mario;
    player.luigi_bonus_stars() = d.bonus_stars_luigi;
    player.mario_score_lo() = static_cast<uint8>(d.score_mario & 0xFF);
    player.mario_score_mid() = static_cast<uint8>((d.score_mario >> 8) & 0xFF);
    player.mario_score_hi() = static_cast<uint8>((d.score_mario >> 16) & 0xFF);
    player.luigi_score_lo() = static_cast<uint8>(d.score_luigi & 0xFF);
    player.luigi_score_mid() = static_cast<uint8>((d.score_luigi >> 8) & 0xFF);
    player.luigi_score_hi() = static_cast<uint8>((d.score_luigi >> 16) & 0xFF);
    yoshi.carry_over_levels_flag() = d.yoshi_carry_over;
    yoshi.current_yoshi_color() = d.yoshi_color;

    if (d.event_flags.size() == kEventFlagsSize)
        std::memcpy(overworld.event_flags(), d.event_flags.data(), kEventFlagsSize);
    if (d.level_tile_settings.size() == kLevelTileSettingsSize)
        std::memcpy(overworld.level_tile_settings(), d.level_tile_settings.data(), kLevelTileSettingsSize);
}

std::string SaveManager::ToJson(const SaveData& d) {
    std::ostringstream oss;
    oss << "{\n";
    oss << "  \"version\": " << d.version << ",\n";
    oss << "  \"current_character\": " << static_cast<unsigned>(d.current_character) << ",\n";
    oss << "  \"lives\": " << static_cast<unsigned>(d.lives) << ",\n";
    oss << "  \"coins\": " << static_cast<unsigned>(d.coins) << ",\n";
    oss << "  \"power_up\": " << static_cast<unsigned>(d.power_up) << ",\n";
    oss << "  \"item_box\": " << static_cast<unsigned>(d.item_box) << ",\n";
    oss << "  \"current_level\": " << static_cast<unsigned>(d.current_level) << ",\n";
    oss << "  \"bonus_stars_mario\": " << static_cast<unsigned>(d.bonus_stars_mario) << ",\n";
    oss << "  \"bonus_stars_luigi\": " << static_cast<unsigned>(d.bonus_stars_luigi) << ",\n";
    oss << "  \"score_mario\": " << d.score_mario << ",\n";
    oss << "  \"score_luigi\": " << d.score_luigi << ",\n";
    oss << "  \"yoshi_carry_over\": " << static_cast<unsigned>(d.yoshi_carry_over) << ",\n";
    oss << "  \"yoshi_color\": " << static_cast<unsigned>(d.yoshi_color) << ",\n";
    oss << "  \"event_flags\": " << FormatByteArray(d.event_flags) << ",\n";
    oss << "  \"level_tile_settings\": " << FormatByteArray(d.level_tile_settings) << "\n";
    oss << "}\n";
    return oss.str();
}

bool SaveManager::FromJson(const std::string& json, SaveData& out) {
    int64_t v = 0;
    if (ExtractInt(json, "version", v)) out.version = static_cast<int>(v);
    else return false;
    if (ExtractInt(json, "current_character", v)) out.current_character = static_cast<uint8>(v);
    if (ExtractInt(json, "lives", v)) out.lives = static_cast<uint8>(v);
    if (ExtractInt(json, "coins", v)) out.coins = static_cast<uint8>(v);
    if (ExtractInt(json, "power_up", v)) out.power_up = static_cast<uint8>(v);
    if (ExtractInt(json, "item_box", v)) out.item_box = static_cast<uint8>(v);
    if (ExtractInt(json, "current_level", v)) out.current_level = static_cast<uint8>(v);
    if (ExtractInt(json, "bonus_stars_mario", v)) out.bonus_stars_mario = static_cast<uint8>(v);
    if (ExtractInt(json, "bonus_stars_luigi", v)) out.bonus_stars_luigi = static_cast<uint8>(v);
    if (ExtractInt(json, "score_mario", v)) out.score_mario = static_cast<uint32>(v);
    if (ExtractInt(json, "score_luigi", v)) out.score_luigi = static_cast<uint32>(v);
    if (ExtractInt(json, "yoshi_carry_over", v)) out.yoshi_carry_over = static_cast<uint8>(v);
    if (ExtractInt(json, "yoshi_color", v)) out.yoshi_color = static_cast<uint8>(v);
    ExtractByteArray(json, "event_flags", out.event_flags);
    ExtractByteArray(json, "level_tile_settings", out.level_tile_settings);
    return true;
}

bool SaveManager::SaveToFile(const std::string& path, const SaveData& data) {
    std::ofstream f(path, std::ios::out | std::ios::trunc);
    if (!f) return false;
    f << ToJson(data);
    return f.good();
}

bool SaveManager::LoadFromFile(const std::string& path, SaveData& out) {
    std::ifstream f(path);
    if (!f) return false;
    std::ostringstream oss;
    oss << f.rdbuf();
    return FromJson(oss.str(), out);
}

bool SaveManager::SaveSlot(int slot) {
    char path[64];
    std::snprintf(path, sizeof(path), "saves/save%d.json", slot);
    return SaveToFile(path, CaptureCurrent());
}

bool SaveManager::LoadSlot(int slot) {
    char path[64];
    std::snprintf(path, sizeof(path), "saves/save%d.json", slot);
    SaveData data;
    if (!LoadFromFile(path, data)) return false;
    Apply(data);
    return true;
}

namespace {
    bool g_autosave_enabled = true;
    bool g_autosave_hook_installed = false;
}

void SaveManager::InstallAutoSaveHook() {
    if (g_autosave_hook_installed)
        return;
    g_autosave_hook_installed = true;
    EventSystem::SubscribeLevelComplete([](uint8 /*exit_action*/) {
        if (!g_autosave_enabled)
            return;
        int slot = static_cast<int>(misc.current_save_file()) + 1;
        if (slot < 1 || slot > 3)
            slot = 1;
        SaveSlot(slot);
    });
}

void SaveManager::SetAutoSaveEnabled(bool enabled) {
    g_autosave_enabled = enabled;
}

bool SaveManager::IsAutoSaveEnabled() {
    return g_autosave_enabled;
}
