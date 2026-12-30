#include "lua_script_engine.h"
#include "lua_constants.h"
#include "menu_engine.h"
#include "audio_manager.h"
#include "counters.h"
#include "entity.h"
#include "entity_manager.h"
#include "event_system.h"
#include "game.h"
#include "hybrid_render_backend.h"
#include "io.h"
#include "level_collision.h"
#include "mirror.h"
#include "misc_state.h"
#include "game_flags.h"
#include "overworld.h"
#include "player.h"
#include "render_manager.h"
#include "save_manager.h"
#include "sdl_audio_backend.h"
#include "sprite.h"
#include "timers.h"
#include "variables.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <unordered_map>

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

    int Lua_SceneGetName(lua_State* L) {
        lua_pushstring(L, LuaScriptEngine::Instance().SceneName().c_str());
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

    int Lua_SceneRect(lua_State* L) {
        auto& eng = LuaScriptEngine::Instance();
        uint8* dst = eng.ScenePixels();
        if (!dst) return 0;
        int scale = std::max(1, eng.SceneScale());
        int x = static_cast<int>(luaL_checkinteger(L, 1)) * scale;
        int y = static_cast<int>(luaL_checkinteger(L, 2)) * scale;
        int w = static_cast<int>(luaL_checkinteger(L, 3)) * scale;
        int h = static_cast<int>(luaL_checkinteger(L, 4)) * scale;
        uint8 r = static_cast<uint8>(std::clamp<lua_Integer>(luaL_optinteger(L, 5, 0), 0, 255));
        uint8 g = static_cast<uint8>(std::clamp<lua_Integer>(luaL_optinteger(L, 6, 0), 0, 255));
        uint8 b = static_cast<uint8>(std::clamp<lua_Integer>(luaL_optinteger(L, 7, 0), 0, 255));
        uint8 a = static_cast<uint8>(std::clamp<lua_Integer>(luaL_optinteger(L, 8, 255), 0, 255));
        LuaConstants::DrawRectARGB(dst, eng.ScenePitch(), eng.SceneWidth(), eng.SceneHeight(),
                                   x, y, w, h, r, g, b, a);
        return 0;
    }

    int Lua_SceneText(lua_State* L) {
        auto& eng = LuaScriptEngine::Instance();
        uint8* dst = eng.ScenePixels();
        if (!dst) return 0;
        const char* text = luaL_checkstring(L, 1);
        int scale_base = std::max(1, eng.SceneScale());
        int x = static_cast<int>(luaL_checkinteger(L, 2)) * scale_base;
        int y = static_cast<int>(luaL_checkinteger(L, 3)) * scale_base;
        uint8 r = static_cast<uint8>(std::clamp<lua_Integer>(luaL_optinteger(L, 4, 255), 0, 255));
        uint8 g = static_cast<uint8>(std::clamp<lua_Integer>(luaL_optinteger(L, 5, 255), 0, 255));
        uint8 b = static_cast<uint8>(std::clamp<lua_Integer>(luaL_optinteger(L, 6, 255), 0, 255));
        int text_scale = std::max(1, static_cast<int>(luaL_optinteger(L, 7, 1))) * scale_base;
        LuaConstants::DrawTextARGB(dst, eng.ScenePitch(), eng.SceneWidth(), eng.SceneHeight(),
                                   text, x, y, r, g, b, text_scale);
        return 0;
    }

    int Lua_SceneSmwText(lua_State* L) {
        auto& eng = LuaScriptEngine::Instance();
        uint8* dst = eng.ScenePixels();
        if (!dst) return 0;
        const char* text = luaL_checkstring(L, 1);
        int scale_base = std::max(1, eng.SceneScale());
        int x = static_cast<int>(luaL_checkinteger(L, 2)) * scale_base;
        int y = static_cast<int>(luaL_checkinteger(L, 3)) * scale_base;
        int palette = static_cast<int>(luaL_optinteger(L, 4, 6));
        int text_scale = std::max(1, static_cast<int>(luaL_optinteger(L, 5, 1))) * scale_base;
        int32 force_rgb = -1;
        if (lua_isinteger(L, 6)) force_rgb = static_cast<int32>(lua_tointeger(L, 6)) & 0xFFFFFF;
        LuaConstants::DrawSmwTextARGB(dst, eng.ScenePitch(), eng.SceneWidth(), eng.SceneHeight(),
                                      text, x, y, palette, text_scale, force_rgb);
        return 0;
    }

    int Lua_SceneSmwTile(lua_State* L) {
        auto& eng = LuaScriptEngine::Instance();
        uint8* dst = eng.ScenePixels();
        if (!dst) return 0;
        int tile_id = static_cast<int>(luaL_checkinteger(L, 1));
        int scale_base = std::max(1, eng.SceneScale());
        int x = static_cast<int>(luaL_checkinteger(L, 2)) * scale_base;
        int y = static_cast<int>(luaL_checkinteger(L, 3)) * scale_base;
        int palette = static_cast<int>(luaL_optinteger(L, 4, 7));
        bool flip_x = lua_toboolean(L, 5) != 0;
        bool flip_y = lua_toboolean(L, 6) != 0;
        int tile_scale = std::max(1, static_cast<int>(luaL_optinteger(L, 7, 1))) * scale_base;
        int32 force_rgb = -1;
        if (lua_isinteger(L, 8)) force_rgb = static_cast<int32>(lua_tointeger(L, 8)) & 0xFFFFFF;
        LuaConstants::DrawSmwTileARGB(dst, eng.ScenePitch(), eng.SceneWidth(), eng.SceneHeight(),
                                      tile_id, x, y, palette, flip_x, flip_y, tile_scale, force_rgb);
        return 0;
    }

    int Lua_SceneClearBg(lua_State* /*L*/) {
        auto& eng = LuaScriptEngine::Instance();
        uint8* dst = eng.ScenePixels();
        if (!dst || !g_ppu) return 0;
        uint32 color = LuaConstants::SnesBgr555ToArgb(g_ppu->cgram[0]);
        int w = eng.SceneWidth();
        int h = eng.SceneHeight();
        int pitch = eng.ScenePitch();
        for (int y = 0; y < h; ++y) {
            uint32* row = reinterpret_cast<uint32*>(dst + y * pitch);
            std::fill_n(row, w, color);
        }
        return 0;
    }

    // -------------------------------------------------------------------------
    // smw.mods.* bindings (list/toggle/reload centralized mods_config.json)
    // -------------------------------------------------------------------------
    int Lua_ModsList(lua_State* L) {
        auto all = ModLoader::DiscoverAll(ModLoader::GetModsRoot());
        lua_createtable(L, static_cast<int>(all.size()), 0);
        for (size_t i = 0; i < all.size(); ++i) {
            lua_createtable(L, 0, 8);
            lua_pushstring(L, all[i].id.c_str());          lua_setfield(L, -2, "id");
            lua_pushstring(L, all[i].name.c_str());        lua_setfield(L, -2, "name");
            lua_pushstring(L, all[i].version.c_str());     lua_setfield(L, -2, "version");
            lua_pushstring(L, all[i].author.c_str());      lua_setfield(L, -2, "author");
            lua_pushinteger(L, all[i].priority);           lua_setfield(L, -2, "priority");
            lua_pushboolean(L, all[i].enabled ? 1 : 0);    lua_setfield(L, -2, "enabled");
            lua_pushboolean(L, ModLoader::IsModLoaded(all[i].id) ? 1 : 0); lua_setfield(L, -2, "loaded");
            lua_pushboolean(L, all[i].has_manifest ? 1 : 0); lua_setfield(L, -2, "has_manifest");
            lua_rawseti(L, -2, static_cast<lua_Integer>(i + 1));
        }
        return 1;
    }

    int Lua_ModsIsEnabled(lua_State* L) {
        lua_pushboolean(L, ModLoader::IsModEnabled(luaL_checkstring(L, 1)) ? 1 : 0);
        return 1;
    }

    int Lua_ModsSetEnabled(lua_State* L) {
        const char* id = luaL_checkstring(L, 1);
        bool en = lua_toboolean(L, 2) != 0;
        lua_pushboolean(L, ModLoader::SetModEnabled(id, en, ModLoader::GetModsRoot()) ? 1 : 0);
        return 1;
    }

    int Lua_ModsReload(lua_State* L) {
        LuaScriptEngine::Instance().RequestReload();
        lua_pushboolean(L, 1);
        return 1;
    }

    int Lua_ModsIsReloading(lua_State* L) {
        lua_pushboolean(L, ModLoader::IsReloading() ? 1 : 0);
        return 1;
    }

    int Lua_MenuGetCursor(lua_State* L) {
        lua_pushinteger(L, misc.blinking_cursor_pos());
        return 1;
    }

    int Lua_MenuGetCursorFrame(lua_State* L) {
        lua_pushinteger(L, counters.blinking_cursor_frame());
        return 1;
    }

    int Lua_MenuSetSubmenuActive(lua_State* L) {
        LuaScriptEngine::Instance().SetSubmenuActive(lua_toboolean(L, 1) != 0);
        return 0;
    }

    int Lua_MenuIsSubmenuActive(lua_State* L) {
        lua_pushboolean(L, MenuEngine::Instance().IsSubmenuOpen() ? 1 : 0);
        return 1;
    }

    int Lua_MenuRegisterOption(lua_State* L) {
        const char* id = luaL_checkstring(L, 1);
        const char* label = luaL_checkstring(L, 2);
        luaL_checktype(L, 3, LUA_TFUNCTION);
        lua_pushvalue(L, 3);
        int cb_ref = luaL_ref(L, LUA_REGISTRYINDEX);
        MenuEngine::Instance().RegisterOption(id, label, [L, cb_ref]() {
            lua_rawgeti(L, LUA_REGISTRYINDEX, cb_ref);
            if (lua_pcall(L, 0, 0, 0) != LUA_OK) {
                const char* err = lua_tostring(L, -1);
                printf("[Lua ERROR] menu.option: %s\n", err ? err : "?");
                lua_pop(L, 1);
            }
        });
        return 0;
    }

    int Lua_MenuOpenSubmenu(lua_State* L) {
        luaL_checktype(L, 1, LUA_TTABLE);
        int save_ref = LUA_NOREF;
        if (lua_isfunction(L, 2)) {
            lua_pushvalue(L, 2);
            save_ref = luaL_ref(L, LUA_REGISTRYINDEX);
        }
        int cancel_ref = LUA_NOREF;
        if (lua_isfunction(L, 3)) {
            lua_pushvalue(L, 3);
            cancel_ref = luaL_ref(L, LUA_REGISTRYINDEX);
        }

        std::vector<MenuEngine::SubmenuItem> items;
        size_t len = lua_rawlen(L, 1);
        items.reserve(len);
        for (size_t i = 1; i <= len; ++i) {
            lua_rawgeti(L, 1, static_cast<lua_Integer>(i));
            if (lua_istable(L, -1)) {
                MenuEngine::SubmenuItem it;
                lua_getfield(L, -1, "id");
                if (lua_type(L, -1) == LUA_TSTRING) it.id = lua_tostring(L, -1);
                lua_pop(L, 1);
                lua_getfield(L, -1, "label");
                if (lua_type(L, -1) == LUA_TSTRING) it.label = lua_tostring(L, -1);
                else it.label = it.id;
                lua_pop(L, 1);
                lua_getfield(L, -1, "value");
                if (lua_isboolean(L, -1)) {
                    it.is_toggle = true;
                    it.value = lua_toboolean(L, -1) != 0;
                } else {
                    it.is_toggle = false;
                }
                lua_pop(L, 1);
                items.push_back(std::move(it));
            }
            lua_pop(L, 1);
        }

        MenuEngine::Instance().OpenSubmenu(
            std::move(items),
            [L, save_ref, cancel_ref](const std::vector<MenuEngine::SubmenuItem>& saved) {
                if (save_ref != LUA_NOREF) {
                    lua_rawgeti(L, LUA_REGISTRYINDEX, save_ref);
                    lua_createtable(L, static_cast<int>(saved.size()), 0);
                    for (size_t i = 0; i < saved.size(); ++i) {
                        lua_createtable(L, 0, 3);
                        lua_pushstring(L, saved[i].id.c_str());    lua_setfield(L, -2, "id");
                        lua_pushstring(L, saved[i].label.c_str()); lua_setfield(L, -2, "label");
                        lua_pushboolean(L, saved[i].value ? 1 : 0); lua_setfield(L, -2, "value");
                        lua_rawseti(L, -2, static_cast<lua_Integer>(i + 1));
                    }
                    if (lua_pcall(L, 1, 0, 0) != LUA_OK) {
                        const char* err = lua_tostring(L, -1);
                        printf("[Lua ERROR] menu.on_save: %s\n", err ? err : "?");
                        lua_pop(L, 1);
                    }
                    luaL_unref(L, LUA_REGISTRYINDEX, save_ref);
                }
                if (cancel_ref != LUA_NOREF)
                    luaL_unref(L, LUA_REGISTRYINDEX, cancel_ref);
            },
            [L, save_ref, cancel_ref]() {
                if (cancel_ref != LUA_NOREF) {
                    lua_rawgeti(L, LUA_REGISTRYINDEX, cancel_ref);
                    if (lua_pcall(L, 0, 0, 0) != LUA_OK) {
                        const char* err = lua_tostring(L, -1);
                        printf("[Lua ERROR] menu.on_cancel: %s\n", err ? err : "?");
                        lua_pop(L, 1);
                    }
                    luaL_unref(L, LUA_REGISTRYINDEX, cancel_ref);
                }
                if (save_ref != LUA_NOREF)
                    luaL_unref(L, LUA_REGISTRYINDEX, save_ref);
            });
        return 0;
    }

    int Lua_MenuCloseSubmenu(lua_State* /*L*/) {
        MenuEngine::Instance().CloseSubmenu();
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
        int ch = 0;
        uint8 id = 0;
        if (lua_type(L, 1) == LUA_TSTRING) {
            uint8 fch = 0, fid = 0;
            if (!LuaConstants::FindSfx(lua_tostring(L, 1), fch, fid)) {
                printf("[Lua WARNING] Unknown SFX name '%s'\n", lua_tostring(L, 1));
                return 0;
            }
            ch = fch;
            id = fid;
        } else if (lua_istable(L, 1)) {
            lua_getfield(L, 1, "ch"); ch = static_cast<int>(lua_tointeger(L, -1)); lua_pop(L, 1);
            lua_getfield(L, 1, "id"); id = static_cast<uint8>(lua_tointeger(L, -1)); lua_pop(L, 1);
        } else {
            ch = static_cast<int>(luaL_checkinteger(L, 1));
            id = static_cast<uint8>(luaL_checkinteger(L, 2));
        }
        if (ch == 1) AudioManager::PlaySfx1(id);
        else if (ch == 2) AudioManager::PlaySfx2(id);
        else if (ch == 3) AudioManager::PlaySfx3(id);
        return 0;
    }

    int Lua_AudioPlayMusic(lua_State* L) {
        uint8 id = 0;
        if (lua_type(L, 1) == LUA_TSTRING) {
            if (!LuaConstants::FindMusic(lua_tostring(L, 1), id)) {
                printf("[Lua WARNING] Unknown music name '%s'\n", lua_tostring(L, 1));
                return 0;
            }
        } else {
            id = static_cast<uint8>(luaL_checkinteger(L, 1));
        }
        AudioManager::PlayMusic(id);
        return 0;
    }

    int Lua_AudioStopMusic(lua_State* /*L*/) {
        AudioManager::StopMusic();
        return 0;
    }

    int Lua_AudioSetSfxVolume(lua_State* L) {
        uint8 channel = static_cast<uint8>(luaL_checkinteger(L, 1));
        uint8 volume = static_cast<uint8>(luaL_checkinteger(L, 2));
        AudioManager::SetSfxVolume(channel, volume);
        return 0;
    }

    int Lua_AudioSetMusicVolume(lua_State* L) {
        uint8 volume = static_cast<uint8>(luaL_checkinteger(L, 1));
        AudioManager::SetMusicVolume(volume);
        return 0;
    }

    int Lua_AudioPauseMusic(lua_State* /*L*/) {
        AudioManager::PauseMusic();
        return 0;
    }

    int Lua_AudioResumeMusic(lua_State* /*L*/) {
        AudioManager::ResumeMusic();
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
        lua_pushinteger(L, d.carrying_something);     lua_setfield(L, -2, "carrying");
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

    // -------------------------------------------------------------------------
    // ScriptedEntity registry & smw.entities.* bindings (Etapa B + Lua)
    // -------------------------------------------------------------------------
    struct ScriptedEntityTypeDef {
        std::string name;
        int on_init_ref = LUA_NOREF;
        int on_update_ref = LUA_NOREF;
        int on_draw_ref = LUA_NOREF;
        int on_clear_ref = LUA_NOREF;
        int on_player_collide_ref = LUA_NOREF;
        int on_stomp_ref = LUA_NOREF;
        int on_fireball_hit_ref = LUA_NOREF;
        int on_shell_hit_ref = LUA_NOREF;
        int on_entity_collide_ref = LUA_NOREF;
        float width = 16.0f;
        float height = 16.0f;
        bool use_physics = true;
        bool use_gravity = false;
        float gravity = 0.25f;
        uint32 behaviors = kBehavior_None;
        std::string texture_id;
        int32 draw_layer = 110;
    };

    uint32 BehaviorMaskFromName(const char* name) {
        if (!name) return kBehavior_None;
        std::string s(name);
        std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
        if (s == "gravity")        return kBehavior_Gravity;
        if (s == "solid_terrain")  return kBehavior_SolidTerrain;
        if (s == "walk_patrol")    return kBehavior_WalkPatrol;
        if (s == "turn_on_wall")   return kBehavior_TurnOnWall;
        if (s == "turn_on_ledge")  return kBehavior_TurnOnLedge;
        if (s == "stompable")      return kBehavior_Stompable;
        if (s == "hurts_player")      return kBehavior_HurtsPlayer;
        if (s == "star_killable")     return kBehavior_StarKillable;
        if (s == "fireball_killable") return kBehavior_FireballKillable;
        if (s == "shell_killable")    return kBehavior_ShellKillable;
        if (s == "carryable")         return kBehavior_Carryable;
        return kBehavior_None;
    }

    std::unordered_map<std::string, ScriptedEntityTypeDef> g_entity_types;

// -------------------------------------------------------------------------
// Animation system (Fase 1: animaciones automaticas estilo Unity)
// -------------------------------------------------------------------------

struct AnimationFrame {
    std::string texture_id;
    float duration = 0.0f; // 0 = usar fps del clip para calcular duracion
};

struct AnimationClip {
    std::string name;
    std::vector<AnimationFrame> frames;
    float fps = 10.0f;          // frames de animacion por segundo de juego (asume ~60 FPS)
    bool loop = true;
    bool ping_pong = false;
};

struct AnimatorState {
    std::string clip_name;
    int current_frame = 0;
    float timer = 0.0f;
    bool playing = false;
    bool ping_pong_forward = true;
    float speed = 1.0f;
    bool ended = false;
};

// Clips registrados por nombre (compartidos por todas las entidades).
std::unordered_map<std::string, AnimationClip> g_animation_clips;
// Estado de animacion por entidad (keyed by dynamic_id).
std::unordered_map<int32, AnimatorState> g_entity_animators;

void UpdateAnimator(int32 dynamic_id) {
    auto it = g_entity_animators.find(dynamic_id);
    if (it == g_entity_animators.end())
        return;
    auto& anim = it->second;
    if (!anim.playing)
        return;

    auto clip_it = g_animation_clips.find(anim.clip_name);
    if (clip_it == g_animation_clips.end())
        return;
    const auto& clip = clip_it->second;
    if (clip.frames.empty())
        return;

    int old_frame = anim.current_frame;
    bool just_ended = false;

    // SMW corre a ~60 FPS. Cada frame de juego avanza el timer.
    anim.timer += 1.0f * anim.speed;

    while (anim.timer > 0.0f) {
        float frame_duration;
        if (anim.current_frame >= 0 && anim.current_frame < (int)clip.frames.size() &&
            clip.frames[anim.current_frame].duration > 0.0f) {
            frame_duration = clip.frames[anim.current_frame].duration;
        } else {
            frame_duration = 60.0f / clip.fps;
        }
        if (frame_duration <= 0.0f)
            frame_duration = 1.0f;

        if (anim.timer < frame_duration)
            break;

        anim.timer -= frame_duration;
        anim.current_frame++;

        if (anim.current_frame >= (int)clip.frames.size()) {
            if (clip.loop) {
                if (clip.ping_pong) {
                    anim.ping_pong_forward = false;
                    anim.current_frame = (int)clip.frames.size() - 2;
                    if (anim.current_frame < 0)
                        anim.current_frame = 0;
                } else {
                    anim.current_frame = 0;
                }
            } else {
                anim.current_frame = (int)clip.frames.size() - 1;
                anim.playing = false;
                anim.ended = true;
                just_ended = true;
                break;
            }
        }
    }

    if (anim.current_frame != old_frame && anim.playing) {
        LuaScriptEngine::Instance().EmitLuaIntStringInt("animation_frame_changed",
                            dynamic_id, anim.clip_name.c_str(), anim.current_frame);
    }

    if (just_ended) {
        LuaScriptEngine::Instance().EmitLuaIntStringInt("animation_ended",
                            dynamic_id, anim.clip_name.c_str(), anim.current_frame);
    }
}

void ApplyAnimationFrame(Entity* e) {
    auto it = g_entity_animators.find(e->dynamic_id);
    if (it == g_entity_animators.end())
        return;
    const auto& anim = it->second;
    if (!anim.playing)
        return;

    auto clip_it = g_animation_clips.find(anim.clip_name);
    if (clip_it == g_animation_clips.end())
        return;
    const auto& clip = clip_it->second;
    if (clip.frames.empty())
        return;

    int idx = anim.current_frame;
    if (clip.ping_pong && !it->second.ping_pong_forward) {
        // ping_pong yendo hacia atras: invertir indice
        idx = (int)clip.frames.size() - 1 - idx;
        if (idx < 0) idx = 0;
    }
    if (idx < 0 || idx >= (int)clip.frames.size())
        return;

    e->texture_id = clip.frames[idx].texture_id;
}

    void ReleaseTypeDefRefs(lua_State* L, ScriptedEntityTypeDef& def) {
        if (!L) return;
        auto unref = [L](int& r) {
            if (r != LUA_NOREF) {
                luaL_unref(L, LUA_REGISTRYINDEX, r);
                r = LUA_NOREF;
            }
        };
        unref(def.on_init_ref);
        unref(def.on_update_ref);
        unref(def.on_draw_ref);
        unref(def.on_clear_ref);
        unref(def.on_player_collide_ref);
        unref(def.on_stomp_ref);
        unref(def.on_fireball_hit_ref);
        unref(def.on_shell_hit_ref);
        unref(def.on_entity_collide_ref);
    }

    int CaptureOptFunc(lua_State* L, int idx, const char* key) {
        lua_getfield(L, idx, key);
        if (lua_isfunction(L, -1))
            return luaL_ref(L, LUA_REGISTRYINDEX);
        lua_pop(L, 1);
        return LUA_NOREF;
    }

    void PushDynamicEntityTable(lua_State* L, Entity* e) {
        lua_newtable(L);
        lua_pushinteger(L, e->dynamic_id);          lua_setfield(L, -2, "id");
        lua_pushboolean(L, 1);                      lua_setfield(L, -2, "dynamic");
        lua_pushinteger(L, e->dynamic_id);          lua_setfield(L, -2, "id");
        lua_pushinteger(L, e->slot);                lua_setfield(L, -2, "slot");
        lua_pushboolean(L, 1);                      lua_setfield(L, -2, "dynamic");
        lua_pushstring(L, e->type_name.c_str());    lua_setfield(L, -2, "type");
        lua_pushnumber(L, e->x);                    lua_setfield(L, -2, "x");
        lua_pushnumber(L, e->y);                    lua_setfield(L, -2, "y");
        lua_pushnumber(L, e->vx);                   lua_setfield(L, -2, "vx");
        lua_pushnumber(L, e->vy);                   lua_setfield(L, -2, "vy");
        lua_pushnumber(L, e->width);                lua_setfield(L, -2, "width");
        lua_pushnumber(L, e->height);               lua_setfield(L, -2, "height");
        lua_pushboolean(L, e->use_physics ? 1 : 0); lua_setfield(L, -2, "use_physics");
        lua_pushboolean(L, e->use_gravity ? 1 : 0); lua_setfield(L, -2, "use_gravity");
        lua_pushnumber(L, e->gravity);              lua_setfield(L, -2, "gravity");
        lua_pushstring(L, e->texture_id.c_str());   lua_setfield(L, -2, "texture");
        lua_pushinteger(L, e->draw_layer);          lua_setfield(L, -2, "layer");
        lua_pushboolean(L, e->flip_x ? 1 : 0);      lua_setfield(L, -2, "flip_x");
        lua_pushboolean(L, e->flip_y ? 1 : 0);      lua_setfield(L, -2, "flip_y");
        lua_pushinteger(L, e->opacity);             lua_setfield(L, -2, "opacity");
        lua_pushboolean(L, e->persistent ? 1 : 0);  lua_setfield(L, -2, "persistent");
        lua_pushboolean(L, e->is_carried ? 1 : 0);  lua_setfield(L, -2, "is_carried");
        lua_pushboolean(L, e->is_kicked ? 1 : 0);   lua_setfield(L, -2, "is_kicked");
        lua_pushboolean(L, e->is_stunned ? 1 : 0);  lua_setfield(L, -2, "is_stunned");
    }

    void PushLegacyEntityTable(lua_State* L, int32 k) {
        Sprite s(k);
        lua_newtable(L);
        lua_pushinteger(L, k);                  lua_setfield(L, -2, "slot");
        lua_pushinteger(L, k);                  lua_setfield(L, -2, "id");
        lua_pushboolean(L, 0);                  lua_setfield(L, -2, "dynamic");
        lua_pushinteger(L, s.spriteid());       lua_setfield(L, -2, "sprite_id");
        lua_pushinteger(L, s.current_status()); lua_setfield(L, -2, "status");
        lua_pushnumber(L, s.xpos());            lua_setfield(L, -2, "x");
        lua_pushnumber(L, s.ypos());            lua_setfield(L, -2, "y");
        lua_pushnumber(L, static_cast<int8>(s.xspeed())); lua_setfield(L, -2, "vx");
        lua_pushnumber(L, static_cast<int8>(s.yspeed())); lua_setfield(L, -2, "vy");
        lua_pushboolean(L, EntityManager::IsSlotPersistent(k) ? 1 : 0); lua_setfield(L, -2, "persistent");
    }

    class ScriptedEntity : public Entity {
    public:
        lua_State* L = nullptr;
        ScriptedEntityTypeDef def;

        ScriptedEntity(lua_State* state, const ScriptedEntityTypeDef& type_def, float px, float py)
            : Entity(-1, 0xFF), L(state), def(type_def) {
            type_name = def.name;
            x = px;
            y = py;
            width = def.width;
            height = def.height;
            use_physics = def.use_physics;
            use_gravity = def.use_gravity;
            gravity = def.gravity;
            behaviors = def.behaviors;
            texture_id = def.texture_id;
            draw_layer = def.draw_layer;
        }

        ~ScriptedEntity() override {
            if (slot >= 0 && static_cast<size_t>(slot) < SpritePool::Count()) {
                if (static_cast<size_t>(slot) < active_entities.size() &&
                    active_entities[slot] == this) {
                    active_entities[slot] = legacy_entities[slot].get();
                }
                if (g_sprite_slots[slot].current_status == SpritePool::kStatusCustomEntity) {
                    g_sprite_slots[slot].current_status = 0;
                    g_sprite_slots[slot].spriteid = 0;
                }
                slot = SpritePool::kNoSlot;
            }
            g_entity_animators.erase(dynamic_id);
        }

        void CallCallback(int ref, const char* ctx) {
            if (!L || ref == LUA_NOREF)
                return;
            lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
            lua_pushinteger(L, dynamic_id);
            PushDynamicEntityTable(L, this);
            if (lua_pcall(L, 2, 0, 0) != LUA_OK) {
                const char* err = lua_tostring(L, -1);
                printf("[Lua ERROR] entity.%s (%s): %s\n", ctx, type_name.c_str(), err ? err : "?");
                lua_pop(L, 1);
            }
        }

        void Init() override { CallCallback(def.on_init_ref, "on_init"); }
        void Update() override {
            CallCallback(def.on_update_ref, "on_update");
            UpdateAnimator(dynamic_id);
            // Invocar callbacks on_update de todos los componentes de esta
            // instancia (después del callback del type def, para permitir
            // override por instancia).
            for (const auto& name :
                 EntityManager::GetComponents(dynamic_id)) {
                const auto* comp = EntityManager::GetComponentDef(name);
                if (comp && comp->on_update_ref != -2) {
                    lua_rawgeti(L, LUA_REGISTRYINDEX, comp->on_update_ref);
                    lua_pushinteger(L, dynamic_id);
                    PushDynamicEntityTable(L, this);
                    if (lua_pcall(L, 2, 0, 0) != LUA_OK) {
                        const char* err = lua_tostring(L, -1);
                        printf("[Lua ERROR] component.on_update (%s): %s\n",
                               name.c_str(), err ? err : "?");
                        lua_pop(L, 1);
                    }
                }
            }
        }
        void Draw() override {
            ApplyAnimationFrame(this);
            Entity::Draw();
            CallCallback(def.on_draw_ref, "on_draw");
        }
        void OnPlayerCollide() override {
            CallCallback(def.on_player_collide_ref, "on_player_collide");
            for (const auto& name :
                 EntityManager::GetComponents(dynamic_id)) {
                const auto* comp = EntityManager::GetComponentDef(name);
                if (comp && comp->on_player_collide_ref != -2) {
                    lua_rawgeti(L, LUA_REGISTRYINDEX, comp->on_player_collide_ref);
                    lua_pushinteger(L, dynamic_id);
                    PushDynamicEntityTable(L, this);
                    if (lua_pcall(L, 2, 0, 0) != LUA_OK) {
                        const char* err = lua_tostring(L, -1);
                        printf("[Lua ERROR] component.on_player_collide (%s): %s\n",
                               name.c_str(), err ? err : "?");
                        lua_pop(L, 1);
                    }
                }
            }
        }
        bool CallBoolCallback(int ref, const char* ctx) {
            if (!L || ref == LUA_NOREF)
                return false;
            lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
            lua_pushinteger(L, dynamic_id);
            PushDynamicEntityTable(L, this);
            if (lua_pcall(L, 2, 1, 0) != LUA_OK) {
                const char* err = lua_tostring(L, -1);
                printf("[Lua ERROR] entity.%s (%s): %s\n", ctx, type_name.c_str(), err ? err : "?");
                lua_pop(L, 1);
                return false;
            }
            bool suppress = lua_toboolean(L, -1) != 0;
            lua_pop(L, 1);
            return suppress;
        }

        void CallEntityCollideCallback(int ref, int32 other_slot, uint8 other_sprite_id, bool other_is_dynamic) {
            if (!L || ref == LUA_NOREF)
                return;
            lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
            lua_pushinteger(L, dynamic_id);
            PushDynamicEntityTable(L, this);
            lua_pushinteger(L, other_slot);
            lua_pushinteger(L, static_cast<int>(other_sprite_id));
            lua_pushboolean(L, other_is_dynamic ? 1 : 0);
            if (lua_pcall(L, 5, 0, 0) != LUA_OK) {
                const char* err = lua_tostring(L, -1);
                printf("[Lua ERROR] entity.on_entity_collide (%s): %s\n", type_name.c_str(), err ? err : "?");
                lua_pop(L, 1);
            }
        }

        bool OnStomp() override {
            bool suppressed = CallBoolCallback(def.on_stomp_ref, "on_stomp");
            if (!suppressed) {
                for (const auto& name :
                     EntityManager::GetComponents(dynamic_id)) {
                    const auto* comp = EntityManager::GetComponentDef(name);
                    if (comp && comp->on_stomp_ref != -2) {
                        lua_rawgeti(L, LUA_REGISTRYINDEX, comp->on_stomp_ref);
                        lua_pushinteger(L, dynamic_id);
                        PushDynamicEntityTable(L, this);
                        if (lua_pcall(L, 2, 1, 0) != LUA_OK) {
                            const char* err = lua_tostring(L, -1);
                            printf("[Lua ERROR] component.on_stomp (%s): %s\n",
                                   name.c_str(), err ? err : "?");
                            lua_pop(L, 1);
                        } else {
                            if (lua_toboolean(L, -1))
                                suppressed = true;
                            lua_pop(L, 1);
                        }
                    }
                }
            }
            return suppressed;
        }
        bool OnFireballHit() override {
            bool suppressed = CallBoolCallback(def.on_fireball_hit_ref, "on_fireball_hit");
            if (!suppressed) {
                for (const auto& name :
                     EntityManager::GetComponents(dynamic_id)) {
                    const auto* comp = EntityManager::GetComponentDef(name);
                    if (comp && comp->on_fireball_hit_ref != -2) {
                        lua_rawgeti(L, LUA_REGISTRYINDEX, comp->on_fireball_hit_ref);
                        lua_pushinteger(L, dynamic_id);
                        PushDynamicEntityTable(L, this);
                        if (lua_pcall(L, 2, 1, 0) != LUA_OK) {
                            const char* err = lua_tostring(L, -1);
                            printf("[Lua ERROR] component.on_fireball_hit (%s): %s\n",
                                   name.c_str(), err ? err : "?");
                            lua_pop(L, 1);
                        } else {
                            if (lua_toboolean(L, -1))
                                suppressed = true;
                            lua_pop(L, 1);
                        }
                    }
                }
            }
            return suppressed;
        }
        bool OnShellHit() override {
            bool suppressed = CallBoolCallback(def.on_shell_hit_ref, "on_shell_hit");
            if (!suppressed) {
                for (const auto& name :
                     EntityManager::GetComponents(dynamic_id)) {
                    const auto* comp = EntityManager::GetComponentDef(name);
                    if (comp && comp->on_shell_hit_ref != -2) {
                        lua_rawgeti(L, LUA_REGISTRYINDEX, comp->on_shell_hit_ref);
                        lua_pushinteger(L, dynamic_id);
                        PushDynamicEntityTable(L, this);
                        if (lua_pcall(L, 2, 1, 0) != LUA_OK) {
                            const char* err = lua_tostring(L, -1);
                            printf("[Lua ERROR] component.on_shell_hit (%s): %s\n",
                                   name.c_str(), err ? err : "?");
                            lua_pop(L, 1);
                        } else {
                            if (lua_toboolean(L, -1))
                                suppressed = true;
                            lua_pop(L, 1);
                        }
                    }
                }
            }
            return suppressed;
        }
        void OnEntityCollide(int32 other_slot, uint8 other_sprite_id, bool other_is_dynamic) override {
            CallEntityCollideCallback(def.on_entity_collide_ref, other_slot, other_sprite_id, other_is_dynamic);
            for (const auto& name :
                 EntityManager::GetComponents(dynamic_id)) {
                const auto* comp = EntityManager::GetComponentDef(name);
                if (comp && comp->on_entity_collide_ref != -2) {
                    lua_rawgeti(L, LUA_REGISTRYINDEX, comp->on_entity_collide_ref);
                    lua_pushinteger(L, dynamic_id);
                    PushDynamicEntityTable(L, this);
                    lua_pushinteger(L, other_slot);
                    lua_pushinteger(L, static_cast<int>(other_sprite_id));
                    lua_pushboolean(L, other_is_dynamic ? 1 : 0);
                    if (lua_pcall(L, 5, 0, 0) != LUA_OK) {
                        const char* err = lua_tostring(L, -1);
                        printf("[Lua ERROR] component.on_entity_collide (%s): %s\n",
                               name.c_str(), err ? err : "?");
                        lua_pop(L, 1);
                    }
                }
            }
        }
        void OnClear() override {
            CallCallback(def.on_clear_ref, "on_clear");
            for (const auto& name :
                 EntityManager::GetComponents(dynamic_id)) {
                const auto* comp = EntityManager::GetComponentDef(name);
                if (comp && comp->on_clear_ref != -2) {
                    lua_rawgeti(L, LUA_REGISTRYINDEX, comp->on_clear_ref);
                    lua_pushinteger(L, dynamic_id);
                    PushDynamicEntityTable(L, this);
                    if (lua_pcall(L, 2, 0, 0) != LUA_OK) {
                        const char* err = lua_tostring(L, -1);
                        printf("[Lua ERROR] component.on_clear (%s): %s\n",
                               name.c_str(), err ? err : "?");
                        lua_pop(L, 1);
                    }
                }
            }
        }
    };

    int Lua_EntitiesRegister(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        luaL_checktype(L, 2, LUA_TTABLE);

        auto it = g_entity_types.find(name);
        if (it != g_entity_types.end()) {
            ReleaseTypeDefRefs(L, it->second);
        }

        ScriptedEntityTypeDef def;
        def.name = name;
        def.on_init_ref = CaptureOptFunc(L, 2, "on_init");
        def.on_update_ref = CaptureOptFunc(L, 2, "on_update");
        def.on_draw_ref = CaptureOptFunc(L, 2, "on_draw");
        def.on_clear_ref = CaptureOptFunc(L, 2, "on_clear");
        def.on_player_collide_ref = CaptureOptFunc(L, 2, "on_player_collide");
        def.on_stomp_ref = CaptureOptFunc(L, 2, "on_stomp");
        def.on_fireball_hit_ref = CaptureOptFunc(L, 2, "on_fireball_hit");
        def.on_shell_hit_ref = CaptureOptFunc(L, 2, "on_shell_hit");
        def.on_entity_collide_ref = CaptureOptFunc(L, 2, "on_entity_collide");

        lua_getfield(L, 2, "behaviors");
        if (lua_istable(L, -1)) {
            size_t len = lua_rawlen(L, -1);
            for (size_t i = 1; i <= len; ++i) {
                lua_rawgeti(L, -1, static_cast<lua_Integer>(i));
                if (lua_type(L, -1) == LUA_TSTRING) {
                    def.behaviors |= BehaviorMaskFromName(lua_tostring(L, -1));
                }
                lua_pop(L, 1);
            }
        }
        lua_pop(L, 1);

        lua_getfield(L, 2, "width");
        if (lua_isnumber(L, -1)) def.width = static_cast<float>(lua_tonumber(L, -1));
        lua_pop(L, 1);
        lua_getfield(L, 2, "height");
        if (lua_isnumber(L, -1)) def.height = static_cast<float>(lua_tonumber(L, -1));
        lua_pop(L, 1);
        lua_getfield(L, 2, "use_physics");
        if (lua_isboolean(L, -1)) def.use_physics = lua_toboolean(L, -1) != 0;
        lua_pop(L, 1);
        lua_getfield(L, 2, "use_gravity");
        if (lua_isboolean(L, -1)) def.use_gravity = lua_toboolean(L, -1) != 0;
        lua_pop(L, 1);
        lua_getfield(L, 2, "gravity");
        if (lua_isnumber(L, -1)) def.gravity = static_cast<float>(lua_tonumber(L, -1));
        lua_pop(L, 1);
        lua_getfield(L, 2, "layer");
        if (lua_isinteger(L, -1)) def.draw_layer = static_cast<int32>(lua_tointeger(L, -1));
        lua_pop(L, 1);
        lua_getfield(L, 2, "texture");
        if (lua_isstring(L, -1)) def.texture_id = lua_tostring(L, -1);
        lua_pop(L, 1);

        g_entity_types[def.name] = std::move(def);
        lua_pushboolean(L, 1);
        return 1;
    }

    int Lua_EntitiesSpawn(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        float px = static_cast<float>(luaL_optnumber(L, 2, 0.0));
        float py = static_cast<float>(luaL_optnumber(L, 3, 0.0));

        auto it = g_entity_types.find(name);
        if (it == g_entity_types.end()) {
            lua_pushnil(L);
            lua_pushstring(L, "Entity type not registered");
            return 2;
        }
        auto* ent = new ScriptedEntity(L, it->second, px, py);
        if (lua_istable(L, 4)) {
            lua_getfield(L, 4, "vx"); if (lua_isnumber(L, -1)) ent->vx = static_cast<float>(lua_tonumber(L, -1)); lua_pop(L, 1);
            lua_getfield(L, 4, "vy"); if (lua_isnumber(L, -1)) ent->vy = static_cast<float>(lua_tonumber(L, -1)); lua_pop(L, 1);
            lua_getfield(L, 4, "width"); if (lua_isnumber(L, -1)) ent->width = static_cast<float>(lua_tonumber(L, -1)); lua_pop(L, 1);
            lua_getfield(L, 4, "height"); if (lua_isnumber(L, -1)) ent->height = static_cast<float>(lua_tonumber(L, -1)); lua_pop(L, 1);
            lua_getfield(L, 4, "texture"); if (lua_isstring(L, -1)) ent->texture_id = lua_tostring(L, -1); lua_pop(L, 1);
            lua_getfield(L, 4, "layer"); if (lua_isinteger(L, -1)) ent->draw_layer = static_cast<int32>(lua_tointeger(L, -1)); lua_pop(L, 1);
            lua_getfield(L, 4, "use_gravity"); if (lua_isboolean(L, -1)) ent->use_gravity = lua_toboolean(L, -1) != 0; lua_pop(L, 1);
            lua_getfield(L, 4, "gravity"); if (lua_isnumber(L, -1)) ent->gravity = static_cast<float>(lua_tonumber(L, -1)); lua_pop(L, 1);
        }

        // Assign a real slot in the unified dynamic SpritePool (no 12/64/255 cap).
        // EntityManager::SpawnDynamic() marks the slot with kStatusCustomEntity (0x07),
        // attaches active_entities[slot] = ent (non-owning), and syncs initial state
        // BEFORE calling Init(), so:
        //   - Vanilla allocators (SpawnBounceSprite, LoadOneSprite, etc.) NEVER steal it.
        //   - ProcessNormalSprites() runs ent->Update() + original SMW physics INSIDE
        //     the vanilla loop with sprites.current_slotid() == slot.
        ent->slot = SpritePool::AllocateSlot(true);

        EntityManager::SpawnDynamic(ent);
        lua_pushinteger(L, ent->dynamic_id);
        return 1;
    }

    void ApplySlotHooksFromTable(lua_State* L, int table_idx, int32 slot) {
        EntityManager::SlotHooks hooks;
        bool has_any = false;
        lua_getfield(L, table_idx, "disable_ai");
        if (lua_isboolean(L, -1)) {
            hooks.disable_ai = lua_toboolean(L, -1) != 0;
            has_any = true;
        }
        lua_pop(L, 1);

        int upd_ref = CaptureOptFunc(L, table_idx, "on_update");
        if (upd_ref != LUA_NOREF) {
            has_any = true;
            hooks.on_update = [L, upd_ref](int32 s) {
                lua_rawgeti(L, LUA_REGISTRYINDEX, upd_ref);
                lua_pushinteger(L, s);
                PushLegacyEntityTable(L, s);
                if (lua_pcall(L, 2, 0, 0) != LUA_OK) {
                    const char* err = lua_tostring(L, -1);
                    printf("[Lua ERROR] slot.on_update (%d): %s\n", static_cast<int>(s), err ? err : "?");
                    lua_pop(L, 1);
                }
            };
        }

        int clr_ref = CaptureOptFunc(L, table_idx, "on_clear");
        if (clr_ref != LUA_NOREF) {
            has_any = true;
            hooks.on_clear = [L, clr_ref, upd_ref](int32 s) {
                lua_rawgeti(L, LUA_REGISTRYINDEX, clr_ref);
                lua_pushinteger(L, s);
                if (lua_pcall(L, 1, 0, 0) != LUA_OK) {
                    const char* err = lua_tostring(L, -1);
                    printf("[Lua ERROR] slot.on_clear (%d): %s\n", static_cast<int>(s), err ? err : "?");
                    lua_pop(L, 1);
                }
                if (upd_ref != LUA_NOREF) luaL_unref(L, LUA_REGISTRYINDEX, upd_ref);
                luaL_unref(L, LUA_REGISTRYINDEX, clr_ref);
            };
        } else if (upd_ref != LUA_NOREF) {
            hooks.on_clear = [L, upd_ref](int32 /*s*/) {
                luaL_unref(L, LUA_REGISTRYINDEX, upd_ref);
            };
        }

        if (has_any) {
            EntityManager::SetSlotHooks(slot, hooks);
        }
    }

    int Lua_EntitiesSetHooks(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        luaL_checktype(L, 2, LUA_TTABLE);
        if (slot < 0 || slot >= static_cast<int32>(SpritePool::Count())) {
            lua_pushboolean(L, 0);
            return 1;
        }
        EntityManager::ClearSlotHooks(slot);
        ApplySlotHooksFromTable(L, 2, slot);
        lua_pushboolean(L, 1);
        return 1;
    }

    int Lua_EntitiesClearHooks(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (slot >= 0 && slot < static_cast<int32>(SpritePool::Count())) {
            EntityManager::ClearSlotHooks(slot);
        }
        return 0;
    }

    uint32 ResolveBehaviorMaskArg(lua_State* L, int idx) {
        if (lua_isinteger(L, idx))
            return static_cast<uint32>(lua_tointeger(L, idx));
        if (lua_type(L, idx) == LUA_TSTRING)
            return LuaConstants::FindBehavior(lua_tostring(L, idx));
        if (lua_istable(L, idx)) {
            uint32 mask = 0;
            size_t len = lua_rawlen(L, idx);
            for (size_t i = 1; i <= len; ++i) {
                lua_rawgeti(L, idx, static_cast<lua_Integer>(i));
                if (lua_type(L, -1) == LUA_TSTRING)
                    mask |= LuaConstants::FindBehavior(lua_tostring(L, -1));
                else if (lua_isinteger(L, -1))
                    mask |= static_cast<uint32>(lua_tointeger(L, -1));
                lua_pop(L, 1);
            }
            return mask;
        }
        return 0;
    }

    uint8 ResolveSpriteIdArg(lua_State* L, int idx) {
        if (lua_type(L, idx) == LUA_TSTRING) {
            uint8 id = 0;
            if (LuaConstants::FindSprite(lua_tostring(L, idx), id))
                return id;
            printf("[Lua WARNING] Unknown sprite name '%s'\n", lua_tostring(L, idx));
            return 0;
        }
        return static_cast<uint8>(luaL_checkinteger(L, idx));
    }

    int Lua_EntitiesAddBehavior(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        uint32 mask = ResolveBehaviorMaskArg(L, 2);
        Entity* e = EntityManager::FindById(id);
        if (!e) { lua_pushboolean(L, 0); return 1; }
        e->behaviors |= mask;
        lua_pushboolean(L, 1);
        return 1;
    }

    int Lua_EntitiesRemoveBehavior(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        uint32 mask = ResolveBehaviorMaskArg(L, 2);
        Entity* e = EntityManager::FindById(id);
        if (!e) { lua_pushboolean(L, 0); return 1; }
        e->behaviors &= ~mask;
        lua_pushboolean(L, 1);
        return 1;
    }

    int Lua_EntitiesSetBehaviors(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        uint32 mask = ResolveBehaviorMaskArg(L, 2);
        Entity* e = EntityManager::FindById(id);
        if (!e) { lua_pushboolean(L, 0); return 1; }
        e->behaviors = mask;
        lua_pushboolean(L, 1);
        return 1;
    }

    int Lua_EntitiesGetBehaviors(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        Entity* e = EntityManager::FindById(id);
        if (!e) { lua_pushnil(L); return 1; }
        lua_pushinteger(L, static_cast<lua_Integer>(e->behaviors));
        return 1;
    }

    int Lua_EntitiesGetEffectiveBehaviors(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        Entity* e = EntityManager::FindById(id);
        if (!e) { lua_pushnil(L); return 1; }
        lua_pushinteger(L, static_cast<lua_Integer>(EntityManager::GetEffectiveBehaviors(e)));
        return 1;
    }

    int Lua_EntitiesHasBehavior(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        uint32 mask = ResolveBehaviorMaskArg(L, 2);
        Entity* e = EntityManager::FindById(id);
        if (!e) { lua_pushboolean(L, 0); return 1; }
        lua_pushboolean(L, (EntityManager::GetEffectiveBehaviors(e) & mask) == mask ? 1 : 0);
        return 1;
    }

    int Lua_EntitiesSetTypeBehaviorOverride(lua_State* L) {
        const char* type_name = luaL_checkstring(L, 1);
        uint32 mask = ResolveBehaviorMaskArg(L, 2);
        auto ov = EntityManager::GetTypeBehaviorOverride(type_name);
        if (lua_isnil(L, 3)) {
            ov.force_on &= ~mask;
            ov.force_off &= ~mask;
        } else if (lua_toboolean(L, 3)) {
            ov.force_on |= mask;
            ov.force_off &= ~mask;
        } else {
            ov.force_off |= mask;
            ov.force_on &= ~mask;
        }
        EntityManager::SetTypeBehaviorOverride(type_name, ov);
        return 0;
    }

    int Lua_EntitiesClearTypeBehaviorOverride(lua_State* L) {
        if (lua_isstring(L, 1))
            EntityManager::ClearTypeBehaviorOverride(lua_tostring(L, 1));
        else
            EntityManager::ClearAllTypeBehaviorOverrides();
        return 0;
    }

    int Lua_EntitiesSetGlobalBehaviorOverride(lua_State* L) {
        uint32 mask = ResolveBehaviorMaskArg(L, 1);
        int state = -1;
        if (!lua_isnil(L, 2))
            state = lua_toboolean(L, 2) ? 1 : 0;
        EntityManager::SetGlobalBehaviorOverride(mask, state);
        return 0;
    }

    int Lua_EntitiesClearGlobalBehaviorOverride(lua_State* /*L*/) {
        EntityManager::ClearGlobalBehaviorOverride();
        return 0;
    }

    int Lua_EntitiesSetTypeHooks(lua_State* L) {
        uint8 sid = ResolveSpriteIdArg(L, 1);
        luaL_checktype(L, 2, LUA_TTABLE);
        EntityManager::SlotHooks hooks;
        lua_getfield(L, 2, "disable_ai");
        if (lua_isboolean(L, -1)) hooks.disable_ai = lua_toboolean(L, -1) != 0;
        lua_pop(L, 1);
        int upd_ref = CaptureOptFunc(L, 2, "on_update");
        if (upd_ref != LUA_NOREF) {
            hooks.on_update = [L, upd_ref](int32 s) {
                lua_rawgeti(L, LUA_REGISTRYINDEX, upd_ref);
                lua_pushinteger(L, s);
                PushLegacyEntityTable(L, s);
                if (lua_pcall(L, 2, 0, 0) != LUA_OK) {
                    const char* err = lua_tostring(L, -1);
                    printf("[Lua ERROR] type.on_update (%d): %s\n", static_cast<int>(s), err ? err : "?");
                    lua_pop(L, 1);
                }
            };
        }
        EntityManager::SetTypeHooks(sid, hooks);
        return 0;
    }

    int Lua_EntitiesClearTypeHooks(lua_State* L) {
        if (lua_isnoneornil(L, 1))
            EntityManager::ClearAllTypeHooks();
        else
            EntityManager::ClearTypeHooks(ResolveSpriteIdArg(L, 1));
        return 0;
    }

    int Lua_EntitiesSetGlobalHooks(lua_State* L) {
        luaL_checktype(L, 1, LUA_TTABLE);
        EntityManager::SlotHooks hooks;
        lua_getfield(L, 1, "disable_ai");
        if (lua_isboolean(L, -1)) hooks.disable_ai = lua_toboolean(L, -1) != 0;
        lua_pop(L, 1);
        int upd_ref = CaptureOptFunc(L, 1, "on_update");
        if (upd_ref != LUA_NOREF) {
            hooks.on_update = [L, upd_ref](int32 s) {
                lua_rawgeti(L, LUA_REGISTRYINDEX, upd_ref);
                lua_pushinteger(L, s);
                PushLegacyEntityTable(L, s);
                if (lua_pcall(L, 2, 0, 0) != LUA_OK) {
                    const char* err = lua_tostring(L, -1);
                    printf("[Lua ERROR] global.on_update (%d): %s\n", static_cast<int>(s), err ? err : "?");
                    lua_pop(L, 1);
                }
            };
        }
        EntityManager::SetGlobalHooks(hooks);
        return 0;
    }

    int Lua_EntitiesClearGlobalHooks(lua_State* /*L*/) {
        EntityManager::ClearGlobalHooks();
        return 0;
    }

    int Lua_EntitiesSpawnVanilla(lua_State* L) {
        uint8 sprite_id = ResolveSpriteIdArg(L, 1);
        uint16 px = static_cast<uint16>(luaL_optinteger(L, 2, player.xpos()));
        uint16 py = static_cast<uint16>(luaL_optinteger(L, 3, player.ypos()));

        // Prefer extended slots (12+) and grow the dynamic std::vector pool on demand
        // with NO fixed 12, 64, or 255 cap.
        int32 k = SpritePool::AllocateSlot(true);
        if (k < 0) {
            lua_pushinteger(L, -1);
            return 1;
        }
        Sprite s(k);
        s.spriteid() = sprite_id;
        s.current_status() = 1; // Init next frame
        s.set_xpos(px);
        s.set_ypos(py);
        s.xspeed() = 0;
        s.yspeed() = 0;
        InitializeNormalSpriteRAMTables(k);
        AssignEntityForSlot(k, sprite_id);
        bool persist = false;
        if (lua_istable(L, 4)) {
            lua_getfield(L, 4, "persistent");
            if (lua_isboolean(L, -1))
                persist = lua_toboolean(L, -1) != 0;
            lua_pop(L, 1);
            ApplySlotHooksFromTable(L, 4, k);
        }
        EntityManager::SetSlotPersistent(k, persist);
        lua_pushinteger(L, k);
        return 1;
    }

    int Lua_EntitiesDestroy(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        if (EntityManager::FindById(id)) {
            lua_pushboolean(L, EntityManager::DestroyById(id) ? 1 : 0);
            return 1;
        }
        if (id >= 0 && id < static_cast<int32>(SpritePool::Count())) {
            if (g_sprite_slots[id].current_status == SpritePool::kStatusCustomEntity &&
                active_entities[id] && active_entities[id]->is_dynamic) {
                active_entities[id]->Destroy();
                lua_pushboolean(L, 1);
                return 1;
            }
            Sprite(id).current_status() = 0;
            lua_pushboolean(L, 1);
            return 1;
        }
        lua_pushboolean(L, 0);
        return 1;
    }

    int Lua_EntitiesClearDynamic(lua_State* /*L*/) {
        EntityManager::ClearDynamic();
        return 0;
    }

    int Lua_EntitiesGet(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        if (Entity* e = EntityManager::FindById(id)) {
            PushDynamicEntityTable(L, e);
            return 1;
        }
        if (id >= 0 && id < static_cast<int32>(SpritePool::Count())) {
            if (g_sprite_slots[id].current_status == SpritePool::kStatusCustomEntity &&
                active_entities[id] && active_entities[id]->is_dynamic) {
                PushDynamicEntityTable(L, active_entities[id]);
                return 1;
            }
            PushLegacyEntityTable(L, id);
            return 1;
        }
        lua_pushnil(L);
        return 1;
    }

    // Lee un campo individual de una entidad (legacy slot o dynamic).
    // Útil para componentes y mods que necesitan un solo valor sin cargar la tabla completa.
    int Lua_EntitiesGetField(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        const char* key = luaL_checkstring(L, 2);

        Entity* e = EntityManager::FindById(id);
        if (!e && id >= 0 && id < static_cast<int32>(SpritePool::Count()) &&
            g_sprite_slots[id].current_status == SpritePool::kStatusCustomEntity &&
            active_entities[id] && active_entities[id]->is_dynamic) {
            e = active_entities[id];
        }

        if (!e && id >= 0 && id < static_cast<int32>(SpritePool::Count())) {
            Sprite s(id);
            if (std::strcmp(key, "x") == 0) {
                lua_pushinteger(L, static_cast<lua_Integer>(s.xpos()));
            } else if (std::strcmp(key, "y") == 0) {
                lua_pushinteger(L, static_cast<lua_Integer>(s.ypos()));
            } else if (std::strcmp(key, "vx") == 0) {
                lua_pushinteger(L, static_cast<lua_Integer>(static_cast<int8>(s.xspeed())));
            } else if (std::strcmp(key, "vy") == 0) {
                lua_pushinteger(L, static_cast<lua_Integer>(static_cast<int8>(s.yspeed())));
            } else if (std::strcmp(key, "status") == 0) {
                lua_pushinteger(L, static_cast<lua_Integer>(s.current_status()));
            } else if (std::strcmp(key, "sprite_id") == 0) {
                lua_pushinteger(L, static_cast<lua_Integer>(s.spriteid()));
            } else if (std::strcmp(key, "persistent") == 0) {
                lua_pushboolean(L, EntityManager::IsSlotPersistent(id) ? 1 : 0);
            } else {
                lua_pushnil(L);
            }
            return 1;
        }

        if (!e) {
            lua_pushnil(L);
            return 1;
        }
        if (std::strcmp(key, "x") == 0) lua_pushnumber(L, static_cast<lua_Number>(e->x));
        else if (std::strcmp(key, "y") == 0) lua_pushnumber(L, static_cast<lua_Number>(e->y));
        else if (std::strcmp(key, "vx") == 0) lua_pushnumber(L, static_cast<lua_Number>(e->vx));
        else if (std::strcmp(key, "vy") == 0) lua_pushnumber(L, static_cast<lua_Number>(e->vy));
        else if (std::strcmp(key, "width") == 0) lua_pushnumber(L, static_cast<lua_Number>(e->width));
        else if (std::strcmp(key, "height") == 0) lua_pushnumber(L, static_cast<lua_Number>(e->height));
        else if (std::strcmp(key, "texture") == 0) lua_pushstring(L, e->texture_id.c_str());
        else if (std::strcmp(key, "layer") == 0) lua_pushinteger(L, static_cast<lua_Integer>(e->draw_layer));
        else if (std::strcmp(key, "use_physics") == 0) lua_pushboolean(L, e->use_physics ? 1 : 0);
        else if (std::strcmp(key, "use_gravity") == 0) lua_pushboolean(L, e->use_gravity ? 1 : 0);
        else if (std::strcmp(key, "gravity") == 0) lua_pushnumber(L, static_cast<lua_Number>(e->gravity));
        else if (std::strcmp(key, "flip_x") == 0) lua_pushboolean(L, e->flip_x ? 1 : 0);
        else if (std::strcmp(key, "flip_y") == 0) lua_pushboolean(L, e->flip_y ? 1 : 0);
        else if (std::strcmp(key, "opacity") == 0) lua_pushinteger(L, static_cast<lua_Integer>(e->opacity));
        else if (std::strcmp(key, "persistent") == 0) lua_pushboolean(L, e->persistent ? 1 : 0);
        else if (std::strcmp(key, "slot") == 0) lua_pushinteger(L, static_cast<lua_Integer>(e->slot));
        else if (std::strcmp(key, "is_carried") == 0) lua_pushboolean(L, e->is_carried ? 1 : 0);
        else if (std::strcmp(key, "is_kicked") == 0) lua_pushboolean(L, e->is_kicked ? 1 : 0);
        else if (std::strcmp(key, "is_stunned") == 0) lua_pushboolean(L, e->is_stunned ? 1 : 0);
        else if (std::strcmp(key, "kick_grace") == 0) lua_pushinteger(L, static_cast<lua_Integer>(e->kick_grace));
        else {
            lua_pushnil(L);
        }
        return 1;
    }

    // -------------------------------------------------------------------------
    // smw.component.* bindings (Fase 3: componentes per-instance)
    // -------------------------------------------------------------------------

    // Registra un componente globalmente.
    // def = { behaviors = {"gravity", "solid_terrain", ...},
    //         on_update = function(id, ent) ... end,
    //         on_stomp = function(id, ent) ... end,
    //         on_shell_hit = function(id, ent) ... end,
    //         on_fireball_hit = function(id, ent) ... end,
    //         on_player_collide = function(id, ent) ... end,
    //         on_entity_collide = function(id, ent, other_slot, other_sprite_id, other_is_dynamic) ... end,
    //         on_clear = function(id, ent) ... end }
    int Lua_ComponentRegister(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        luaL_checktype(L, 2, LUA_TTABLE);

        EntityManager::ComponentDef def;

        // behaviors
        lua_getfield(L, 2, "behaviors");
        if (lua_istable(L, -1)) {
            size_t len = lua_rawlen(L, -1);
            for (size_t i = 1; i <= len; ++i) {
                lua_rawgeti(L, -1, static_cast<lua_Integer>(i));
                if (lua_type(L, -1) == LUA_TSTRING) {
                    def.behavior_flags |= BehaviorMaskFromName(lua_tostring(L, -1));
                } else if (lua_isinteger(L, -1)) {
                    def.behavior_flags |= static_cast<uint32>(lua_tointeger(L, -1));
                }
                lua_pop(L, 1);
            }
        }
        lua_pop(L, 1);

        // Callbacks (opcionales)
        def.on_update_ref = CaptureOptFunc(L, 2, "on_update");
        def.on_stomp_ref = CaptureOptFunc(L, 2, "on_stomp");
        def.on_shell_hit_ref = CaptureOptFunc(L, 2, "on_shell_hit");
        def.on_fireball_hit_ref = CaptureOptFunc(L, 2, "on_fireball_hit");
        def.on_player_collide_ref = CaptureOptFunc(L, 2, "on_player_collide");
        def.on_entity_collide_ref = CaptureOptFunc(L, 2, "on_entity_collide");
        def.on_clear_ref = CaptureOptFunc(L, 2, "on_clear");

        EntityManager::RegisterComponent(name, def);
        lua_pushboolean(L, 1);
        return 1;
    }

    int Lua_ComponentList(lua_State* L) {
        lua_newtable(L);
        int idx = 1;
        for (const auto& name : EntityManager::ListComponents()) {
            lua_pushstring(L, name.c_str());
            lua_rawseti(L, -2, idx++);
        }
        return 1;
    }

    // smw.entities.add_component(id, component_name)
    int Lua_EntitiesAddComponent(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        const char* name = luaL_checkstring(L, 2);
        Entity* e = EntityManager::FindById(id);
        if (!e) {
            lua_pushboolean(L, 0);
            return 1;
        }
        EntityManager::AddComponent(e->dynamic_id, name);
        lua_pushboolean(L, 1);
        return 1;
    }

    // smw.entities.remove_component(id, component_name)
    int Lua_EntitiesRemoveComponent(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        const char* name = luaL_checkstring(L, 2);
        Entity* e = EntityManager::FindById(id);
        if (!e) {
            lua_pushboolean(L, 0);
            return 1;
        }
        EntityManager::RemoveComponent(e->dynamic_id, name);
        lua_pushboolean(L, 1);
        return 1;
    }

    // smw.entities.has_component(id, component_name)
    int Lua_EntitiesHasComponent(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        const char* name = luaL_checkstring(L, 2);
        Entity* e = EntityManager::FindById(id);
        if (!e) {
            lua_pushboolean(L, 0);
            return 1;
        }
        lua_pushboolean(L, EntityManager::HasComponent(e->dynamic_id, name) ? 1 : 0);
        return 1;
    }

    // smw.entities.get_components(id) -> tabla de nombres
    int Lua_EntitiesGetComponents(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        Entity* e = EntityManager::FindById(id);
        if (!e) {
            lua_pushnil(L);
            return 1;
        }
        auto comps = EntityManager::GetComponents(e->dynamic_id);
        lua_newtable(L);
        int idx = 1;
        for (const auto& name : comps) {
            lua_pushstring(L, name.c_str());
            lua_rawseti(L, -2, idx++);
        }
        return 1;
    }

    int Lua_EntitiesSet(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        const char* key = luaL_checkstring(L, 2);

        Entity* e = EntityManager::FindById(id);
        if (!e && id >= 0 && id < static_cast<int32>(SpritePool::Count()) &&
            g_sprite_slots[id].current_status == SpritePool::kStatusCustomEntity &&
            active_entities[id] && active_entities[id]->is_dynamic) {
            e = active_entities[id];
        }

        if (!e && id >= 0 && id < static_cast<int32>(SpritePool::Count())) {
            Sprite s(id);
            if (std::strcmp(key, "x") == 0) s.set_xpos(static_cast<uint16>(luaL_checknumber(L, 3)));
            else if (std::strcmp(key, "y") == 0) s.set_ypos(static_cast<uint16>(luaL_checknumber(L, 3)));
            else if (std::strcmp(key, "vx") == 0) s.xspeed() = static_cast<uint8>(static_cast<int8>(luaL_checkinteger(L, 3)));
            else if (std::strcmp(key, "vy") == 0) s.yspeed() = static_cast<uint8>(static_cast<int8>(luaL_checkinteger(L, 3)));
            else if (std::strcmp(key, "status") == 0) s.current_status() = static_cast<uint8>(luaL_checkinteger(L, 3));
            else if (std::strcmp(key, "sprite_id") == 0) s.spriteid() = static_cast<uint8>(luaL_checkinteger(L, 3));
            else if (std::strcmp(key, "persistent") == 0) EntityManager::SetSlotPersistent(id, lua_toboolean(L, 3) != 0);
            return 0;
        }

        if (!e) return 0;
        bool sync_slot = false;
        if (std::strcmp(key, "x") == 0) { e->x = static_cast<float>(luaL_checknumber(L, 3)); sync_slot = true; }
        else if (std::strcmp(key, "y") == 0) { e->y = static_cast<float>(luaL_checknumber(L, 3)); sync_slot = true; }
        else if (std::strcmp(key, "vx") == 0) { e->vx = static_cast<float>(luaL_checknumber(L, 3)); sync_slot = true; }
        else if (std::strcmp(key, "vy") == 0) { e->vy = static_cast<float>(luaL_checknumber(L, 3)); sync_slot = true; }
        else if (std::strcmp(key, "width") == 0) { e->width = static_cast<float>(luaL_checknumber(L, 3)); sync_slot = true; }
        else if (std::strcmp(key, "height") == 0) { e->height = static_cast<float>(luaL_checknumber(L, 3)); sync_slot = true; }
        else if (std::strcmp(key, "texture") == 0) e->texture_id = luaL_checkstring(L, 3);
        else if (std::strcmp(key, "layer") == 0) e->draw_layer = static_cast<int32>(luaL_checkinteger(L, 3));
        else if (std::strcmp(key, "use_physics") == 0) e->use_physics = lua_toboolean(L, 3) != 0;
        else if (std::strcmp(key, "use_gravity") == 0) e->use_gravity = lua_toboolean(L, 3) != 0;
        else if (std::strcmp(key, "gravity") == 0) e->gravity = static_cast<float>(luaL_checknumber(L, 3));
        else if (std::strcmp(key, "flip_x") == 0) e->flip_x = lua_toboolean(L, 3) != 0;
        else if (std::strcmp(key, "flip_y") == 0) e->flip_y = lua_toboolean(L, 3) != 0;
        else if (std::strcmp(key, "opacity") == 0) e->opacity = static_cast<uint8>(std::clamp<lua_Integer>(luaL_checkinteger(L, 3), 0, 255));
        else if (std::strcmp(key, "persistent") == 0) e->persistent = lua_toboolean(L, 3) != 0;
        else if (std::strcmp(key, "is_carried") == 0) e->is_carried = lua_toboolean(L, 3) != 0;
        else if (std::strcmp(key, "is_kicked") == 0) e->is_kicked = lua_toboolean(L, 3) != 0;
        else if (std::strcmp(key, "is_stunned") == 0) e->is_stunned = lua_toboolean(L, 3) != 0;
		else if (std::strcmp(key, "kick_grace") == 0) e->kick_grace = static_cast<int32>(luaL_checkinteger(L, 3));
        if (sync_slot && e->slot >= 0) {
            e->SyncToSlot();
        }
        return 0;
    }

    int Lua_EntitiesGetProp(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        const char* key = luaL_checkstring(L, 2);
        Entity* e = EntityManager::FindById(id);
        if (!e) { lua_pushnil(L); return 1; }
        auto it = e->props.find(key);
        if (it == e->props.end()) { lua_pushnil(L); return 1; }
        lua_pushnumber(L, it->second);
        return 1;
    }

    int Lua_EntitiesSetProp(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        const char* key = luaL_checkstring(L, 2);
        double val = luaL_checknumber(L, 3);
        Entity* e = EntityManager::FindById(id);
        if (e) e->props[key] = val;
        return 0;
    }

    int Lua_EntitiesList(lua_State* L) {
        lua_newtable(L);
        int idx = 1;
        for (size_t k = 0; k < SpritePool::Count(); ++k) {
            uint8 st = g_sprite_slots[k].current_status;
            if (st != 0 && st != SpritePool::kStatusCustomEntity) {
                PushLegacyEntityTable(L, static_cast<int32>(k));
                lua_rawseti(L, -2, idx++);
            }
        }
        for (Entity* e : EntityManager::DynamicEntities()) {
            if (e && !e->pending_destroy) {
                PushDynamicEntityTable(L, e);
                lua_rawseti(L, -2, idx++);
            }
        }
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

    // -------------------------------------------------------------------------
    // smw.physics.* bindings (Fase 4: módulos vanilla de SMW expuestos a Lua)
    // -------------------------------------------------------------------------
    int Lua_PhysicsSyncToSlot(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        EntityManager::SyncToSlot(slot);
        return 0;
    }
    int Lua_PhysicsSyncFromSlot(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        EntityManager::SyncFromSlot(slot);
        return 0;
    }
    int Lua_PhysicsApplyGravity(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        EntityManager::ApplyGravity(slot);
        return 0;
    }
    int Lua_PhysicsApplyLevelCollision(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        EntityManager::ApplyLevelCollision(slot);
        return 0;
    }
    int Lua_PhysicsApplyPositionX(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        EntityManager::ApplyPositionX(slot);
        return 0;
    }
    int Lua_PhysicsApplyPositionY(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        EntityManager::ApplyPositionY(slot);
        return 0;
    }
    int Lua_PhysicsCheckFloor(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        lua_pushboolean(L, EntityManager::CheckFloor(slot) ? 1 : 0);
        return 1;
    }
    int Lua_PhysicsCheckWall(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        lua_pushboolean(L, EntityManager::CheckWall(slot) ? 1 : 0);
        return 1;
    }
    int Lua_PhysicsCheckCeiling(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        lua_pushboolean(L, EntityManager::CheckCeiling(slot) ? 1 : 0);
        return 1;
    }
    int Lua_PhysicsSetYSpeedSlope(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        EntityManager::SetYSpeedBasedOnSlope(slot);
        return 0;
    }
    int Lua_PhysicsChangeDirection(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        EntityManager::ChangeDirection(slot);
        return 0;
    }
    int Lua_PhysicsPositionNextToPlayer(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        EntityManager::PositionNextToPlayer(slot);
        return 0;
    }
    int Lua_PhysicsGetKickSpeed(lua_State* L) {
        int32 index = static_cast<int32>(luaL_checkinteger(L, 1));
        lua_pushinteger(L, static_cast<lua_Integer>(EntityManager::GetKickSpeed(index)));
        return 1;
    }
    int Lua_PhysicsThrowShell(lua_State* L) {
        int32 dynamic_id = static_cast<int32>(luaL_checkinteger(L, 1));
        bool upward = lua_toboolean(L, 2) != 0;
        EntityManager::ThrowShell(dynamic_id, upward);
        return 0;
    }
    int Lua_PhysicsIsPlayerCarrying(lua_State* L) {
        lua_pushboolean(L, EntityManager::IsPlayerCarrying() ? 1 : 0);
        return 1;
    }
    int Lua_PhysicsGetCarryFlag1(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(EntityManager::GetPlayerCarryingFlag1()));
        return 1;
    }
    int Lua_PhysicsGetCarryFlag2(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(EntityManager::GetPlayerCarryingFlag2()));
        return 1;
    }
    int Lua_PhysicsSetCarryFlags(lua_State* L) {
        uint8 f1 = static_cast<uint8>(luaL_checkinteger(L, 1));
        uint8 f2 = static_cast<uint8>(luaL_checkinteger(L, 2));
        EntityManager::SetPlayerCarrying(f1, f2);
        return 0;
    }
    int Lua_PhysicsIsHoldingRun(lua_State* L) {
        lua_pushboolean(L, EntityManager::IsPlayerHoldingRun() ? 1 : 0);
        return 1;
    }
    int Lua_PhysicsIsHoldingDown(lua_State* L) {
        lua_pushboolean(L, EntityManager::IsPlayerHoldingDown() ? 1 : 0);
        return 1;
    }
    int Lua_PhysicsGetPlayerFacing(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(EntityManager::GetPlayerFacingDirection()));
        return 1;
    }
    int Lua_PhysicsGetPlayerXSpeed(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(EntityManager::GetPlayerXSpeed()));
        return 1;
    }
    int Lua_PhysicsGetPlayerYSpeed(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(EntityManager::GetPlayerYSpeed()));
        return 1;
    }
    int Lua_PhysicsIsPlayerOnYoshi(lua_State* L) {
        lua_pushboolean(L, EntityManager::IsPlayerOnYoshi() ? 1 : 0);
        return 1;
    }
    int Lua_PhysicsPlayerHurt(lua_State* L) {
        EntityManager::PlayerHurt();
        return 0;
    }
    int Lua_PhysicsPlayerStompBounce(lua_State* L) {
        EntityManager::PlayerStompBounce();
        return 0;
    }

    // -------------------------------------------------------------------------
    // smw.animations.* bindings (Fase 1: animaciones automaticas estilo Unity)
    // -------------------------------------------------------------------------
    int Lua_AnimationsCreateClip(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        luaL_checktype(L, 2, LUA_TTABLE);

        AnimationClip clip;
        clip.name = name;

        lua_getfield(L, 2, "fps");
        if (lua_isnumber(L, -1)) clip.fps = static_cast<float>(lua_tonumber(L, -1));
        lua_pop(L, 1);

        lua_getfield(L, 2, "loop");
        if (lua_isboolean(L, -1)) clip.loop = lua_toboolean(L, -1);
        lua_pop(L, 1);

        lua_getfield(L, 2, "ping_pong");
        if (lua_isboolean(L, -1)) clip.ping_pong = lua_toboolean(L, -1);
        lua_pop(L, 1);

        lua_getfield(L, 2, "frames");
        if (lua_istable(L, -1)) {
            size_t len = lua_rawlen(L, -1);
            for (size_t i = 1; i <= len; ++i) {
                lua_rawgeti(L, -1, static_cast<lua_Integer>(i));
                if (lua_istable(L, -1)) {
                    AnimationFrame frame;
                    lua_getfield(L, -1, "texture");
                    if (lua_isstring(L, -1)) frame.texture_id = lua_tostring(L, -1);
                    lua_pop(L, 1);

                    lua_getfield(L, -1, "duration");
                    if (lua_isnumber(L, -1)) frame.duration = static_cast<float>(lua_tonumber(L, -1));
                    lua_pop(L, 1);

                    clip.frames.push_back(std::move(frame));
                }
                lua_pop(L, 1);
            }
        }
        lua_pop(L, 1);

        g_animation_clips[name] = std::move(clip);
        lua_pushboolean(L, 1);
        return 1;
    }

    int Lua_AnimationsPlay(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        const char* clip_name = luaL_checkstring(L, 2);

        auto it = g_animation_clips.find(clip_name);
        if (it == g_animation_clips.end()) {
            lua_pushnil(L);
            lua_pushstring(L, "Animation clip not found");
            return 2;
        }

        auto& anim = g_entity_animators[id];
        anim.clip_name = clip_name;
        anim.current_frame = 0;
        anim.timer = 0.0f;
        anim.playing = true;
        anim.ping_pong_forward = true;
        anim.ended = false;

        lua_pushboolean(L, 1);
        return 1;
    }

    int Lua_AnimationsPause(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        auto it = g_entity_animators.find(id);
        if (it != g_entity_animators.end())
            it->second.playing = false;
        lua_pushboolean(L, 1);
        return 1;
    }

    int Lua_AnimationsResume(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        auto it = g_entity_animators.find(id);
        if (it != g_entity_animators.end())
            it->second.playing = true;
        lua_pushboolean(L, 1);
        return 1;
    }

    int Lua_AnimationsStop(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        auto it = g_entity_animators.find(id);
        if (it != g_entity_animators.end()) {
            it->second.playing = false;
            it->second.current_frame = 0;
            it->second.timer = 0.0f;
            it->second.ended = false;
            it->second.ping_pong_forward = true;
        }
        lua_pushboolean(L, 1);
        return 1;
    }

    int Lua_AnimationsSetSpeed(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        float speed = static_cast<float>(luaL_checknumber(L, 2));
        auto it = g_entity_animators.find(id);
        if (it != g_entity_animators.end())
            it->second.speed = speed;
        lua_pushboolean(L, 1);
        return 1;
    }

    int Lua_AnimationsGetState(lua_State* L) {
        int32 id = static_cast<int32>(luaL_checkinteger(L, 1));
        auto it = g_entity_animators.find(id);
        if (it == g_entity_animators.end()) {
            lua_pushnil(L);
            return 1;
        }
        const auto& anim = it->second;
        lua_newtable(L);
        lua_pushboolean(L, anim.playing ? 1 : 0);  lua_setfield(L, -2, "playing");
        lua_pushstring(L, anim.clip_name.c_str()); lua_setfield(L, -2, "clip");
        lua_pushinteger(L, anim.current_frame);    lua_setfield(L, -2, "frame");
        lua_pushnumber(L, anim.timer);             lua_setfield(L, -2, "timer");
        lua_pushnumber(L, anim.speed);             lua_setfield(L, -2, "speed");
        lua_pushboolean(L, anim.ended ? 1 : 0);    lua_setfield(L, -2, "ended");
        return 1;
    }

    // -------------------------------------------------------------------------
    // smw.camera.*, smw.level.*, smw.input.*, smw.ram.* bindings
    // -------------------------------------------------------------------------
    int Lua_CameraGet(lua_State* L) {
        lua_newtable(L);
        lua_pushinteger(L, mirror.current_layer1_xpos()); lua_setfield(L, -2, "x");
        lua_pushinteger(L, mirror.current_layer1_ypos()); lua_setfield(L, -2, "y");
        lua_pushinteger(L, mirror.current_layer2_xpos()); lua_setfield(L, -2, "layer2_x");
        lua_pushinteger(L, mirror.current_layer2_ypos()); lua_setfield(L, -2, "layer2_y");
        return 1;
    }

    int Lua_CameraShake(lua_State* L) {
        int new_val = static_cast<int>(std::clamp<lua_Integer>(luaL_checkinteger(L, 1), 0, 255));
        // Solo activar screen shake si no hay uno en curso. Evita que llamadas
        // cada frame (p. ej. on_entity_collide en solapamiento continuo con
        // Yoshi u otro sprite) mantengan timers.shake_layer1() resetado
        // perpetuamente, lo que desplazaría la capa 1 constantemente.
        if (timers.shake_layer1() == 0)
            timers.shake_layer1() = static_cast<uint8>(new_val);
        return 0;
    }

    int Lua_LevelGetInfo(lua_State* L) {
        lua_newtable(L);
        PlayerData pd = player.CaptureNative();
        lua_pushinteger(L, overworld.level_number_lo()); lua_setfield(L, -2, "level_num");
        lua_pushinteger(L, misc.exit_level_action());    lua_setfield(L, -2, "exit_action");
        lua_pushinteger(L, pd.coins);                    lua_setfield(L, -2, "coins");
        lua_pushinteger(L, pd.lives);                    lua_setfield(L, -2, "lives");
        lua_pushinteger(L, player.current_power_up());   lua_setfield(L, -2, "powerup");
        return 1;
    }

    int Lua_LevelComplete(lua_State* L) {
        uint8 exit_action = static_cast<uint8>(luaL_optinteger(L, 1, 1));
        misc.exit_level_action() = exit_action;
        EventSystem::EmitLevelComplete(exit_action);
        return 0;
    }

    int Lua_LevelGetTile(lua_State* L) {
        int32 wx = static_cast<int32>(luaL_checknumber(L, 1));
        int32 wy = static_cast<int32>(luaL_checknumber(L, 2));
        lua_pushinteger(L, LevelCollision::GetMap16At(wx, wy));
        return 1;
    }

    int Lua_LevelIsSolid(lua_State* L) {
        int32 wx = static_cast<int32>(luaL_checknumber(L, 1));
        int32 wy = static_cast<int32>(luaL_checknumber(L, 2));
        lua_pushboolean(L, LevelCollision::IsSolidAt(wx, wy) ? 1 : 0);
        return 1;
    }

    uint8 ButtonMaskFromName(const char* name) {
        if (!name) return 0;
        std::string s(name);
        std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
        if (s == "right")  return 0x01;
        if (s == "left")   return 0x02;
        if (s == "down")   return 0x04;
        if (s == "up")     return 0x08;
        if (s == "start")  return 0x10;
        if (s == "select") return 0x20;
        if (s == "y" || s == "x") return 0x40;
        if (s == "b" || s == "a") return 0x80;
        return 0;
    }

    int Lua_InputGet(lua_State* L) {
        lua_newtable(L);
        lua_pushinteger(L, io.controller_hold1());  lua_setfield(L, -2, "hold1");
        lua_pushinteger(L, io.controller_press1()); lua_setfield(L, -2, "press1");
        lua_pushinteger(L, io.controller_hold2());  lua_setfield(L, -2, "hold2");
        lua_pushinteger(L, io.controller_press2()); lua_setfield(L, -2, "press2");
        return 1;
    }

    int Lua_InputIsDown(lua_State* L) {
        const char* btn = luaL_checkstring(L, 1);
        uint8 mask = ButtonMaskFromName(btn);
        lua_pushboolean(L, (io.controller_hold1() & mask) != 0 ? 1 : 0);
        return 1;
    }

    int Lua_InputIsPressed(lua_State* L) {
        const char* btn = luaL_checkstring(L, 1);
        uint8 mask = ButtonMaskFromName(btn);
        lua_pushboolean(L, (io.controller_press1() & mask) != 0 ? 1 : 0);
        return 1;
    }

    int Lua_InputMouse(lua_State* L) {
        auto& eng = LuaScriptEngine::Instance();
        uint32 mask = eng.MouseButtons();
        lua_newtable(L);
        lua_pushinteger(L, eng.MouseX());                lua_setfield(L, -2, "x");
        lua_pushinteger(L, eng.MouseY());                lua_setfield(L, -2, "y");
        lua_pushboolean(L, (mask & 1u) != 0 ? 1 : 0);   lua_setfield(L, -2, "left");
        lua_pushboolean(L, (mask & 2u) != 0 ? 1 : 0);   lua_setfield(L, -2, "middle");
        lua_pushboolean(L, (mask & 4u) != 0 ? 1 : 0);   lua_setfield(L, -2, "right");
        return 1;
    }

    int Lua_RamReadU8(lua_State* L) {
        uint32 addr = static_cast<uint32>(luaL_checkinteger(L, 1)) & 0x1FFFFu;
        lua_pushinteger(L, g_ram[addr]);
        return 1;
    }

    int Lua_RamWriteU8(lua_State* L) {
        uint32 addr = static_cast<uint32>(luaL_checkinteger(L, 1)) & 0x1FFFFu;
        g_ram[addr] = static_cast<uint8>(luaL_checkinteger(L, 2));
        return 0;
    }

    int Lua_RamReadU16(lua_State* L) {
        uint32 addr = static_cast<uint32>(luaL_checkinteger(L, 1)) & 0x1FFFEu;
        uint16 v = static_cast<uint16>(g_ram[addr] | (g_ram[addr + 1] << 8));
        lua_pushinteger(L, v);
        return 1;
    }

    int Lua_RamWriteU16(lua_State* L) {
        uint32 addr = static_cast<uint32>(luaL_checkinteger(L, 1)) & 0x1FFFEu;
        uint16 v = static_cast<uint16>(luaL_checkinteger(L, 2));
        g_ram[addr] = static_cast<uint8>(v & 0xFF);
        g_ram[addr + 1] = static_cast<uint8>((v >> 8) & 0xFF);
        return 0;
    }

    // -------------------------------------------------------------------------
    // smw.game.* — nuevo módulo: estado y bucle del juego
    // -------------------------------------------------------------------------
    int Lua_GameGetMode(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(Game::CurrentMode()));
        return 1;
    }

    int Lua_GameSetMode(lua_State* L) {
        GameMode mode = static_cast<GameMode>(static_cast<uint8>(luaL_checkinteger(L, 1)));
        Game::SetMode(mode);
        return 0;
    }

    int Lua_GameProcessMode(lua_State* L) {
        Game::ProcessMode();
        return 0;
    }

    int Lua_GameRunOneFrame(lua_State* L) {
        Game::RunOneFrame();
        return 0;
    }

    int Lua_GamePollInputs(lua_State* L) {
        Game::PollInputs();
        return 0;
    }

    // -------------------------------------------------------------------------
    // smw.timers.* — nuevo módulo: acceso a todos los temporizadores de SMW
    // -------------------------------------------------------------------------
    int Lua_TimersGetAll(lua_State* L) {
        lua_newtable(L);
        #define TIMER_ENTRY(name) \
            lua_pushinteger(L, static_cast<lua_Integer>(timers.name())); \
            lua_setfield(L, -2, #name);
        TIMER_ENTRY(keep_game_mode_active)
        TIMER_ENTRY(prevent_pause)
        TIMER_ENTRY(wait_before_score_tally)
        TIMER_ENTRY(inflate_from_pballoon)
        TIMER_ENTRY(time_before_lrscroll)
        TIMER_ENTRY(display_bonus_stars)
        TIMER_ENTRY(hdmawindow_scaling_factor)
        TIMER_ENTRY(end_level_via_keyhole)
        TIMER_ENTRY(display_death_message_animation)
        TIMER_ENTRY(time_to_display_death_message)
        TIMER_ENTRY(star_power)
        TIMER_ENTRY(show_victory_pose)
        TIMER_ENTRY(end_level)
        TIMER_ENTRY(level_end_fade)
        TIMER_ENTRY(player_hurt)
        TIMER_ENTRY(display_player_pick_up_pose)
        TIMER_ENTRY(display_player_face_screen_pose)
        TIMER_ENTRY(display_player_kicking_pose)
        TIMER_ENTRY(player_palette_cycle)
        TIMER_ENTRY(display_player_shoot_fireball_pose)
        TIMER_ENTRY(on_swinging_climbing_net_door)
        TIMER_ENTRY(display_player_net_punch_pose)
        TIMER_ENTRY(wait_before_cape_flight_begins)
        TIMER_ENTRY(show_running_frames_before_take_off)
        TIMER_ENTRY(player_slides_when_turing)
        TIMER_ENTRY(cape_flap_animation)
        TIMER_ENTRY(yoshi_tongue_is_out)
        TIMER_ENTRY(change_diving_state)
        TIMER_ENTRY(time_to_float_after_cape_flight)
        TIMER_ENTRY(active_cape_spin)
        TIMER_ENTRY(reznor_bridge_breaking)
        TIMER_ENTRY(bonus_game_end)
        TIMER_ENTRY(blue_pswitch)
        TIMER_ENTRY(silver_pswitch)
        TIMER_ENTRY(shake_layer1)
        TIMER_ENTRY(player_has_pballoon)
        TIMER_ENTRY(yoshi_tongue_init)
        TIMER_ENTRY(yoshi_squatting)
        TIMER_ENTRY(stun_player)
        TIMER_ENTRY(disappearing_sprite)
        TIMER_ENTRY(respawn_sprite)
        TIMER_ENTRY(unused_player_sparkle)
        TIMER_ENTRY(no_yoshi_intro_door_timer)
        TIMER_ENTRY(despawn_lakitu_cloud)
        TIMER_ENTRY(give1up)
        TIMER_ENTRY(wait_before_next_tilting_platform_phase)
        TIMER_ENTRY(destroy_tile_event_unknown)
        TIMER_ENTRY(wait_before_message_window_size_change)
        TIMER_ENTRY(life_exchange_blinking_arrow_frames)
        TIMER_ENTRY(wait_before_layer3_tide_moves_vertically)
        TIMER_ENTRY(title_screen_input_timer)
        TIMER_ENTRY(wait_before_star_launch)
        TIMER_ENTRY(wait_before_next_lightning_flash)
        TIMER_ENTRY(lightning_frame_duration)
        #undef TIMER_ENTRY
        return 1;
    }

    int Lua_TimerGet(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        // Mapeo de nombres de timers a sus accessores. Usamos if-else en cadena
        // para evitar exponer punteros a miembros; cada caso lee el valor actual.
        if (std::string(name) == "star_power") {
            lua_pushinteger(L, static_cast<lua_Integer>(timers.star_power()));
        } else if (std::string(name) == "player_hurt") {
            lua_pushinteger(L, static_cast<lua_Integer>(timers.player_hurt()));
        } else if (std::string(name) == "shake_layer1") {
            lua_pushinteger(L, static_cast<lua_Integer>(timers.shake_layer1()));
        } else if (std::string(name) == "end_level") {
            lua_pushinteger(L, static_cast<lua_Integer>(timers.end_level()));
        } else if (std::string(name) == "give1up") {
            lua_pushinteger(L, static_cast<lua_Integer>(timers.give1up()));
        } else {
            lua_pushnil(L);
        }
        return 1;
    }

    int Lua_TimerSet(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        uint8 value = static_cast<uint8>(luaL_checkinteger(L, 2)) & 0xFFu;
        if (std::string(name) == "star_power") {
            timers.star_power() = value;
        } else if (std::string(name) == "player_hurt") {
            timers.player_hurt() = value;
        } else if (std::string(name) == "shake_layer1") {
            timers.shake_layer1() = value;
        } else if (std::string(name) == "end_level") {
            timers.end_level() = value;
        } else if (std::string(name) == "give1up") {
            timers.give1up() = value;
        } else {
            return luaL_error(L, "unknown timer: %s", name);
        }
        return 0;
    }

    // -------------------------------------------------------------------------
    // smw.player.* — campos individuales adicionales del player
    // -------------------------------------------------------------------------
    int Lua_PlayerGetPowerUp(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(player.current_power_up()));
        return 1;
    }
    int Lua_PlayerSetPowerUp(lua_State* L) {
        player.current_power_up() = static_cast<uint8>(luaL_checkinteger(L, 1));
        return 0;
    }
    int Lua_PlayerGetState(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(player.current_state()));
        return 1;
    }
    int Lua_PlayerSetState(lua_State* L) {
        player.current_state() = static_cast<uint8>(luaL_checkinteger(L, 1));
        return 0;
    }
    int Lua_PlayerGetX(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(player.xpos()));
        return 1;
    }
    int Lua_PlayerSetX(lua_State* L) {
        player.xpos() = static_cast<uint16>(luaL_checkinteger(L, 1));
        return 0;
    }
    int Lua_PlayerGetY(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(player.ypos()));
        return 1;
    }
    int Lua_PlayerSetY(lua_State* L) {
        player.ypos() = static_cast<uint16>(luaL_checkinteger(L, 1));
        return 0;
    }
    int Lua_PlayerGetXSpeed(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(player.xspeed()));
        return 1;
    }
    int Lua_PlayerSetXSpeed(lua_State* L) {
        player.xspeed() = static_cast<uint8>(luaL_checkinteger(L, 1));
        return 0;
    }
    int Lua_PlayerGetYSpeed(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(player.yspeed()));
        return 1;
    }
    int Lua_PlayerSetYSpeed(lua_State* L) {
        player.yspeed() = static_cast<uint8>(luaL_checkinteger(L, 1));
        return 0;
    }
    int Lua_PlayerGetFacing(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(player.facing_direction()));
        return 1;
    }
    int Lua_PlayerSetFacing(lua_State* L) {
        player.facing_direction() = static_cast<uint8>(luaL_checkinteger(L, 1));
        return 0;
    }
    int Lua_PlayerGetLives(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(player.current_life_count()));
        return 1;
    }
    int Lua_PlayerSetLives(lua_State* L) {
        player.current_life_count() = static_cast<uint8>(luaL_checkinteger(L, 1));
        return 0;
    }
    int Lua_PlayerGetCoins(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(player.current_coin_count()));
        return 1;
    }
    int Lua_PlayerSetCoins(lua_State* L) {
        player.current_coin_count() = static_cast<uint8>(luaL_checkinteger(L, 1));
        return 0;
    }
    int Lua_PlayerIsOnYoshi(lua_State* L) {
        lua_pushboolean(L, player.riding_yoshi_flag() != 0 ? 1 : 0);
        return 1;
    }

    // -------------------------------------------------------------------------
    // smw.level.* — escritura de tiles Map16 y dimensiones
    // -------------------------------------------------------------------------
    int Lua_LevelSetTile(lua_State* L) {
        int32 wx = static_cast<int32>(luaL_checknumber(L, 1));
        int32 wy = static_cast<int32>(luaL_checknumber(L, 2));
        uint16 tile = static_cast<uint16>(luaL_checkinteger(L, 3));
        bool ok = LevelCollision::SetMap16At(wx, wy, tile);
        lua_pushboolean(L, ok ? 1 : 0);
        return 1;
    }

    // -------------------------------------------------------------------------
    // smw.physics.* — extensiones: rutinas originales de SMW (bank 01)
    // -------------------------------------------------------------------------
    int Lua_PhysicsStunSprite(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        EntityManager::StunSprite(slot);
        return 0;
    }

    int Lua_PhysicsKickSprite(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        EntityManager::KickSprite(slot);
        return 0;
    }

    int Lua_PhysicsCarrySprite(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        EntityManager::CarrySprite(slot);
        return 0;
    }

    int Lua_PhysicsGivePlayerStarPower(lua_State* L) {
        EntityManager::GivePlayerStarPower();
        return 0;
    }

    int Lua_PhysicsSpawnPlayerFireball(lua_State* L) {
        EntityManager::SpawnPlayerFireball();
        return 0;
    }

    int Lua_PhysicsSpawnScoreSpriteAtPlayerPosition(lua_State* L) {
        uint8 type = static_cast<uint8>(luaL_checkinteger(L, 1));
        EntityManager::SpawnScoreSpriteAtPlayerPosition(type);
        return 0;
    }

    int Lua_PhysicsSpawnSparkles(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        EntityManager::SpawnSparkles(slot);
        return 0;
    }

    int Lua_PhysicsSpawnNormalSpriteTurnAroundSmoke(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        EntityManager::SpawnNormalSpriteTurnAroundSmoke(slot);
        return 0;
    }

    // -------------------------------------------------------------------------
    // smw.events.* — emitir eventos personalizados a Lua
    // -------------------------------------------------------------------------
    int Lua_EventsEmit(lua_State* L) {
        const char* event_name = luaL_checkstring(L, 1);
        LuaScriptEngine::Instance().EmitEvent(event_name);
        return 0;
    }

    // -------------------------------------------------------------------------
    // smw.misc.* — miscelánea de estado del juego (nivel, capas, modo 7, etc.)
    // -------------------------------------------------------------------------
    int Lua_MiscGet(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        if (std::string(name) == "second_level_layer_xpos") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.second_level_layer_xpos()));
        } else if (std::string(name) == "second_level_layer_ypos") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.second_level_layer_ypos()));
        } else if (std::string(name) == "m7_rotation") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.m7_rotation()));
        } else if (std::string(name) == "m7_angle") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.m7_angle()));
        } else if (std::string(name) == "level_layout_flags") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.level_layout_flags()));
        } else if (std::string(name) == "screens_in_lvl") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.screens_in_lvl()));
        } else if (std::string(name) == "game_mode") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.game_mode()));
        } else if (std::string(name) == "intro_level_flag") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.intro_level_flag()));
        } else if (std::string(name) == "current_save_file") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.current_save_file()));
        } else if (std::string(name) == "nmito_use_flag") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.nmito_use_flag()));
        } else if (std::string(name) == "mosaic_direction") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.mosaic_direction()));
        } else if (std::string(name) == "exit_level_action") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.exit_level_action()));
        } else if (std::string(name) == "music_register_backup") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.music_register_backup()));
        } else if (std::string(name) == "which_file_to_erase") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.which_file_to_erase()));
        } else if (std::string(name) == "item_memory_setting") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.item_memory_setting()));
        } else if (std::string(name) == "currently_active_boss_end_cutscene") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.currently_active_boss_end_cutscene()));
        } else if (std::string(name) == "color_of_palace_switch_pressed1") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.color_of_palace_switch_pressed1()));
        } else if (std::string(name) == "currently_active_boss") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.currently_active_boss()));
        } else if (std::string(name) == "lrscroll_direction") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.lrscroll_direction()));
        } else if (std::string(name) == "color_of_palace_switch_pressed2") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.color_of_palace_switch_pressed2()));
        } else if (std::string(name) == "display_message") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.display_message()));
        } else if (std::string(name) == "death_message_to_display") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.death_message_to_display()));
        } else if (std::string(name) == "layer3_xspeed") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.layer3_xspeed()));
        } else if (std::string(name) == "layer3_yspeed") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.layer3_yspeed()));
        } else if (std::string(name) == "layer3_tide_sub_ypos") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.layer3_tide_sub_ypos()));
        } else if (std::string(name) == "layer3_xdisp") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.layer3_xdisp()));
        } else if (std::string(name) == "layer1_xdisp") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.layer1_xdisp()));
        } else if (std::string(name) == "layer1_ydisp") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.layer1_ydisp()));
        } else if (std::string(name) == "layer2_xdisp") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.layer2_xdisp()));
        } else if (std::string(name) == "layer2_ydisp") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.layer2_ydisp()));
        } else if (std::string(name) == "player_on_solid_sprite") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.player_on_solid_sprite()));
        } else if (std::string(name) == "random_byte1") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.random_byte1()));
        } else if (std::string(name) == "random_byte2") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.random_byte2()));
        } else if (std::string(name) == "level_mode_setting") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.level_mode_setting()));
        } else if (std::string(name) == "level_header_entrance_settings") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.level_header_entrance_settings()));
        } else if (std::string(name) == "fgpalette_setting") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.fgpalette_setting()));
        } else if (std::string(name) == "sprite_palette_setting") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.sprite_palette_setting()));
        } else if (std::string(name) == "background_color_setting") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.background_color_setting()));
        } else if (std::string(name) == "bgpalette_setting") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.bgpalette_setting()));
        } else if (std::string(name) == "level_tileset_setting") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.level_tileset_setting()));
        } else if (std::string(name) == "current_layer_being_processed") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.current_layer_being_processed()));
        } else if (std::string(name) == "mode7_tilemap_index") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.mode7_tilemap_index()));
        } else if (std::string(name) == "level_layer3_settings") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.level_layer3_settings()));
        } else if (std::string(name) == "title_screen_movement_data_index") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.title_screen_movement_data_index()));
        } else {
            lua_pushnil(L);
        }
        return 1;
    }

    int Lua_MiscSet(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        uint8 value = static_cast<uint8>(luaL_checkinteger(L, 2)) & 0xFFu;
        if (std::string(name) == "level_layout_flags") {
            misc.level_layout_flags() = value;
        } else if (std::string(name) == "screens_in_lvl") {
            misc.screens_in_lvl() = value;
        } else if (std::string(name) == "game_mode") {
            misc.game_mode() = value;
        } else if (std::string(name) == "intro_level_flag") {
            misc.intro_level_flag() = value;
        } else if (std::string(name) == "current_save_file") {
            misc.current_save_file() = value;
        } else if (std::string(name) == "nmito_use_flag") {
            misc.nmito_use_flag() = value;
        } else if (std::string(name) == "mosaic_direction") {
            misc.mosaic_direction() = value;
        } else if (std::string(name) == "exit_level_action") {
            misc.exit_level_action() = value;
        } else if (std::string(name) == "music_register_backup") {
            misc.music_register_backup() = value;
        } else if (std::string(name) == "which_file_to_erase") {
            misc.which_file_to_erase() = value;
        } else if (std::string(name) == "item_memory_setting") {
            misc.item_memory_setting() = value;
        } else if (std::string(name) == "currently_active_boss_end_cutscene") {
            misc.currently_active_boss_end_cutscene() = value;
        } else if (std::string(name) == "color_of_palace_switch_pressed1") {
            misc.color_of_palace_switch_pressed1() = value;
        } else if (std::string(name) == "currently_active_boss") {
            misc.currently_active_boss() = value;
        } else if (std::string(name) == "lrscroll_direction") {
            misc.lrscroll_direction() = value;
        } else if (std::string(name) == "color_of_palace_switch_pressed2") {
            misc.color_of_palace_switch_pressed2() = value;
        } else if (std::string(name) == "display_message") {
            misc.display_message() = value;
        } else if (std::string(name) == "death_message_to_display") {
            misc.death_message_to_display() = value;
        } else if (std::string(name) == "layer3_xspeed") {
            misc.layer3_xspeed() = static_cast<uint16>(luaL_checkinteger(L, 2));
        } else if (std::string(name) == "layer3_yspeed") {
            misc.layer3_yspeed() = static_cast<uint16>(luaL_checkinteger(L, 2));
        } else if (std::string(name) == "layer3_tide_sub_ypos") {
            misc.layer3_tide_sub_ypos() = static_cast<uint16>(luaL_checkinteger(L, 2));
        } else if (std::string(name) == "layer3_xdisp") {
            misc.layer3_xdisp() = value;
        } else if (std::string(name) == "layer1_xdisp") {
            misc.layer1_xdisp() = value;
        } else if (std::string(name) == "layer1_ydisp") {
            misc.layer1_ydisp() = value;
        } else if (std::string(name) == "layer2_xdisp") {
            misc.layer2_xdisp() = value;
        } else if (std::string(name) == "layer2_ydisp") {
            misc.layer2_ydisp() = value;
        } else if (std::string(name) == "player_on_solid_sprite") {
            misc.player_on_solid_sprite() = value;
        } else if (std::string(name) == "random_byte1") {
            misc.random_byte1() = value;
        } else if (std::string(name) == "random_byte2") {
            misc.random_byte2() = value;
        } else if (std::string(name) == "level_mode_setting") {
            misc.level_mode_setting() = value;
        } else if (std::string(name) == "level_header_entrance_settings") {
            misc.level_header_entrance_settings() = value;
        } else if (std::string(name) == "fgpalette_setting") {
            misc.fgpalette_setting() = value;
        } else if (std::string(name) == "sprite_palette_setting") {
            misc.sprite_palette_setting() = value;
        } else if (std::string(name) == "background_color_setting") {
            misc.background_color_setting() = value;
        } else if (std::string(name) == "bgpalette_setting") {
            misc.bgpalette_setting() = value;
        } else if (std::string(name) == "level_tileset_setting") {
            misc.level_tileset_setting() = value;
        } else if (std::string(name) == "current_layer_being_processed") {
            misc.current_layer_being_processed() = static_cast<uint16>(luaL_checkinteger(L, 2));
        } else if (std::string(name) == "mode7_tilemap_index") {
            misc.mode7_tilemap_index() = value;
        } else if (std::string(name) == "level_layer3_settings") {
            misc.level_layer3_settings() = value;
        } else if (std::string(name) == "title_screen_movement_data_index") {
            misc.title_screen_movement_data_index() = value;
        } else {
            return luaL_error(L, "unknown misc field: %s", name);
        }
        return 0;
    }

    // -------------------------------------------------------------------------
    // smw.game_flags.* — banderas del juego (pausa, hielo, submarino, etc.)
    // -------------------------------------------------------------------------
    int Lua_GameFlagsGet(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        if (std::string(name) == "irqto_use") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.irqto_use()));
        } else if (std::string(name) == "underwater_level") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.underwater_level()));
        } else if (std::string(name) == "ice_level") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.ice_level()));
        } else if (std::string(name) == "sprites_locked") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.sprites_locked()));
        } else if (std::string(name) == "two_player_game") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.two_player_game()));
        } else if (std::string(name) == "switch_players") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.switch_players()));
        } else if (std::string(name) == "yoshi_saved") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.yoshi_saved()));
        } else if (std::string(name) == "show_continue_and_end") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.show_continue_and_end()));
        } else if (std::string(name) == "show_save_prompt") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.show_save_prompt()));
        } else if (std::string(name) == "got_midpoint") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.got_midpoint()));
        } else if (std::string(name) == "pause") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.pause()));
        } else if (std::string(name) == "disable_layer3_scroll") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.disable_layer3_scroll()));
        } else if (std::string(name) == "cape_to_sprite_interaction") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.cape_to_sprite_interaction()));
        } else if (std::string(name) == "enable_vert_scroll") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.enable_vert_scroll()));
        } else if (std::string(name) == "lrscroll_flag") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.lrscroll_flag()));
        } else if (std::string(name) == "layer3_tide_level") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.layer3_tide_level()));
        } else if (std::string(name) == "scroll_up_to_player") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.scroll_up_to_player()));
        } else if (std::string(name) == "about_to_warp_in_pipe") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.about_to_warp_in_pipe()));
        } else if (std::string(name) == "reznor_room_oamindex_timer") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.reznor_room_oamindex_timer()));
        } else if (std::string(name) == "display_yoshis_wings") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.display_yoshis_wings()));
        } else if (std::string(name) == "layer1_horiz_scroll_level_setting") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.layer1_horiz_scroll_level_setting()));
        } else if (std::string(name) == "layer1_vert_scroll_level_setting") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.layer1_vert_scroll_level_setting()));
        } else if (std::string(name) == "layer2_horiz_scroll_level_setting") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.layer2_horiz_scroll_level_setting()));
        } else if (std::string(name) == "layer2_vert_scroll_level_setting") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.layer2_vert_scroll_level_setting()));
        } else if (std::string(name) == "prevent_coin_bonus_game_replay") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.prevent_coin_bonus_game_replay()));
        } else if (std::string(name) == "secret_goal_sprite") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.secret_goal_sprite()));
        } else if (std::string(name) == "show_player_start") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.show_player_start()));
        } else if (std::string(name) == "disable_no_yoshi_intro") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.disable_no_yoshi_intro()));
        } else if (std::string(name) == "active_bonus_game") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.active_bonus_game()));
        } else if (std::string(name) == "keyhole_anim_phase") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.keyhole_anim_phase()));
        } else if (std::string(name) == "upload_load_screen_letters_tovram") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.upload_load_screen_letters_tovram()));
        } else if (std::string(name) == "layer3_vert_scroll_direction") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.layer3_vert_scroll_direction()));
        } else if (std::string(name) == "skip_spotlight_init") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.skip_spotlight_init()));
        } else if (std::string(name) == "on_off_switch") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.on_off_switch()));
        } else if (std::string(name) == "update_background_sprites_in_koopa_kid_rooms") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.update_background_sprites_in_koopa_kid_rooms()));
        } else if (std::string(name) == "standing_on_beta_cage") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.standing_on_beta_cage()));
        } else if (std::string(name) == "run_cluster_sprites") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.run_cluster_sprites()));
        } else if (std::string(name) == "player_climb_on_air") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.player_climb_on_air()));
        } else if (std::string(name) == "player_in_lakitus_cloud") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.player_in_lakitus_cloud()));
        } else if (std::string(name) == "wake_up_rip_van_fish") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.wake_up_rip_van_fish()));
        } else if (std::string(name) == "active_create_eat_block") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.active_create_eat_block()));
        } else if (std::string(name) == "restoresp1_tiles_after_mario_start") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.restoresp1_tiles_after_mario_start()));
        } else if (std::string(name) == "message_window_size_change_direction") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.message_window_size_change_direction()));
        } else if (std::string(name) == "who_gets_lives_in_exchange_menu") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.who_gets_lives_in_exchange_menu()));
        } else if (std::string(name) == "use_secondary_entrance") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.use_secondary_entrance()));
        } else if (std::string(name) == "disable_bonus_game_sprite") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.disable_bonus_game_sprite()));
        } else if (std::string(name) == "side_exits") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.side_exits()));
        } else if (std::string(name) == "show_victory_pose_during_level_end") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.show_victory_pose_during_level_end()));
        } else if (std::string(name) == "active_fast_background_scroll_generator") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.active_fast_background_scroll_generator()));
        } else if (std::string(name) == "prevent_yoshi_carry_over") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.prevent_yoshi_carry_over()));
        } else if (std::string(name) == "change_submap_music_on_player_switch") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.change_submap_music_on_player_switch()));
        } else if (std::string(name) == "update_credits_background") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.update_credits_background()));
        } else {
            lua_pushnil(L);
        }
        return 1;
    }

    int Lua_GameFlagsSet(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        uint8 value = static_cast<uint8>(luaL_checkinteger(L, 2)) & 0xFFu;
        if (std::string(name) == "irqto_use") {
            game_flags.irqto_use() = value;
        } else if (std::string(name) == "underwater_level") {
            game_flags.underwater_level() = value;
        } else if (std::string(name) == "ice_level") {
            game_flags.ice_level() = value;
        } else if (std::string(name) == "sprites_locked") {
            game_flags.sprites_locked() = value;
        } else if (std::string(name) == "two_player_game") {
            game_flags.two_player_game() = value;
        } else if (std::string(name) == "switch_players") {
            game_flags.switch_players() = value;
        } else if (std::string(name) == "yoshi_saved") {
            game_flags.yoshi_saved() = value;
        } else if (std::string(name) == "show_continue_and_end") {
            game_flags.show_continue_and_end() = value;
        } else if (std::string(name) == "show_save_prompt") {
            game_flags.show_save_prompt() = value;
        } else if (std::string(name) == "got_midpoint") {
            game_flags.got_midpoint() = value;
        } else if (std::string(name) == "pause") {
            game_flags.pause() = value;
        } else if (std::string(name) == "disable_layer3_scroll") {
            game_flags.disable_layer3_scroll() = value;
        } else if (std::string(name) == "cape_to_sprite_interaction") {
            game_flags.cape_to_sprite_interaction() = value;
        } else if (std::string(name) == "enable_vert_scroll") {
            game_flags.enable_vert_scroll() = value;
        } else if (std::string(name) == "lrscroll_flag") {
            game_flags.lrscroll_flag() = value;
        } else if (std::string(name) == "layer3_tide_level") {
            game_flags.layer3_tide_level() = value;
        } else if (std::string(name) == "scroll_up_to_player") {
            game_flags.scroll_up_to_player() = value;
        } else if (std::string(name) == "about_to_warp_in_pipe") {
            game_flags.about_to_warp_in_pipe() = value;
        } else if (std::string(name) == "reznor_room_oamindex_timer") {
            game_flags.reznor_room_oamindex_timer() = value;
        } else if (std::string(name) == "display_yoshis_wings") {
            game_flags.display_yoshis_wings() = value;
        } else if (std::string(name) == "layer1_horiz_scroll_level_setting") {
            game_flags.layer1_horiz_scroll_level_setting() = value;
        } else if (std::string(name) == "layer1_vert_scroll_level_setting") {
            game_flags.layer1_vert_scroll_level_setting() = value;
        } else if (std::string(name) == "layer2_horiz_scroll_level_setting") {
            game_flags.layer2_horiz_scroll_level_setting() = value;
        } else if (std::string(name) == "layer2_vert_scroll_level_setting") {
            game_flags.layer2_vert_scroll_level_setting() = value;
        } else if (std::string(name) == "prevent_coin_bonus_game_replay") {
            game_flags.prevent_coin_bonus_game_replay() = value;
        } else if (std::string(name) == "secret_goal_sprite") {
            game_flags.secret_goal_sprite() = value;
        } else if (std::string(name) == "show_player_start") {
            game_flags.show_player_start() = value;
        } else if (std::string(name) == "disable_no_yoshi_intro") {
            game_flags.disable_no_yoshi_intro() = value;
        } else if (std::string(name) == "active_bonus_game") {
            game_flags.active_bonus_game() = value;
        } else if (std::string(name) == "keyhole_anim_phase") {
            game_flags.keyhole_anim_phase() = value;
        } else if (std::string(name) == "upload_load_screen_letters_tovram") {
            game_flags.upload_load_screen_letters_tovram() = value;
        } else if (std::string(name) == "layer3_vert_scroll_direction") {
            game_flags.layer3_vert_scroll_direction() = value;
        } else if (std::string(name) == "skip_spotlight_init") {
            game_flags.skip_spotlight_init() = value;
        } else if (std::string(name) == "on_off_switch") {
            game_flags.on_off_switch() = value;
        } else if (std::string(name) == "update_background_sprites_in_koopa_kid_rooms") {
            game_flags.update_background_sprites_in_koopa_kid_rooms() = value;
        } else if (std::string(name) == "standing_on_beta_cage") {
            game_flags.standing_on_beta_cage() = value;
        } else if (std::string(name) == "run_cluster_sprites") {
            game_flags.run_cluster_sprites() = value;
        } else if (std::string(name) == "player_climb_on_air") {
            game_flags.player_climb_on_air() = value;
        } else if (std::string(name) == "player_in_lakitus_cloud") {
            game_flags.player_in_lakitus_cloud() = value;
        } else if (std::string(name) == "wake_up_rip_van_fish") {
            game_flags.wake_up_rip_van_fish() = value;
        } else if (std::string(name) == "active_create_eat_block") {
            game_flags.active_create_eat_block() = value;
        } else if (std::string(name) == "restoresp1_tiles_after_mario_start") {
            game_flags.restoresp1_tiles_after_mario_start() = value;
        } else if (std::string(name) == "message_window_size_change_direction") {
            game_flags.message_window_size_change_direction() = value;
        } else if (std::string(name) == "who_gets_lives_in_exchange_menu") {
            game_flags.who_gets_lives_in_exchange_menu() = value;
        } else if (std::string(name) == "use_secondary_entrance") {
            game_flags.use_secondary_entrance() = value;
        } else if (std::string(name) == "disable_bonus_game_sprite") {
            game_flags.disable_bonus_game_sprite() = value;
        } else if (std::string(name) == "side_exits") {
            game_flags.side_exits() = value;
        } else if (std::string(name) == "show_victory_pose_during_level_end") {
            game_flags.show_victory_pose_during_level_end() = value;
        } else if (std::string(name) == "active_fast_background_scroll_generator") {
            game_flags.active_fast_background_scroll_generator() = value;
        } else if (std::string(name) == "prevent_yoshi_carry_over") {
            game_flags.prevent_yoshi_carry_over() = value;
        } else if (std::string(name) == "change_submap_music_on_player_switch") {
            game_flags.change_submap_music_on_player_switch() = value;
        } else if (std::string(name) == "update_credits_background") {
            game_flags.update_credits_background() = value;
        } else {
            return luaL_error(L, "unknown game flag: %s", name);
        }
        return 0;
    }

    // -------------------------------------------------------------------------
    // smw.mirror.* — espejos de registros PPU (cámara, capas, modo 7, etc.)
    // -------------------------------------------------------------------------
    int Lua_MirrorGet(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        if (std::string(name) == "current_layer1_xpos") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.current_layer1_xpos()));
        } else if (std::string(name) == "current_layer1_ypos") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.current_layer1_ypos()));
        } else if (std::string(name) == "current_layer2_xpos") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.current_layer2_xpos()));
        } else if (std::string(name) == "current_layer2_ypos") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.current_layer2_ypos()));
        } else if (std::string(name) == "layer3_xpos") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.layer3_xpos()));
        } else if (std::string(name) == "layer3_ypos") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.layer3_ypos()));
        } else if (std::string(name) == "m7_center_xpos") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.m7_center_xpos()));
        } else if (std::string(name) == "m7_center_ypos") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.m7_center_ypos()));
        } else if (std::string(name) == "m7_xpos") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.m7_xpos()));
        } else if (std::string(name) == "m7_ypos") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.m7_ypos()));
        } else if (std::string(name) == "m7_matrix_alo") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.m7_matrix_alo()));
        } else if (std::string(name) == "m7_matrix_ahi") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.m7_matrix_ahi()));
        } else if (std::string(name) == "m7_matrix_blo") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.m7_matrix_blo()));
        } else if (std::string(name) == "m7_matrix_bhi") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.m7_matrix_bhi()));
        } else if (std::string(name) == "m7_matrix_clo") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.m7_matrix_clo()));
        } else if (std::string(name) == "m7_matrix_chi") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.m7_matrix_chi()));
        } else if (std::string(name) == "m7_matrix_dlo") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.m7_matrix_dlo()));
        } else if (std::string(name) == "m7_matrix_dhi") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.m7_matrix_dhi()));
        } else if (std::string(name) == "bgmode_and_tile_size_setting") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.bgmode_and_tile_size_setting()));
        } else if (std::string(name) == "oamaddress_lo") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.oamaddress_lo()));
        } else if (std::string(name) == "color_math_select_and_enable") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.color_math_select_and_enable()));
        } else if (std::string(name) == "bg1_and2_window_mask_settings") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.bg1_and2_window_mask_settings()));
        } else if (std::string(name) == "bg3_and4_window_mask_settings") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.bg3_and4_window_mask_settings()));
        } else if (std::string(name) == "object_and_color_window_settings") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.object_and_color_window_settings()));
        } else if (std::string(name) == "color_math_initial_settings") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.color_math_initial_settings()));
        } else if (std::string(name) == "main_screen_layers") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.main_screen_layers()));
        } else if (std::string(name) == "sub_screen_layers") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.sub_screen_layers()));
        } else if (std::string(name) == "hdmaenable") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.hdmaenable()));
        } else if (std::string(name) == "screen_display_register") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.screen_display_register()));
        } else if (std::string(name) == "mosaic_size_and_bgenable") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.mosaic_size_and_bgenable()));
        } else {
            lua_pushnil(L);
        }
        return 1;
    }

    int Lua_MirrorSet(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        uint8 value = static_cast<uint8>(luaL_checkinteger(L, 2)) & 0xFFu;
        if (std::string(name) == "current_layer1_xpos") {
            mirror.current_layer1_xpos() = static_cast<uint16>(luaL_checkinteger(L, 2));
        } else if (std::string(name) == "current_layer1_ypos") {
            mirror.current_layer1_ypos() = static_cast<uint16>(luaL_checkinteger(L, 2));
        } else if (std::string(name) == "current_layer2_xpos") {
            mirror.current_layer2_xpos() = static_cast<uint16>(luaL_checkinteger(L, 2));
        } else if (std::string(name) == "current_layer2_ypos") {
            mirror.current_layer2_ypos() = static_cast<uint16>(luaL_checkinteger(L, 2));
        } else if (std::string(name) == "layer3_xpos") {
            mirror.layer3_xpos() = static_cast<uint16>(luaL_checkinteger(L, 2));
        } else if (std::string(name) == "layer3_ypos") {
            mirror.layer3_ypos() = static_cast<uint16>(luaL_checkinteger(L, 2));
        } else if (std::string(name) == "m7_center_xpos") {
            mirror.m7_center_xpos() = static_cast<uint16>(luaL_checkinteger(L, 2));
        } else if (std::string(name) == "m7_center_ypos") {
            mirror.m7_center_ypos() = static_cast<uint16>(luaL_checkinteger(L, 2));
        } else if (std::string(name) == "m7_xpos") {
            mirror.m7_xpos() = static_cast<uint16>(luaL_checkinteger(L, 2));
        } else if (std::string(name) == "m7_ypos") {
            mirror.m7_ypos() = static_cast<uint16>(luaL_checkinteger(L, 2));
        } else if (std::string(name) == "m7_matrix_alo") {
            mirror.m7_matrix_alo() = value;
        } else if (std::string(name) == "m7_matrix_ahi") {
            mirror.m7_matrix_ahi() = value;
        } else if (std::string(name) == "m7_matrix_blo") {
            mirror.m7_matrix_blo() = value;
        } else if (std::string(name) == "m7_matrix_bhi") {
            mirror.m7_matrix_bhi() = value;
        } else if (std::string(name) == "m7_matrix_clo") {
            mirror.m7_matrix_clo() = value;
        } else if (std::string(name) == "m7_matrix_chi") {
            mirror.m7_matrix_chi() = value;
        } else if (std::string(name) == "m7_matrix_dlo") {
            mirror.m7_matrix_dlo() = value;
        } else if (std::string(name) == "m7_matrix_dhi") {
            mirror.m7_matrix_dhi() = value;
        } else if (std::string(name) == "bgmode_and_tile_size_setting") {
            mirror.bgmode_and_tile_size_setting() = value;
        } else if (std::string(name) == "oamaddress_lo") {
            mirror.oamaddress_lo() = value;
        } else if (std::string(name) == "color_math_select_and_enable") {
            mirror.color_math_select_and_enable() = value;
        } else if (std::string(name) == "bg1_and2_window_mask_settings") {
            mirror.bg1_and2_window_mask_settings() = value;
        } else if (std::string(name) == "bg3_and4_window_mask_settings") {
            mirror.bg3_and4_window_mask_settings() = value;
        } else if (std::string(name) == "object_and_color_window_settings") {
            mirror.object_and_color_window_settings() = value;
        } else if (std::string(name) == "color_math_initial_settings") {
            mirror.color_math_initial_settings() = value;
        } else if (std::string(name) == "main_screen_layers") {
            mirror.main_screen_layers() = value;
        } else if (std::string(name) == "sub_screen_layers") {
            mirror.sub_screen_layers() = value;
        } else if (std::string(name) == "hdmaenable") {
            mirror.hdmaenable() = value;
        } else if (std::string(name) == "screen_display_register") {
            mirror.screen_display_register() = value;
        } else if (std::string(name) == "mosaic_size_and_bgenable") {
            mirror.mosaic_size_and_bgenable() = value;
        } else {
            return luaL_error(L, "unknown mirror field: %s", name);
        }
        return 0;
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
    MenuEngine::Instance().Reset();
    ClearEventRefs();
    if (L_) {
        for (auto& kv : g_entity_types) {
            ReleaseTypeDefRefs(L_, kv.second);
        }
    }
    g_entity_types.clear();
    g_animation_clips.clear();
    g_entity_animators.clear();
    // Liberar referencias Lua de componentes y limpiar mapas.
    EntityManager::ClearAllComponents(L_);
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
        { "get_name",   Lua_SceneGetName },
        { "clear",      Lua_SceneClear },
        { "clear_bg",   Lua_SceneClearBg },
        { "gradient",   Lua_SceneGradient },
        { "draw_image", Lua_SceneDrawImage },
        { "rect",       Lua_SceneRect },
        { "text",       Lua_SceneText },
        { "smw_text",   Lua_SceneSmwText },
        { "smw_tile",   Lua_SceneSmwTile },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kSceneFuncs, 0);
    lua_setfield(L_, -2, "scene");

    static const luaL_Reg kModFuncs[] = {
        { "list",         Lua_ModsList },
        { "is_enabled",   Lua_ModsIsEnabled },
        { "set_enabled",  Lua_ModsSetEnabled },
        { "reload",       Lua_ModsReload },
        { "is_reloading", Lua_ModsIsReloading },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kModFuncs, 0);
    lua_setfield(L_, -2, "mods");

    static const luaL_Reg kMenuFuncs[] = {
        { "get_cursor",         Lua_MenuGetCursor },
        { "get_cursor_frame",   Lua_MenuGetCursorFrame },
        { "set_submenu_active", Lua_MenuSetSubmenuActive },
        { "is_submenu_active",  Lua_MenuIsSubmenuActive },
        { "register_option",    Lua_MenuRegisterOption },
        { "open_submenu",       Lua_MenuOpenSubmenu },
        { "close_submenu",      Lua_MenuCloseSubmenu },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kMenuFuncs, 0);
    lua_setfield(L_, -2, "menu");

    static const luaL_Reg kAudioFuncs[] = {
        { "load_sfx",      Lua_AudioLoadSfx },
        { "load_music",    Lua_AudioLoadMusic },
        { "play_sfx",      Lua_AudioPlaySfx },
        { "play_music",    Lua_AudioPlayMusic },
        { "stop_music",    Lua_AudioStopMusic },
        { "set_sfx_volume", Lua_AudioSetSfxVolume },
        { "set_music_volume", Lua_AudioSetMusicVolume },
        { "pause_music",   Lua_AudioPauseMusic },
        { "resume_music",  Lua_AudioResumeMusic },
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
        { "get",          Lua_PlayerGet },
        { "set",          Lua_PlayerSet },
        { "hurt",         Lua_PlayerHurt },
        { "kill",         Lua_PlayerKill },
        { "get_power_up", Lua_PlayerGetPowerUp },
        { "set_power_up", Lua_PlayerSetPowerUp },
        { "get_state",    Lua_PlayerGetState },
        { "set_state",    Lua_PlayerSetState },
        { "get_x",        Lua_PlayerGetX },
        { "set_x",        Lua_PlayerSetX },
        { "get_y",        Lua_PlayerGetY },
        { "set_y",        Lua_PlayerSetY },
        { "get_xspeed",   Lua_PlayerGetXSpeed },
        { "set_xspeed",   Lua_PlayerSetXSpeed },
        { "get_yspeed",   Lua_PlayerGetYSpeed },
        { "set_yspeed",   Lua_PlayerSetYSpeed },
        { "get_facing",   Lua_PlayerGetFacing },
        { "set_facing",   Lua_PlayerSetFacing },
        { "get_lives",    Lua_PlayerGetLives },
        { "set_lives",    Lua_PlayerSetLives },
        { "get_coins",    Lua_PlayerGetCoins },
        { "set_coins",    Lua_PlayerSetCoins },
        { "is_on_yoshi",  Lua_PlayerIsOnYoshi },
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
        { "register",                Lua_EntitiesRegister },
        { "spawn",                   Lua_EntitiesSpawn },
        { "spawn_vanilla",           Lua_EntitiesSpawnVanilla },
        { "destroy",                 Lua_EntitiesDestroy },
        { "clear_dynamic",           Lua_EntitiesClearDynamic },
        { "get",                     Lua_EntitiesGet },
        { "get_field",               Lua_EntitiesGetField },
        { "set",                     Lua_EntitiesSet },
        { "get_prop",                Lua_EntitiesGetProp },
        { "set_prop",                Lua_EntitiesSetProp },
        { "set_hooks",               Lua_EntitiesSetHooks },
        { "clear_hooks",             Lua_EntitiesClearHooks },
        { "set_type_hooks",          Lua_EntitiesSetTypeHooks },
        { "clear_type_hooks",        Lua_EntitiesClearTypeHooks },
        { "set_global_hooks",        Lua_EntitiesSetGlobalHooks },
        { "clear_global_hooks",      Lua_EntitiesClearGlobalHooks },
        { "add_behavior",            Lua_EntitiesAddBehavior },
        { "remove_behavior",         Lua_EntitiesRemoveBehavior },
        { "set_behaviors",           Lua_EntitiesSetBehaviors },
        { "get_behaviors",           Lua_EntitiesGetBehaviors },
        { "get_effective_behaviors", Lua_EntitiesGetEffectiveBehaviors },
        { "has_behavior",            Lua_EntitiesHasBehavior },
        { "set_type_behavior",       Lua_EntitiesSetTypeBehaviorOverride },
        { "clear_type_behavior",     Lua_EntitiesClearTypeBehaviorOverride },
        { "set_global_behavior",     Lua_EntitiesSetGlobalBehaviorOverride },
        { "clear_global_behavior",   Lua_EntitiesClearGlobalBehaviorOverride },
        { "add_component",           Lua_EntitiesAddComponent },
        { "remove_component",        Lua_EntitiesRemoveComponent },
        { "has_component",           Lua_EntitiesHasComponent },
        { "get_components",          Lua_EntitiesGetComponents },
        { "list",                    Lua_EntitiesList },
        { "dynamic_count",           Lua_EntitiesDynamicCount },
        { "legacy_count",            Lua_EntitiesLegacyCount },
        { "total_count",             Lua_EntitiesTotalCount },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kEntityFuncs, 0);
    lua_setfield(L_, -2, "entities");

    // smw.component.* tabla
    static const luaL_Reg kComponentFuncs[] = {
        { "register", Lua_ComponentRegister },
        { "list",     Lua_ComponentList },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kComponentFuncs, 0);
    lua_setfield(L_, -2, "component");

    static const luaL_Reg kAnimationFuncs[] = {
        { "create_clip", Lua_AnimationsCreateClip },
        { "play",        Lua_AnimationsPlay },
        { "pause",       Lua_AnimationsPause },
        { "resume",      Lua_AnimationsResume },
        { "stop",        Lua_AnimationsStop },
        { "set_speed",   Lua_AnimationsSetSpeed },
        { "get_state",   Lua_AnimationsGetState },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kAnimationFuncs, 0);
    lua_setfield(L_, -2, "animations");

    static const luaL_Reg kCameraFuncs[] = {
        { "get",   Lua_CameraGet },
        { "shake", Lua_CameraShake },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kCameraFuncs, 0);
    lua_setfield(L_, -2, "camera");

    static const luaL_Reg kLevelFuncs[] = {
        { "get_info", Lua_LevelGetInfo },
        { "complete", Lua_LevelComplete },
        { "get_tile", Lua_LevelGetTile },
        { "is_solid", Lua_LevelIsSolid },
        { "set_tile", Lua_LevelSetTile },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kLevelFuncs, 0);
    lua_setfield(L_, -2, "level");

    static const luaL_Reg kInputFuncs[] = {
        { "get",        Lua_InputGet },
        { "is_down",    Lua_InputIsDown },
        { "is_pressed", Lua_InputIsPressed },
        { "mouse",      Lua_InputMouse },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kInputFuncs, 0);
    lua_setfield(L_, -2, "input");

    static const luaL_Reg kRamFuncs[] = {
        { "read_u8",   Lua_RamReadU8 },
        { "write_u8",  Lua_RamWriteU8 },
        { "read_u16",  Lua_RamReadU16 },
        { "write_u16", Lua_RamWriteU16 },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kRamFuncs, 0);
    lua_setfield(L_, -2, "ram");

    static const luaL_Reg kGameFuncs[] = {
        { "get_mode",      Lua_GameGetMode },
        { "set_mode",      Lua_GameSetMode },
        { "process_mode",  Lua_GameProcessMode },
        { "run_one_frame", Lua_GameRunOneFrame },
        { "poll_inputs",   Lua_GamePollInputs },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kGameFuncs, 0);
    lua_setfield(L_, -2, "game");

    static const luaL_Reg kTimersFuncs[] = {
        { "get_all", Lua_TimersGetAll },
        { "get",     Lua_TimerGet },
        { "set",     Lua_TimerSet },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kTimersFuncs, 0);
    lua_setfield(L_, -2, "timers");

    static const luaL_Reg kMiscFuncs[] = {
        { "get", Lua_MiscGet },
        { "set", Lua_MiscSet },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kMiscFuncs, 0);
    lua_setfield(L_, -2, "misc");

    static const luaL_Reg kGameFlagsFuncs[] = {
        { "get", Lua_GameFlagsGet },
        { "set", Lua_GameFlagsSet },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kGameFlagsFuncs, 0);
    lua_setfield(L_, -2, "game_flags");

    static const luaL_Reg kMirrorFuncs[] = {
        { "get", Lua_MirrorGet },
        { "set", Lua_MirrorSet },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kMirrorFuncs, 0);
    lua_setfield(L_, -2, "mirror");

    static const luaL_Reg kEventsFuncs[] = {
        { "emit", Lua_EventsEmit },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kEventsFuncs, 0);
    lua_setfield(L_, -2, "events");

    // Readable constant tables (avoid magic numbers like 0x05 in Lua scripts)
    lua_newtable(L_);
    for (const auto& s : LuaConstants::kSfxList) {
        lua_newtable(L_);
        lua_pushinteger(L_, s.ch); lua_setfield(L_, -2, "ch");
        lua_pushinteger(L_, s.id); lua_setfield(L_, -2, "id");
        lua_setfield(L_, -2, s.name);
    }
    lua_setfield(L_, -2, "sfx");

    lua_newtable(L_);
    for (const auto& m : LuaConstants::kMusicList) {
        lua_pushinteger(L_, m.id);
        lua_setfield(L_, -2, m.name);
    }
    lua_setfield(L_, -2, "music");

    lua_newtable(L_);
    for (const auto& sp : LuaConstants::kSpriteList) {
        lua_pushinteger(L_, sp.id);
        lua_setfield(L_, -2, sp.name);
    }
    lua_setfield(L_, -2, "sprites");

    lua_newtable(L_);
    for (const auto& b : LuaConstants::kBehaviorList) {
        lua_pushinteger(L_, static_cast<lua_Integer>(b.mask));
        lua_setfield(L_, -2, b.name);
    }
    lua_setfield(L_, -2, "behaviors");

    lua_newtable(L_);
    for (const auto& p : LuaConstants::kPowerupList) {
        lua_pushinteger(L_, p.id);
        lua_setfield(L_, -2, p.name);
    }
    lua_setfield(L_, -2, "powerups");

    lua_newtable(L_);
    for (const auto& gm : LuaConstants::kGameModeList) {
        lua_pushinteger(L_, gm.id);
        lua_setfield(L_, -2, gm.name);
    }
    lua_setfield(L_, -2, "game_mode");

    lua_newtable(L_);
    for (const auto& btn : LuaConstants::kButtonList) {
        lua_pushinteger(L_, btn.id);
        lua_setfield(L_, -2, btn.name);
    }
    lua_setfield(L_, -2, "buttons");

    // smw.physics.* — módulos vanilla de SMW expuestos a Lua para que
    // los mods puedan orquestar comportamiento exacto (shell, koopa, etc.)
    // sin reimplementar lógica en C++.
    static const luaL_Reg kPhysicsFuncs[] = {
        { "sync_to_slot",         Lua_PhysicsSyncToSlot },
        { "sync_from_slot",       Lua_PhysicsSyncFromSlot },
        { "apply_gravity",        Lua_PhysicsApplyGravity },
        { "apply_level_collision",Lua_PhysicsApplyLevelCollision },
        { "apply_position_x",     Lua_PhysicsApplyPositionX },
        { "apply_position_y",     Lua_PhysicsApplyPositionY },
        { "check_floor",          Lua_PhysicsCheckFloor },
        { "check_wall",           Lua_PhysicsCheckWall },
        { "check_ceiling",        Lua_PhysicsCheckCeiling },
        { "set_y_speed_slope",    Lua_PhysicsSetYSpeedSlope },
        { "change_direction",     Lua_PhysicsChangeDirection },
        { "position_next_to_player", Lua_PhysicsPositionNextToPlayer },
        { "get_kick_speed",       Lua_PhysicsGetKickSpeed },
        { "throw_shell",          Lua_PhysicsThrowShell },
        { "is_player_carrying",   Lua_PhysicsIsPlayerCarrying },
        { "get_carry_flag1",      Lua_PhysicsGetCarryFlag1 },
        { "get_carry_flag2",      Lua_PhysicsGetCarryFlag2 },
        { "set_carry_flags",      Lua_PhysicsSetCarryFlags },
        { "is_holding_run",       Lua_PhysicsIsHoldingRun },
        { "is_holding_down",      Lua_PhysicsIsHoldingDown },
        { "get_player_facing",    Lua_PhysicsGetPlayerFacing },
        { "get_player_xspeed",    Lua_PhysicsGetPlayerXSpeed },
        { "get_player_yspeed",    Lua_PhysicsGetPlayerYSpeed },
        { "is_player_on_yoshi",   Lua_PhysicsIsPlayerOnYoshi },
        { "player_hurt",          Lua_PhysicsPlayerHurt },
        { "player_stomp_bounce",  Lua_PhysicsPlayerStompBounce },
        { "stun_sprite",          Lua_PhysicsStunSprite },
        { "kick_sprite",          Lua_PhysicsKickSprite },
        { "carry_sprite",         Lua_PhysicsCarrySprite },
        { "give_player_star_power", Lua_PhysicsGivePlayerStarPower },
        { "spawn_player_fireball", Lua_PhysicsSpawnPlayerFireball },
        { "spawn_score_sprite_at_player_position", Lua_PhysicsSpawnScoreSpriteAtPlayerPosition },
        { "spawn_sparkles",       Lua_PhysicsSpawnSparkles },
        { "spawn_normal_sprite_turn_around_smoke", Lua_PhysicsSpawnNormalSpriteTurnAroundSmoke },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kPhysicsFuncs, 0);
    lua_setfield(L_, -2, "physics");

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
    EventSystem::SubscribeSpriteInit([this](int32 slot, uint8 sprite_id) {
        EmitLuaTwoInts("sprite_init", slot, sprite_id);
    });
    EventSystem::SubscribeSpriteClear([this](int32 slot, uint8 sprite_id) {
        EmitLuaTwoInts("sprite_clear", slot, sprite_id);
    });
    EventSystem::SubscribeEnemyStomp([this](int32 slot, uint8 sprite_id) {
        EmitLuaTwoInts("enemy_stomp", slot, sprite_id);
    });
    EventSystem::SubscribeItemCollected([this](int32 slot, uint8 sprite_id) {
        EmitLuaTwoInts("item_collected", slot, sprite_id);
    });
    EventSystem::SubscribeSpriteSpawned([this](int32 slot, uint8 sprite_id) {
        EmitLuaTwoInts("sprite_spawned", slot, sprite_id);
    });
    EventSystem::SubscribeSpriteDestroyed([this](int32 slot, uint8 sprite_id) {
        EmitLuaTwoInts("sprite_destroyed", slot, sprite_id);
    });
    EventSystem::SubscribePlayerPowerupChanged([this]() {
        EmitLuaVoid("player_powerup_changed");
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

void LuaScriptEngine::ProcessPendingReload() {
    if (!reload_pending_)
        return;
    reload_pending_ = false;
    ModLoader::ReloadAll(ModLoader::GetModsRoot());
}

bool LuaScriptEngine::HasEvent(const char* event_name) const {
    if (!L_ || !event_name)
        return false;
    auto it = event_refs_.find(event_name);
    return it != event_refs_.end() && !it->second.empty();
}

void LuaScriptEngine::EmitEvent(const char* event_name) {
    EmitLuaVoid(event_name);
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

void LuaScriptEngine::SetMouseState(int x, int y, uint32 buttons_mask) {
    mouse_x_ = x;
    mouse_y_ = y;
    mouse_buttons_ = buttons_mask;
}

void LuaScriptEngine::EmitMouseDown(int x, int y, int button) {
    mouse_x_ = x;
    mouse_y_ = y;
    if (!L_) return;
    auto it = event_refs_.find("mouse_down");
    if (it == event_refs_.end()) return;
    for (int ref : it->second) {
        lua_rawgeti(L_, LUA_REGISTRYINDEX, ref);
        lua_pushinteger(L_, x);
        lua_pushinteger(L_, y);
        lua_pushinteger(L_, button);
        HandleCallError(lua_pcall(L_, 3, 0, 0), "mouse_down");
    }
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

void LuaScriptEngine::RenderOverlay(uint8* dst_pixels, int dst_pitch,
                                    int dst_w, int dst_h, int render_scale) {
    if (!L_ || !dst_pixels)
        return;
    auto it = event_refs_.find("overlay_render");
    if (it == event_refs_.end() || it->second.empty())
        return;
    scene_pixels_ = dst_pixels;
    scene_pitch_ = dst_pitch;
    scene_w_ = dst_w;
    scene_h_ = dst_h;
    scene_scale_ = std::max(1, render_scale);

    int logical_w = std::max(1, dst_w / scene_scale_);
    int logical_h = std::max(1, dst_h / scene_scale_);
    EmitLuaTwoInts("overlay_render", logical_w, logical_h);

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

void LuaScriptEngine::EmitLuaIntStringInt(const char* event_name, int a, const char* str, int b) {
    auto& eng = LuaScriptEngine::Instance();
    if (!eng.L_) return;
    auto it = eng.event_refs_.find(event_name);
    if (it == eng.event_refs_.end()) return;
    for (int ref : it->second) {
        lua_rawgeti(eng.L_, LUA_REGISTRYINDEX, ref);
        lua_pushinteger(eng.L_, a);
        lua_pushstring(eng.L_, str);
        lua_pushinteger(eng.L_, b);
        eng.HandleCallError(lua_pcall(eng.L_, 3, 0, 0), event_name);
    }
}
