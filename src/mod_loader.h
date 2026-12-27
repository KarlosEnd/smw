#pragma once

#include <string>
#include <vector>
#include "types.h"

// Metadata loaded from "mods/<mod_folder>/mod.json".
struct ModManifest {
    std::string id;
    std::string name;
    std::string version = "1.0.0";
    std::string author;
    std::string directory;
    std::string script; // Optional entry script relative to directory (e.g. "main.lua")
    int priority = 0;   // Higher priority loads later and overrides lower priority assets
    bool enabled = true;
    bool has_manifest = false;
};

// Pluggable scripting VM interface (ready for Lua / sol2 integration once
// Lua headers/libraries are added to third_party/).
class IScriptEngine {
public:
    virtual ~IScriptEngine() = default;
    virtual const char* Name() const = 0;
    virtual bool LoadModScript(const ModManifest& manifest, const std::string& script_path) = 0;
    virtual void Reset() = 0;
};

// Discovers, sorts, and loads mods from mods/ using manifest priority order:
//   - Audio overrides: mods/<mod>/audio/*.wav  (via SdlAudioBackend)
//   - PNG overrides:   mods/<mod>/gfx/*.png    (via HybridRenderBackend)
//   - Scripts:         manifest.script         (via registered IScriptEngine)
// Folders without mod.json are still discovered with default settings so
// asset-only mods work out of the box.
class ModLoader {
public:
    static void SetScriptEngine(IScriptEngine* engine);
    static IScriptEngine* GetScriptEngine();

    // Parse a mod.json string into out. Returns true if JSON parsed minimally.
    static bool ParseManifestJson(const std::string& json, ModManifest& out);

    // Returns true if the given path exists and is a directory.
    static bool DirectoryExists(const std::string& path);

    // Discover and load all enabled mods under mods_root.
    static size_t LoadAll(const std::string& mods_root = "mods");

    // Clear loaded mod list, reset script engine, and re-run LoadAll.
    static size_t ReloadAll(const std::string& mods_root = "mods");

    static const std::vector<ModManifest>& GetLoadedMods();
    static bool IsModLoaded(const std::string& id);
};
