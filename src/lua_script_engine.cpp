#include "lua_script_engine.h"
#include "audio_manager.h"
#include "entity_manager.h"
#include "event_system.h"
#include "game.h"
#include "hybrid_render_backend.h"
#include "player.h"
#include "render_manager.h"
#include "save_manager.h"
#include "sdl_audio_backend.h"
#include "variables.h"

#include <algorithm>
#include <cstdio>
#include <filesystem>

extern "C" {
#include "third_party/lua/lua.h"
#include "third_party/lua/lauxlib.h"
#include "third_party/lua/lualib.h"
}

namespace fs = std::filesystem;

namespace {
    std::string ResolveModPath(const std::string& raw_path) {
        fs::path p(raw_path);
        if (p.is_absolute())
            return p.string();
        const std::string& mod_dir = LuaScriptEngine::Instance().CurrentModDir();
        if (!mod_dir.empty()) {
            fs::path candidate = fs::path(mod_dir) / p;
            std::error_code ec;
            if (fs::exists(candidate, ec))
                return candidate.string();
        }
        return raw_path;
    }

    // -------------------------------------------------------------------------
    // Top-level smw.* bindings
    // -------------------------------------------------------------------------
    int Lua_Log(lua_State* L) {
        const char* msg = luaL_checkstring(L, 1);
        printf("[Lua] %s\n", msg);
        fflush(stdout);
        return 0;
    }

    int Lua_GetFrame(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(LuaScriptEngine::Instance().FrameCounter()));
        return 1;
    }

    int Lua_GetGameMode(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(Game::CurrentMode()));
        return 1;
    }

    int Lua_GetLoadedMods(lua_State* L) {
        const auto& mods = ModLoader::GetLoadedMods();
        lua_createtable(L, static_cast<int>(mods.size()), 0);
        for (size_t i = 0; i < mods.size(); ++i) {
            lua_createtable(L, 0, 5);
            lua_pushstring(L, mods[i].id.c_str());      lua_setfield(L, -2, "id");
            lua_pushstring(L, mods[i].name.c_str());    lua_setfield(L, -2, "name");
            lua_pushstring(L, mods[i].version.c_str()); lua_setfield(L, -2, "version");
            lua_pushstring(L, mods[i].author.c_str());  lua_setfield(L, -2, "author");
            lua_pushinteger(L, mods[i].priority);       lua_setfield(L, -2, "priority");
            lua_rawseti(L, -2, static_cast<lua_Integer>(i + 1));
        }
        return 1;
    }

    int Lua_On(lua_State* L) {
        const char* ev = luaL_checkstring(L, 1);
        luaL_checktype(L, 2, LUA_TFUNCTION);
        lua_pushvalue(L, 2);
        int ref = luaL_ref(L, LUA_REGISTRYINDEX);
        LuaScriptEngine::Instance().AddEventCallback(ev, ref);
        return 0;
    }

    // -------------------------------------------------------------------------
    // smw.scene.* bindings (custom mod scenes before/over gameplay)
    // -------------------------------------------------------------------------
    int Lua_SceneStart(lua_State* L) {
        const char* name = luaL_optstring(L, 1, "mod_scene");
        LuaScriptEngine::Instance().StartScene(name);
        return 0;
    }

    int Lua_SceneStop(lua_State* /*L*/) {
        LuaScriptEngine::Instance().StopScene();
        return 0;
    }

    int Lua_SceneIsActive(lua_State* L) {
        lua_pushboolean(L, LuaScriptEngine::Instance().IsSceneActive() ? 1 : 0);
        return 1;
    }

    int Lua_SceneClear(lua_State* L) {
        auto& eng = LuaScriptEngine::Instance();
        uint8* dst = eng.ScenePixels();
        if (!dst) return 0;
        uint32 r = static_cast<uint32>(std::clamp<lua_Integer>(luaL_optinteger(L, 1, 0), 0, 255));
        uint32 g = static_cast<uint32>(std::clamp<lua_Integer>(luaL_optinteger(L, 2, 0), 0, 255));
        uint32 b = static_cast<uint32>(std::clamp<lua_Integer>(luaL_optinteger(L, 3, 0), 0, 255));
        uint32 color = 0xFF000000u | (r << 16) | (g << 8) | b;
        int w = eng.SceneWidth();
        int h = eng.SceneHeight();
        int pitch = eng.ScenePitch();
        for (int y = 0; y < h; ++y) {
            uint32* row = reinterpret_cast<uint32*>(dst + y * pitch);
            std::fill_n(row, w, color);
        }
        return 0;
    }

    int Lua_SceneGradient(lua_State* L) {
        auto& eng = LuaScriptEngine::Instance();
        uint8* dst = eng.ScenePixels();
        if (!dst) return 0;
        int r1 = static_cast<int>(std::clamp<lua_Integer>(luaL_checkinteger(L, 1), 0, 255));
        int g1 = static_cast<int>(std::clamp<lua_Integer>(luaL_checkinteger(L, 2), 0, 255));
        int b1 = static_cast<int>(std::clamp<lua_Integer>(luaL_checkinteger(L, 3), 0, 255));
        int r2 = static_cast<int>(std::clamp<lua_Integer>(luaL_checkinteger(L, 4), 0, 255));
        int g2 = static_cast<int>(std::clamp<lua_Integer>(luaL_checkinteger(L, 5), 0, 255));
        int b2 = static_cast<int>(std::clamp<lua_Integer>(luaL_checkinteger(L, 6), 0, 255));
        int w = eng.SceneWidth();
        int h = eng.SceneHeight();
        int pitch = eng.ScenePitch();
        int denom = std::max(1, h - 1);
        for (int y = 0; y < h; ++y) {
            uint32 r = static_cast<uint32>(r1 + ((r2 - r1) * y) / denom);
            uint32 g = static_cast<uint32>(g1 + ((g2 - g1) * y) / denom);
            uint32 b = static_cast<uint32>(b1 + ((b2 - b1) * y) / denom);
            uint32 color = 0xFF000000u | (r << 16) | (g << 8) | b;
            uint32* row = reinterpret_cast<uint32*>(dst + y * pitch);
            std::fill_n(row, w, color);
        }
        return 0;
    }

    int Lua_SceneDrawImage(lua_State* L) {
        auto& eng = LuaScriptEngine::Instance();
        uint8* dst = eng.ScenePixels();
        if (!dst) return 0;
        const char* tex_id = luaL_checkstring(L, 1);
        const auto* tex = HybridRenderBackend::Instance().FindTexture(tex_id);
        if (!tex) return 0;
        int scale = std::max(1, eng.SceneScale());
        int x = static_cast<int>(luaL_optinteger(L, 2, 0)) * scale;
        int y = static_cast<int>(luaL_optinteger(L, 3, 0)) * scale;
        int w = static_cast<int>(luaL_optinteger(L, 4, tex->width)) * scale;
        int h = static_cast<int>(luaL_optinteger(L, 5, tex->height)) * scale;
        uint8 opacity = static_cast<uint8>(std::clamp<lua_Integer>(luaL_optinteger(L, 6, 255), 0, 255));
        bool flip_x = lua_toboolean(L, 7) != 0;
        bool flip_y = lua_toboolean(L, 8) != 0;
        HybridRenderBackend::BlitTextureARGB(
            dst, eng.ScenePitch(), eng.SceneWidth(), eng.SceneHeight(),
            *tex, x, y, w, h, flip_x, flip_y, opacity);
        return 0;
    }

    // -------------------------------------------------------------------------
    // smw.audio.* bindings
    // -------------------------------------------------------------------------
    int Lua_AudioLoadSfx(lua_State* L) {
        uint8 ch = static_cast<uint8>(luaL_checkinteger(L, 1));
        uint8 id = static_cast<uint8>(luaL_checkinteger(L, 2));
        std::string path = ResolveModPath(luaL_checkstring(L, 3));
        bool ok = SdlAudioBackend::Instance().LoadSfxWav(ch, id, path);
        lua_pushboolean(L, ok ? 1 : 0);
        return 1;
    }

    int Lua_AudioLoadMusic(lua_State* L) {
        uint8 id = static_cast<uint8>(luaL_checkinteger(L, 1));
        std::string path = ResolveModPath(luaL_checkstring(L, 2));
        bool ok = SdlAudioBackend::Instance().LoadMusicWav(id, path);
        lua_pushboolean(L, ok ? 1 : 0);
        return 1;
    }

    int Lua_AudioPlaySfx(lua_State* L) {
        int ch = static_cast<int>(luaL_checkinteger(L, 1));
        uint8 id = static_cast<uint8>(luaL_checkinteger(L, 2));
        if (ch == 1) AudioManager::PlaySfx1(id);
        else if (ch == 2) AudioManager::PlaySfx2(id);
        else if (ch == 3) AudioManager::PlaySfx3(id);
        return 0;
    }

    int Lua_AudioPlayMusic(lua_State* L) {
        AudioManager::PlayMusic(static_cast<uint8>(luaL_checkinteger(L, 1)));
        return 0;
    }

    int Lua_AudioStopMusic(lua_State* /*L*/) {
        AudioManager::StopMusic();
        return 0;
    }

    // -------------------------------------------------------------------------
    // smw.gfx.* bindings
    // -------------------------------------------------------------------------
    int Lua_GfxLoadPng(lua_State* L) {
        const char* id = luaL_checkstring(L, 1);
        std::string path = ResolveModPath(luaL_checkstring(L, 2));
        bool ok = HybridRenderBackend::Instance().LoadTexturePng(id, path);
        lua_pushboolean(L, ok ? 1 : 0);
        return 1;
    }

    int Lua_GfxHasTexture(lua_State* L) {
        const char* id = luaL_checkstring(L, 1);
        lua_pushboolean(L, HybridRenderBackend::Instance().HasTexture(id) ? 1 : 0);
        return 1;
    }

    int Lua_GfxTextureSize(lua_State* L) {
        const char* id = luaL_checkstring(L, 1);
        const auto* tex = HybridRenderBackend::Instance().FindTexture(id);
        if (!tex) {
            lua_pushnil(L);
            return 1;
        }
        lua_pushinteger(L, tex->width);
        lua_pushinteger(L, tex->height);
        return 2;
    }

    int Lua_GfxDraw(lua_State* L) {
        SpriteDrawCmd cmd;
        cmd.texture_id = luaL_checkstring(L, 1);
        cmd.x = static_cast<int32>(luaL_checkinteger(L, 2));
        cmd.y = static_cast<int32>(luaL_checkinteger(L, 3));
        cmd.w = static_cast<int32>(luaL_optinteger(L, 4, 0));
        cmd.h = static_cast<int32>(luaL_optinteger(L, 5, 0));
        cmd.layer = static_cast<int32>(luaL_optinteger(L, 6, 0));
        cmd.flip_x = lua_toboolean(L, 7) != 0;
        cmd.flip_y = lua_toboolean(L, 8) != 0;
        cmd.opacity = static_cast<uint8>(std::clamp<lua_Integer>(luaL_optinteger(L, 9, 255), 0, 255));
        RenderManager::SubmitSpriteOverlay(cmd);
        return 0;
    }

    // -------------------------------------------------------------------------
    // smw.player.* bindings (safe via PlayerData)
    // -------------------------------------------------------------------------
    int Lua_PlayerGet(lua_State* L) {
        PlayerData d = player.CaptureNative();
        lua_createtable(L, 0, 14);
        lua_pushinteger(L, d.xpos);              lua_setfield(L, -2, "xpos");
        lua_pushinteger(L, d.ypos);              lua_setfield(L, -2, "ypos");
        lua_pushinteger(L, static_cast<int8>(d.xspeed)); lua_setfield(L, -2, "xspeed");
        lua_pushinteger(L, static_cast<int8>(d.yspeed)); lua_setfield(L, -2, "yspeed");
        lua_pushinteger(L, d.current_power_up);  lua_setfield(L, -2, "power_up");
        lua_pushinteger(L, d.current_state);     lua_setfield(L, -2, "state");
        lua_pushinteger(L, d.lives);             lua_setfield(L, -2, "lives");
        lua_pushinteger(L, d.coins);             lua_setfield(L, -2, "coins");
        lua_pushinteger(L, d.item_box);          lua_setfield(L, -2, "item_box");
        lua_pushinteger(L, d.facing_direction);  lua_setfield(L, -2, "facing");
        lua_pushinteger(L, d.in_air_flag);       lua_setfield(L, -2, "in_air");
        lua_pushinteger(L, d.pmeter);            lua_setfield(L, -2, "pmeter");
        lua_pushboolean(L, d.riding_yoshi_flag != 0); lua_setfield(L, -2, "riding_yoshi");
        lua_pushboolean(L, d.spin_jump_flag != 0);    lua_setfield(L, -2, "spin_jump");
        return 1;
    }

    void ReadOptIntField(lua_State* L, int idx, const char* key, uint8& dst) {
        lua_getfield(L, idx, key);
        if (lua_isinteger(L, -1))
            dst = static_cast<uint8>(lua_tointeger(L, -1));
        lua_pop(L, 1);
    }

    void ReadOptU16Field(lua_State* L, int idx, const char* key, uint16& dst) {
        lua_getfield(L, idx, key);
        if (lua_isinteger(L, -1))
            dst = static_cast<uint16>(lua_tointeger(L, -1));
        lua_pop(L, 1);
    }

    int Lua_PlayerSet(lua_State* L) {
        luaL_checktype(L, 1, LUA_TTABLE);
        PlayerData d = player.CaptureNative();
        ReadOptU16Field(L, 1, "xpos", d.xpos);
        ReadOptU16Field(L, 1, "ypos", d.ypos);
        ReadOptIntField(L, 1, "xspeed", d.xspeed);
        ReadOptIntField(L, 1, "yspeed", d.yspeed);
        ReadOptIntField(L, 1, "power_up", d.current_power_up);
        ReadOptIntField(L, 1, "lives", d.lives);
        ReadOptIntField(L, 1, "coins", d.coins);
        ReadOptIntField(L, 1, "item_box", d.item_box);
        ReadOptIntField(L, 1, "facing", d.facing_direction);
        ReadOptIntField(L, 1, "pmeter", d.pmeter);
        player.ApplyNative(d);
        return 0;
    }

    int Lua_PlayerHurt(lua_State* /*L*/) { player.Hurt(); return 0; }
    int Lua_PlayerKill(lua_State* /*L*/) { player.Kill(); return 0; }

    // -------------------------------------------------------------------------
    // smw.save.* & smw.entities.* bindings
    // -------------------------------------------------------------------------
    int Lua_SaveSlot(lua_State* L) {
        int slot = static_cast<int>(luaL_checkinteger(L, 1));
        lua_pushboolean(L, SaveManager::SaveSlot(slot) ? 1 : 0);
        return 1;
    }

    int Lua_LoadSlot(lua_State* L) {
        int slot = static_cast<int>(luaL_checkinteger(L, 1));
        lua_pushboolean(L, SaveManager::LoadSlot(slot) ? 1 : 0);
        return 1;
    }

    int Lua_EntitiesDynamicCount(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(EntityManager::DynamicCount()));
        return 1;
    }

    int Lua_EntitiesLegacyCount(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(EntityManager::LegacyActiveCount()));
        return 1;
    }

    int Lua_EntitiesTotalCount(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(EntityManager::TotalActiveCount()));
        return 1;
    }
}

LuaScriptEngine& LuaScriptEngine::Instance() {
    static LuaScriptEngine instance;
    return instance;
}

LuaScriptEngine::~LuaScriptEngine() {
    Shutdown();
}

void LuaScriptEngine::Initialize() {
    if (!L_) {
        OpenVm();
    }
    SubscribeEngineEvents();
    ModLoader::SetScriptEngine(this);
}

void LuaScriptEngine::Shutdown() {
    ClearEventRefs();
    if (L_) {
        lua_close(L_);
        L_ = nullptr;
    }
    scene_active_ = false;
    scene_name_.clear();
}

void LuaScriptEngine::OpenVm() {
    L_ = luaL_newstate();
    luaL_openlibs(L_);
    RegisterApi();
    printf("[LuaScriptEngine] Initialized %s VM\n", LUA_RELEASE);
}

void LuaScriptEngine::RegisterApi() {
    lua_newtable(L_); // smw

    static const luaL_Reg kTopFuncs[] = {
        { "log",             Lua_Log },
        { "get_frame",       Lua_GetFrame },
        { "get_game_mode",   Lua_GetGameMode },
        { "get_loaded_mods", Lua_GetLoadedMods },
        { "on",              Lua_On },
        { nullptr, nullptr }
    };
    luaL_setfuncs(L_, kTopFuncs, 0);

    static const luaL_Reg kSceneFuncs[] = {
        { "start",      Lua_SceneStart },
        { "stop",       Lua_SceneStop },
        { "is_active",  Lua_SceneIsActive },
        { "clear",      Lua_SceneClear },
        { "gradient",   Lua_SceneGradient },
        { "draw_image", Lua_SceneDrawImage },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kSceneFuncs, 0);
    lua_setfield(L_, -2, "scene");

    static const luaL_Reg kAudioFuncs[] = {
        { "load_sfx",   Lua_AudioLoadSfx },
        { "load_music", Lua_AudioLoadMusic },
        { "play_sfx",   Lua_AudioPlaySfx },
        { "play_music", Lua_AudioPlayMusic },
        { "stop_music", Lua_AudioStopMusic },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kAudioFuncs, 0);
    lua_setfield(L_, -2, "audio");

    static const luaL_Reg kGfxFuncs[] = {
        { "load_png",     Lua_GfxLoadPng },
        { "has_texture",  Lua_GfxHasTexture },
        { "texture_size", Lua_GfxTextureSize },
        { "draw",         Lua_GfxDraw },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kGfxFuncs, 0);
    lua_setfield(L_, -2, "gfx");

    static const luaL_Reg kPlayerFuncs[] = {
        { "get",  Lua_PlayerGet },
        { "set",  Lua_PlayerSet },
        { "hurt", Lua_PlayerHurt },
        { "kill", Lua_PlayerKill },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kPlayerFuncs, 0);
    lua_setfield(L_, -2, "player");

    static const luaL_Reg kSaveFuncs[] = {
        { "save_slot", Lua_SaveSlot },
        { "load_slot", Lua_LoadSlot },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kSaveFuncs, 0);
    lua_setfield(L_, -2, "save");

    static const luaL_Reg kEntityFuncs[] = {
        { "dynamic_count", Lua_EntitiesDynamicCount },
        { "legacy_count",  Lua_EntitiesLegacyCount },
        { "total_count",   Lua_EntitiesTotalCount },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kEntityFuncs, 0);
    lua_setfield(L_, -2, "entities");

    lua_setglobal(L_, "smw");
}

void LuaScriptEngine::SubscribeEngineEvents() {
    if (events_subscribed_)
        return;
    events_subscribed_ = true;

    EventSystem::SubscribeFrameUpdate([this]() {
        ++frame_counter_;
        EmitLuaVoid("frame_update");
    });
    EventSystem::SubscribeLevelLoad([this]() {
        EmitLuaVoid("level_load");
    });
    EventSystem::SubscribeLevelComplete([this](uint8 exit_action) {
        EmitLuaInt("level_complete", exit_action);
    });
    EventSystem::SubscribePlayerJump([this](bool is_spin) {
        EmitLuaBool("player_jump", is_spin);
    });
    EventSystem::SubscribePlayerHurt([this](uint8 powerup_before) {
        EmitLuaInt("player_hurt", powerup_before);
    });
    EventSystem::SubscribePlayerDeath([this]() {
        EmitLuaVoid("player_death");
    });
    EventSystem::SubscribeSpriteInit([this](uint8 slot, uint8 sprite_id) {
        EmitLuaTwoInts("sprite_init", slot, sprite_id);
    });
    EventSystem::SubscribeSpriteClear([this](uint8 slot, uint8 sprite_id) {
        EmitLuaTwoInts("sprite_clear", slot, sprite_id);
    });
    EventSystem::SubscribeEnemyStomp([this](uint8 slot, uint8 sprite_id) {
        EmitLuaTwoInts("enemy_stomp", slot, sprite_id);
    });
    EventSystem::SubscribeItemCollected([this](uint8 slot, uint8 sprite_id) {
        EmitLuaTwoInts("item_collected", slot, sprite_id);
    });
}

void LuaScriptEngine::ClearEventRefs() {
    if (L_) {
        for (auto& kv : event_refs_) {
            for (int ref : kv.second) {
                luaL_unref(L_, LUA_REGISTRYINDEX, ref);
            }
        }
    }
    event_refs_.clear();
}

void LuaScriptEngine::Reset() {
    Shutdown();
    OpenVm();
}

void LuaScriptEngine::AddEventCallback(const std::string& event_name, int lua_ref) {
    event_refs_[event_name].push_back(lua_ref);
}

bool LuaScriptEngine::HandleCallError(int status, const char* context) {
    if (status == LUA_OK)
        return true;
    const char* err = lua_tostring(L_, -1);
    printf("[Lua ERROR] %s: %s\n", context, err ? err : "(unknown error)");
    lua_pop(L_, 1);
    return false;
}

bool LuaScriptEngine::LoadModScript(const ModManifest& manifest, const std::string& script_path) {
    if (!L_)
        OpenVm();

    current_mod_dir_ = manifest.directory;
    lua_pushstring(L_, manifest.directory.c_str());
    lua_setglobal(L_, "MOD_DIR");
    lua_pushstring(L_, manifest.id.c_str());
    lua_setglobal(L_, "MOD_ID");

    int status = luaL_loadfile(L_, script_path.c_str());
    if (!HandleCallError(status, script_path.c_str())) {
        current_mod_dir_.clear();
        return false;
    }
    status = lua_pcall(L_, 0, LUA_MULTRET, 0);
    bool ok = HandleCallError(status, script_path.c_str());
    current_mod_dir_.clear();
    if (ok) {
        printf("[LuaScriptEngine] Loaded script '%s' (mod: %s)\n",
               script_path.c_str(), manifest.id.c_str());
    }
    return ok;
}

void LuaScriptEngine::StartScene(const std::string& name) {
    scene_active_ = true;
    scene_name_ = name;
    printf("[LuaScriptEngine] Scene started: %s\n", scene_name_.c_str());
}

void LuaScriptEngine::StopScene() {
    if (scene_active_) {
        printf("[LuaScriptEngine] Scene ended: %s\n", scene_name_.c_str());
    }
    scene_active_ = false;
    scene_name_.clear();
}

void LuaScriptEngine::UpdateScene(uint32 inputs) {
    if (!scene_active_)
        return;
    EmitLuaInt("scene_update", static_cast<int>(inputs));
}

void LuaScriptEngine::RenderScene(uint8* dst_pixels, int dst_pitch,
                                  int dst_w, int dst_h, int render_scale) {
    if (!L_ || !dst_pixels)
        return;
    scene_pixels_ = dst_pixels;
    scene_pitch_ = dst_pitch;
    scene_w_ = dst_w;
    scene_h_ = dst_h;
    scene_scale_ = std::max(1, render_scale);

    int logical_w = std::max(1, dst_w / scene_scale_);
    int logical_h = std::max(1, dst_h / scene_scale_);
    EmitLuaTwoInts("scene_render", logical_w, logical_h);

    scene_pixels_ = nullptr;
    scene_pitch_ = 0;
    scene_w_ = 0;
    scene_h_ = 0;
    scene_scale_ = 1;
}

void LuaScriptEngine::EmitLuaVoid(const char* event_name) {
    if (!L_) return;
    auto it = event_refs_.find(event_name);
    if (it == event_refs_.end()) return;
    for (int ref : it->second) {
        lua_rawgeti(L_, LUA_REGISTRYINDEX, ref);
        HandleCallError(lua_pcall(L_, 0, 0, 0), event_name);
    }
}

void LuaScriptEngine::EmitLuaInt(const char* event_name, int value) {
    if (!L_) return;
    auto it = event_refs_.find(event_name);
    if (it == event_refs_.end()) return;
    for (int ref : it->second) {
        lua_rawgeti(L_, LUA_REGISTRYINDEX, ref);
        lua_pushinteger(L_, value);
        HandleCallError(lua_pcall(L_, 1, 0, 0), event_name);
    }
}

void LuaScriptEngine::EmitLuaBool(const char* event_name, bool value) {
    if (!L_) return;
    auto it = event_refs_.find(event_name);
    if (it == event_refs_.end()) return;
    for (int ref : it->second) {
        lua_rawgeti(L_, LUA_REGISTRYINDEX, ref);
        lua_pushboolean(L_, value ? 1 : 0);
        HandleCallError(lua_pcall(L_, 1, 0, 0), event_name);
    }
}

void LuaScriptEngine::EmitLuaTwoInts(const char* event_name, int a, int b) {
    if (!L_) return;
    auto it = event_refs_.find(event_name);
    if (it == event_refs_.end()) return;
    for (int ref : it->second) {
        lua_rawgeti(L_, LUA_REGISTRYINDEX, ref);
        lua_pushinteger(L_, a);
        lua_pushinteger(L_, b);
        HandleCallError(lua_pcall(L_, 2, 0, 0), event_name);
    }
}
