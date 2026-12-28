#include "mod_loader.h"
#include "hybrid_render_backend.h"
#include "palette_manager.h"
#include "sdl_audio_backend.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

namespace {
    IScriptEngine* g_script_engine = nullptr;
    std::vector<ModManifest> g_loaded_mods;

    size_t FindKeyColon(const std::string& json, const char* key) {
        std::string needle = std::string("\"") + key + "\"";
        size_t pos = json.find(needle);
        if (pos == std::string::npos) return std::string::npos;
        pos = json.find(':', pos + needle.size());
        if (pos == std::string::npos) return std::string::npos;
        ++pos;
        while (pos < json.size() &&
               (json[pos] == ' ' || json[pos] == '\t' || json[pos] == '\r' || json[pos] == '\n')) {
            ++pos;
        }
        return pos;
    }

    bool ExtractString(const std::string& json, const char* key, std::string& out) {
        size_t pos = FindKeyColon(json, key);
        if (pos == std::string::npos || pos >= json.size() || json[pos] != '"')
            return false;
        ++pos;
        std::string result;
        while (pos < json.size() && json[pos] != '"') {
            if (json[pos] == '\\' && pos + 1 < json.size()) {
                ++pos;
            }
            result.push_back(json[pos++]);
        }
        if (pos >= json.size() || json[pos] != '"')
            return false;
        out = std::move(result);
        return true;
    }

    bool ExtractInt(const std::string& json, const char* key, int& out) {
        size_t pos = FindKeyColon(json, key);
        if (pos == std::string::npos) return false;
        char* end = nullptr;
        long val = std::strtol(json.c_str() + pos, &end, 10);
        if (end == json.c_str() + pos) return false;
        out = static_cast<int>(val);
        return true;
    }

    bool ExtractBool(const std::string& json, const char* key, bool& out) {
        size_t pos = FindKeyColon(json, key);
        if (pos == std::string::npos) return false;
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

    std::string ReadTextFile(const fs::path& path) {
        std::ifstream f(path);
        if (!f) return {};
        std::ostringstream oss;
        oss << f.rdbuf();
        return oss.str();
    }
}

void ModLoader::SetScriptEngine(IScriptEngine* engine) {
    g_script_engine = engine;
}

IScriptEngine* ModLoader::GetScriptEngine() {
    return g_script_engine;
}

bool ModLoader::ParseManifestJson(const std::string& json, ModManifest& out) {
    if (json.find('{') == std::string::npos)
        return false;
    ExtractString(json, "id", out.id);
    ExtractString(json, "name", out.name);
    ExtractString(json, "version", out.version);
    ExtractString(json, "author", out.author);
    ExtractString(json, "script", out.script);
    ExtractInt(json, "priority", out.priority);
    ExtractBool(json, "enabled", out.enabled);
    return true;
}

bool ModLoader::DirectoryExists(const std::string& path) {
    std::error_code ec;
    return fs::exists(path, ec) && fs::is_directory(path, ec);
}

size_t ModLoader::LoadAll(const std::string& mods_root) {
    g_loaded_mods.clear();

    std::error_code ec;
    if (!fs::exists(mods_root, ec) || !fs::is_directory(mods_root, ec))
        return 0;

    // Load loose top-level overrides (mods/audio/, mods/gfx/, mods/sprites/) first with lowest priority.
    size_t loose_audio = SdlAudioBackend::Instance().LoadOverridesFromAudioDir((fs::path(mods_root) / "audio").string());
    size_t loose_gfx = HybridRenderBackend::Instance().LoadTexturesFromGfxDir((fs::path(mods_root) / "gfx").string());
    loose_gfx += HybridRenderBackend::Instance().LoadTexturesFromSpritesDir((fs::path(mods_root) / "sprites").string());
    if (loose_audio > 0 || loose_gfx > 0) {
        printf("[ModLoader] Loaded loose overrides (%zu audio, %zu gfx)\n", loose_audio, loose_gfx);
    }

    std::vector<ModManifest> discovered;
    for (const auto& entry : fs::directory_iterator(mods_root, ec)) {
        if (!entry.is_directory(ec))
            continue;
        std::string folder = entry.path().filename().string();
        if (folder == "audio" || folder == "gfx")
            continue;

        ModManifest manifest;
        manifest.id = folder;
        manifest.name = folder;
        manifest.directory = entry.path().string();

        fs::path manifest_path = entry.path() / "mod.json";
        if (fs::exists(manifest_path, ec) && fs::is_regular_file(manifest_path, ec)) {
            std::string json = ReadTextFile(manifest_path);
            if (ParseManifestJson(json, manifest)) {
                manifest.has_manifest = true;
                if (manifest.id.empty()) manifest.id = folder;
                if (manifest.name.empty()) manifest.name = manifest.id;
            } else {
                printf("[ModLoader] Warning: failed to parse '%s'\n", manifest_path.string().c_str());
            }
        }
        discovered.push_back(std::move(manifest));
    }

    // Load lower priority first so higher priority mods cleanly override earlier ones.
    std::stable_sort(discovered.begin(), discovered.end(),
                     [](const ModManifest& a, const ModManifest& b) {
                         if (a.priority != b.priority)
                             return a.priority < b.priority;
                         return a.id < b.id;
                     });

    int next_layer = HybridRenderBackend::Instance().CurrentLayerIndex();
    if (next_layer <= 0) next_layer = 1;

    for (auto& m : discovered) {
        if (!m.enabled) {
            printf("[ModLoader] Skipping disabled mod '%s'\n", m.id.c_str());
            continue;
        }

        fs::path dir(m.directory);
        HybridRenderBackend::Instance().SetCurrentLayerIndex(next_layer);
        size_t wavs = SdlAudioBackend::Instance().LoadOverridesFromAudioDir((dir / "audio").string());
        size_t pngs = HybridRenderBackend::Instance().LoadTexturesFromGfxDir((dir / "gfx").string());
        pngs += HybridRenderBackend::Instance().LoadTexturesFromSpritesDir((dir / "sprites").string());
        PaletteManager::LoadFromFile((dir / "palettes" / "palettes.json").string(), next_layer);
        PaletteManager::LoadFromFile((dir / "palettes.json").string(), next_layer);
        ++next_layer;

        if (!m.script.empty()) {
            fs::path script_path = dir / m.script;
            if (!fs::exists(script_path, ec)) {
                printf("[ModLoader] Mod '%s' script not found: %s\n",
                       m.id.c_str(), script_path.string().c_str());
            } else if (g_script_engine) {
                if (!g_script_engine->LoadModScript(m, script_path.string())) {
                    printf("[ModLoader] Script engine '%s' failed to load '%s'\n",
                           g_script_engine->Name(), script_path.string().c_str());
                }
            } else {
                printf("[ModLoader] Mod '%s' declares script '%s' (no Lua runtime linked yet; assets still loaded)\n",
                       m.id.c_str(), m.script.c_str());
            }
        }

        printf("[ModLoader] Loaded mod '%s' v%s (priority=%d, %zu audio, %zu gfx)\n",
               m.name.c_str(), m.version.c_str(), m.priority, wavs, pngs);
        g_loaded_mods.push_back(std::move(m));
    }

    return g_loaded_mods.size();
}

size_t ModLoader::ReloadAll(const std::string& mods_root) {
    if (g_script_engine)
        g_script_engine->Reset();
    SdlAudioBackend::Instance().Clear();
    HybridRenderBackend::Instance().ClearTextures();
    return LoadAll(mods_root);
}

const std::vector<ModManifest>& ModLoader::GetLoadedMods() {
    return g_loaded_mods;
}

bool ModLoader::IsModLoaded(const std::string& id) {
    for (const auto& m : g_loaded_mods) {
        if (m.id == id)
            return true;
    }
    return false;
}
