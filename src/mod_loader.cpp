#include "mod_loader.h"
#include "hybrid_render_backend.h"
#include "palette_manager.h"
#include "sdl_audio_backend.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>

namespace fs = std::filesystem;

namespace {
    IScriptEngine* g_script_engine = nullptr;
    std::vector<ModManifest> g_loaded_mods;
    std::vector<ModManifest> g_all_mods;
    std::set<std::string> g_enabled_ids;
    bool g_config_loaded = false;
    bool g_is_reloading = false;
    std::string g_last_mods_root = "mods";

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

    bool ExtractStringArray(const std::string& json, const char* key, std::set<std::string>& out) {
        size_t pos = FindKeyColon(json, key);
        if (pos == std::string::npos || pos >= json.size() || json[pos] != '[')
            return false;
        out.clear();
        ++pos;
        while (pos < json.size()) {
            while (pos < json.size() &&
                   (json[pos] == ' ' || json[pos] == '\t' || json[pos] == '\r' || json[pos] == '\n' || json[pos] == ',')) {
                ++pos;
            }
            if (pos >= json.size() || json[pos] == ']')
                break;
            if (json[pos] != '"')
                break;
            ++pos;
            std::string item;
            while (pos < json.size() && json[pos] != '"') {
                if (json[pos] == '\\' && pos + 1 < json.size()) {
                    ++pos;
                }
                item.push_back(json[pos++]);
            }
            if (pos < json.size() && json[pos] == '"') {
                ++pos;
                if (!item.empty())
                    out.insert(std::move(item));
            }
        }
        return true;
    }

    std::string ReadTextFile(const fs::path& path) {
        std::ifstream f(path);
        if (!f) return {};
        std::ostringstream oss;
        oss << f.rdbuf();
        return oss.str();
    }

    bool LoadConfigInternal(const std::string& mods_root) {
        g_last_mods_root = mods_root;
        fs::path cfg_path = fs::path(mods_root) / "mods_config.json";
        std::error_code ec;
        if (!fs::exists(cfg_path, ec) || !fs::is_regular_file(cfg_path, ec)) {
            g_config_loaded = false;
            return false;
        }
        std::string json = ReadTextFile(cfg_path);
        if (!ExtractStringArray(json, "enabled", g_enabled_ids)) {
            g_config_loaded = false;
            return false;
        }
        g_config_loaded = true;
        return true;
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
    // Note: "enabled" is intentionally NOT read from mod.json anymore;
    // it lives centrally in mods/mods_config.json.
    return true;
}

bool ModLoader::DirectoryExists(const std::string& path) {
    std::error_code ec;
    return fs::exists(path, ec) && fs::is_directory(path, ec);
}

std::vector<ModManifest> ModLoader::DiscoverAll(const std::string& mods_root) {
    std::vector<ModManifest> discovered;
    std::error_code ec;
    if (!fs::exists(mods_root, ec) || !fs::is_directory(mods_root, ec))
        return discovered;

    bool has_cfg = LoadConfigInternal(mods_root);

    for (const auto& entry : fs::directory_iterator(mods_root, ec)) {
        if (!entry.is_directory(ec))
            continue;
        std::string folder = entry.path().filename().string();
        if (folder == "audio" || folder == "gfx" || folder == "sprites")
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

    if (!has_cfg) {
        // First run without mods_config.json: enable all discovered mods and persist.
        g_enabled_ids.clear();
        for (const auto& m : discovered)
            g_enabled_ids.insert(m.id);
        g_config_loaded = true;
        SaveConfig(mods_root);
    }

    for (auto& m : discovered) {
        m.enabled = (g_enabled_ids.find(m.id) != g_enabled_ids.end());
    }

    return discovered;
}

const std::string& ModLoader::GetModsRoot() {
    return g_last_mods_root;
}

bool ModLoader::SaveConfig(const std::string& mods_root) {
    const std::string& root = mods_root.empty() ? g_last_mods_root : mods_root;
    fs::path cfg_path = fs::path(root) / "mods_config.json";
    std::ofstream f(cfg_path, std::ios::trunc);
    if (!f) {
        printf("[ModLoader] Error: failed to write '%s'\n", cfg_path.string().c_str());
        return false;
    }
    f << "{\n  \"enabled\": [";
    bool first = true;
    for (const auto& id : g_enabled_ids) {
        if (!first) f << ",";
        f << "\n    \"" << id << "\"";
        first = false;
    }
    if (!first) f << "\n  ";
    f << "]\n}\n";
    return true;
}

bool ModLoader::IsModEnabled(const std::string& id) {
    if (!g_config_loaded)
        LoadConfigInternal(g_last_mods_root);
    return g_enabled_ids.find(id) != g_enabled_ids.end();
}

bool ModLoader::SetModEnabled(const std::string& id, bool enabled, const std::string& mods_root) {
    const std::string& root = mods_root.empty() ? g_last_mods_root : mods_root;
    if (!g_config_loaded)
        LoadConfigInternal(root);
    if (enabled)
        g_enabled_ids.insert(id);
    else
        g_enabled_ids.erase(id);
    for (auto& m : g_all_mods) {
        if (m.id == id)
            m.enabled = enabled;
    }
    return SaveConfig(root);
}

size_t ModLoader::LoadAll(const std::string& mods_root) {
    const std::string& root = mods_root.empty() ? g_last_mods_root : mods_root;
    g_last_mods_root = root;
    g_loaded_mods.clear();
    g_all_mods.clear();

    std::error_code ec;
    if (!fs::exists(root, ec) || !fs::is_directory(root, ec))
        return 0;

    // Load loose top-level overrides (mods/audio/, mods/gfx/, mods/sprites/) first with lowest priority.
    size_t loose_audio = SdlAudioBackend::Instance().LoadOverridesFromAudioDir((fs::path(root) / "audio").string());
    size_t loose_gfx = HybridRenderBackend::Instance().LoadTexturesFromGfxDir((fs::path(root) / "gfx").string());
    loose_gfx += HybridRenderBackend::Instance().LoadTexturesFromSpritesDir((fs::path(root) / "sprites").string());
    if (loose_audio > 0 || loose_gfx > 0) {
        printf("[ModLoader] Loaded loose overrides (%zu audio, %zu gfx)\n", loose_audio, loose_gfx);
    }

    g_all_mods = DiscoverAll(root);

    int next_layer = HybridRenderBackend::Instance().CurrentLayerIndex();
    if (next_layer <= 0) next_layer = 1;

    for (auto& m : g_all_mods) {
        m.loaded = false;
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

        m.loaded = true;
        printf("[ModLoader] Loaded mod '%s' v%s (priority=%d, %zu audio, %zu gfx)\n",
               m.name.c_str(), m.version.c_str(), m.priority, wavs, pngs);
        g_loaded_mods.push_back(m);
    }

    return g_loaded_mods.size();
}

bool ModLoader::IsReloading() {
    return g_is_reloading;
}

size_t ModLoader::ReloadAll(const std::string& mods_root) {
    const std::string& root = mods_root.empty() ? g_last_mods_root : mods_root;
    g_is_reloading = true;
    if (g_script_engine)
        g_script_engine->Reset();
    SdlAudioBackend::Instance().Clear();
    HybridRenderBackend::Instance().ClearTextures();
    size_t loaded = LoadAll(root);
    g_is_reloading = false;
    return loaded;
}

const std::vector<ModManifest>& ModLoader::GetLoadedMods() {
    return g_loaded_mods;
}

const std::vector<ModManifest>& ModLoader::GetAllMods() {
    return g_all_mods;
}

bool ModLoader::IsModLoaded(const std::string& id) {
    for (const auto& m : g_loaded_mods) {
        if (m.id == id)
            return true;
    }
    return false;
}
