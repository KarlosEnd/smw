#pragma once

#include <string>
#include <vector>
#include "types.h"

// Metadata loaded from "resourcepacks/<pack_folder>/pack.json"
// or "resourcepacks/mods/<mod_id>/pack.json".
struct ResourcePackManifest {
    std::string id;
    std::string name;
    std::string version = "1.0.0";
    std::string author;
    std::string description;
    std::string directory;
    int priority = 0;      // Fallback ordering when not listed in resourcepacks.json
    bool enabled = true;
    bool is_mod_pack = false;
    bool has_manifest = false;
    int apply_palettes_to_png = -1; // -1 = auto, 0 = false, 1 = true
    size_t audio_loaded = 0;
    size_t gfx_loaded = 0;
    bool palettes_loaded = false;
};

// Layered resource pack loader.
//
// Folder layout:
//   resourcepacks/
//     resourcepacks.json       # Optional { "order": ["pack_low", "pack_high"] }
//                              # Entries later/higher in "order" override earlier ones.
//     <pack_id>/
//       pack.json
//       sprites/player/{small,big,fire,cape}/*.png
//       sprites/enemies/*.png  (sprite_XX.png auto-overrides work automatically)
//       gfx_sheets/*.png
//       palettes/palettes.json
//       audio/sfx_ch1/*.wav
//       audio/sfx_ch2/*.wav
//       audio/sfx_ch3/*.wav
//       audio/music/*.wav
//     mods/
//       <mod_id>/              # Mod-specific resource packs (override base packs)
//         pack.json
//         sprites/...
//         audio/...
//
// Overall layering (lowest -> highest priority):
//   1. Vanilla fallback (smw_assets.dat + SPC700)
//   2. resourcepacks/<pack_id>/  (bottom -> top in resourcepacks.json)
//   3. resourcepacks/mods/<mod_id>/
//   4. mods/<mod_id>/            (loaded afterwards by ModLoader)
class ResourcePackManager {
public:
    static bool ParsePackJson(const std::string& json, ResourcePackManifest& out);
    static std::vector<std::string> ParseOrderJson(const std::string& json);

    // Discover and load all enabled base packs and mod resource packs.
    static size_t LoadAll(const std::string& packs_root = "resourcepacks");

    // Clear and reload all resource packs from packs_root.
    static size_t ReloadAll(const std::string& packs_root = "resourcepacks");

    static const std::vector<ResourcePackManifest>& GetLoadedPacks();
    static bool IsPackLoaded(const std::string& id);
};
