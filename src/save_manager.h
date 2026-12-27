#pragma once

#include <string>
#include <vector>
#include "types.h"

// Modern JSON-backed save data snapshot capturing player progression without
// relying on emulator save states. Lives alongside the legacy SRAM save system
// so existing gameplay remains 100% untouched.
struct SaveData {
    int version = 1;
    uint8 current_character = 0;
    uint8 lives = 4;
    uint8 coins = 0;
    uint8 power_up = 0;
    uint8 item_box = 0;
    uint8 current_level = 0;
    uint8 bonus_stars_mario = 0;
    uint8 bonus_stars_luigi = 0;
    uint32 score_mario = 0;
    uint32 score_luigi = 0;
    uint8 yoshi_carry_over = 0;
    uint8 yoshi_color = 0;
    std::vector<uint8> event_flags;        // 15 bytes (0x1F02..0x1F10)
    std::vector<uint8> level_tile_settings; // 96 bytes (0x1EA2..0x1F01)
};

struct SaveManager {
    // Capture current progression state from g_ram into SaveData.
    static SaveData CaptureCurrent();

    // Apply SaveData back into g_ram progression fields.
    static void Apply(const SaveData& data);

    // Serialize/deserialize JSON text.
    static std::string ToJson(const SaveData& data);
    static bool FromJson(const std::string& json, SaveData& out);

    // File helpers (e.g. "saves/save1.json").
    static bool SaveToFile(const std::string& path, const SaveData& data);
    static bool LoadFromFile(const std::string& path, SaveData& out);
    static bool SaveSlot(int slot);
    static bool LoadSlot(int slot);

    // Optional hook to auto-save JSON when a level is completed (uses EventSystem).
    static void InstallAutoSaveHook();
    static void SetAutoSaveEnabled(bool enabled);
    static bool IsAutoSaveEnabled();
};
