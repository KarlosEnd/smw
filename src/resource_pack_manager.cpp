#include "resource_pack_manager.h"
#include "hybrid_render_backend.h"
#include "palette_manager.h"
#include "sdl_audio_backend.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <unordered_map>

namespace fs = std::filesystem;

namespace {
    std::vector<ResourcePackManifest> g_loaded_packs;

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
            if (json[pos] == '\\' && pos + 1 < json.size())
                ++pos;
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

    std::vector<ResourcePackManifest> DiscoverPacksInDir(const fs::path& dir, bool is_mod_pack) {
        std::vector<ResourcePackManifest> result;
        std::error_code ec;
        if (!fs::exists(dir, ec) || !fs::is_directory(dir, ec))
            return result;

        for (const auto& entry : fs::directory_iterator(dir, ec)) {
            if (!entry.is_directory(ec))
                continue;
            std::string folder = entry.path().filename().string();
            if (!is_mod_pack && folder == "mods")
                continue;

            ResourcePackManifest m;
            m.id = folder;
            m.name = folder;
            m.directory = entry.path().string();
            m.is_mod_pack = is_mod_pack;

            fs::path manifest_path = entry.path() / "pack.json";
            if (fs::exists(manifest_path, ec) && fs::is_regular_file(manifest_path, ec)) {
                std::string json = ReadTextFile(manifest_path);
                if (ResourcePackManager::ParsePackJson(json, m)) {
                    m.has_manifest = true;
                    if (m.id.empty()) m.id = folder;
                    if (m.name.empty()) m.name = m.id;
                } else {
                    printf("[ResourcePackManager] Warning: failed to parse '%s'\n",
                           manifest_path.string().c_str());
                }
            }
            result.push_back(std::move(m));
        }
        return result;
    }

    void ApplyPack(ResourcePackManifest& m, int layer_index) {
        fs::path dir(m.directory);
        HybridRenderBackend::Instance().SetCurrentLayerIndex(layer_index);
        size_t wavs = SdlAudioBackend::Instance().LoadOverridesFromAudioDir((dir / "audio").string());
        size_t gfx = 0;
        gfx += HybridRenderBackend::Instance().LoadTexturesFromGfxDir((dir / "gfx").string());
        gfx += HybridRenderBackend::Instance().LoadTexturesFromSpritesDir((dir / "sprites").string());
        gfx += HybridRenderBackend::Instance().LoadTexturesFromGfxSheetsDir((dir / "gfx_sheets").string());
        bool pals = false;
        fs::path pal1 = dir / "palettes" / "palettes.json";
        fs::path pal2 = dir / "palettes.json";
        if (PaletteManager::LoadFromFile(pal1.string(), layer_index, m.apply_palettes_to_png))
            pals = true;
        else if (PaletteManager::LoadFromFile(pal2.string(), layer_index, m.apply_palettes_to_png))
            pals = true;
        m.audio_loaded = wavs;
        m.gfx_loaded = gfx;
        m.palettes_loaded = pals;
        printf("[ResourcePackManager] Loaded %s '%s' v%s (layer=%d, priority=%d, %zu audio, %zu gfx, palettes=%s)\n",
               m.is_mod_pack ? "mod-pack" : "pack",
               m.name.c_str(), m.version.c_str(), layer_index, m.priority, wavs, gfx,
               pals ? "yes" : "no");
    }
}

bool ResourcePackManager::ParsePackJson(const std::string& json, ResourcePackManifest& out) {
    if (json.find('{') == std::string::npos)
        return false;
    ExtractString(json, "id", out.id);
    ExtractString(json, "name", out.name);
    ExtractString(json, "version", out.version);
    ExtractString(json, "author", out.author);
    ExtractString(json, "description", out.description);
    ExtractInt(json, "priority", out.priority);
    ExtractBool(json, "enabled", out.enabled);
    bool apply_pal = false;
    if (ExtractBool(json, "apply_palettes_to_png", apply_pal)) {
        out.apply_palettes_to_png = apply_pal ? 1 : 0;
    }
    return true;
}

std::vector<std::string> ResourcePackManager::ParseOrderJson(const std::string& json) {
    std::vector<std::string> order;
    size_t pos = FindKeyColon(json, "order");
    if (pos == std::string::npos) {
        pos = FindKeyColon(json, "packs");
    }
    if (pos == std::string::npos)
        return order;

    size_t open = json.find('[', pos);
    if (open == std::string::npos)
        return order;
    size_t close = json.find(']', open + 1);
    if (close == std::string::npos)
        return order;

    size_t i = open + 1;
    while (i < close) {
        size_t q1 = json.find('"', i);
        if (q1 == std::string::npos || q1 >= close)
            break;
        size_t q2 = json.find('"', q1 + 1);
        if (q2 == std::string::npos || q2 >= close)
            break;
        std::string item = json.substr(q1 + 1, q2 - q1 - 1);
        if (!item.empty())
            order.push_back(std::move(item));
        i = q2 + 1;
    }
    return order;
}

size_t ResourcePackManager::LoadAll(const std::string& packs_root) {
    g_loaded_packs.clear();

    std::error_code ec;
    fs::path root(packs_root);
    if (!fs::exists(root, ec) || !fs::is_directory(root, ec))
        return 0;

    // 1. Read optional load order from resourcepacks/resourcepacks.json
    //    Entries later in the array override earlier entries (bottom -> top).
    std::unordered_map<std::string, size_t> explicit_rank;
    fs::path order_path = root / "resourcepacks.json";
    if (fs::exists(order_path, ec) && fs::is_regular_file(order_path, ec)) {
        auto order = ParseOrderJson(ReadTextFile(order_path));
        for (size_t i = 0; i < order.size(); ++i)
            explicit_rank[order[i]] = i + 1;
    }

    // 2. Discover and sort base resource packs
    auto base_packs = DiscoverPacksInDir(root, false);
    std::stable_sort(base_packs.begin(), base_packs.end(),
                     [&explicit_rank](const ResourcePackManifest& a, const ResourcePackManifest& b) {
                         auto ita = explicit_rank.find(a.id);
                         auto itb = explicit_rank.find(b.id);
                         bool ha = (ita != explicit_rank.end());
                         bool hb = (itb != explicit_rank.end());
                         if (ha && hb)
                             return ita->second < itb->second;
                         if (ha != hb)
                             return !ha; // Unlisted packs load before explicitly ordered packs
                         if (a.priority != b.priority)
                             return a.priority < b.priority;
                         return a.id < b.id;
                     });

    int next_layer = 1;
    for (auto& p : base_packs) {
        if (!p.enabled) {
            printf("[ResourcePackManager] Skipping disabled pack '%s'\n", p.id.c_str());
            continue;
        }
        ApplyPack(p, next_layer++);
        g_loaded_packs.push_back(std::move(p));
    }

    // 3. Discover and load mod-specific resource packs in resourcepacks/mods/<mod_id>/
    //    These override base resource packs and can themselves be overridden by mods/<mod_id>/.
    auto mod_packs = DiscoverPacksInDir(root / "mods", true);
    std::stable_sort(mod_packs.begin(), mod_packs.end(),
                     [](const ResourcePackManifest& a, const ResourcePackManifest& b) {
                         if (a.priority != b.priority)
                             return a.priority < b.priority;
                         return a.id < b.id;
                     });

    for (auto& p : mod_packs) {
        if (!p.enabled) {
            printf("[ResourcePackManager] Skipping disabled mod-pack '%s'\n", p.id.c_str());
            continue;
        }
        ApplyPack(p, next_layer++);
        g_loaded_packs.push_back(std::move(p));
    }

    HybridRenderBackend::Instance().SetCurrentLayerIndex(next_layer);
    return g_loaded_packs.size();
}

size_t ResourcePackManager::ReloadAll(const std::string& packs_root) {
    PaletteManager::Reset();
    SdlAudioBackend::Instance().Clear();
    HybridRenderBackend::Instance().ClearTextures();
    return LoadAll(packs_root);
}

const std::vector<ResourcePackManifest>& ResourcePackManager::GetLoadedPacks() {
    return g_loaded_packs;
}

bool ResourcePackManager::IsPackLoaded(const std::string& id) {
    for (const auto& p : g_loaded_packs) {
        if (p.id == id)
            return true;
    }
    return false;
}
