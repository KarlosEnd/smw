#include "lua_script_engine.h"
#include "lua_constants.h"
#include "menu_engine.h"
#include "audio_manager.h"
#include "counters.h"
#include "entity.h"
#include "entity_manager.h"
#include "event_system.h"
#include "game.h"
#include "game_flags.h"
#include "hybrid_render_backend.h"
#include "io.h"
#include "level_collision.h"
#include "mirror.h"
#include "misc_state.h"
#include "overworld.h"
#include "player.h"
#include "render_manager.h"
#include "save_manager.h"
#include "sdl_audio_backend.h"
#include "sprite.h"
#include "timers.h"
#include "variables.h"
#include "yoshi.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <set>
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
    // smw.sprite.* bindings (acceso total a SpriteSlot desde Lua)
    // -------------------------------------------------------------------------

    // Devuelve false (y empuja nil) cuando el slot no existe.
    static bool SpriteSlotExists(lua_State* L, int32 slot) {
        if (slot < 0 || slot >= static_cast<int32>(SpritePool::Count())) {
            lua_pushnil(L);
            return false;
        }
        return true;
    }

    // Escribe un valor entero en un campo de SpriteSlot por nombre.
    // Soporta todos los campos uint8, "x"/"y" (uint16 combinados) y
    // "bits1656|bits1662|bits166e|bits167a|bits1686|bits190f" (property bits).
    static bool SpriteSlotSetField(SpriteSlot& s, const char* key, double v) {
        auto u8 = [&](uint8 SpriteSlot::* ptr) {
            s.*ptr = static_cast<uint8>(v);
        };
        if (std::strcmp(key, "spriteid") == 0)          { u8(&SpriteSlot::spriteid); return true; }
        if (std::strcmp(key, "yspeed") == 0)           { u8(&SpriteSlot::yspeed); return true; }
        if (std::strcmp(key, "xspeed") == 0)           { u8(&SpriteSlot::xspeed); return true; }
        if (std::strcmp(key, "table00c2") == 0)        { u8(&SpriteSlot::table00c2); return true; }
        if (std::strcmp(key, "ypos_lo") == 0)          { u8(&SpriteSlot::ypos_lo); return true; }
        if (std::strcmp(key, "xpos_lo") == 0)          { u8(&SpriteSlot::xpos_lo); return true; }
        if (std::strcmp(key, "ypos_hi") == 0)          { u8(&SpriteSlot::ypos_hi); return true; }
        if (std::strcmp(key, "xpos_hi") == 0)          { u8(&SpriteSlot::xpos_hi); return true; }
        if (std::strcmp(key, "sub_ypos") == 0)         { u8(&SpriteSlot::sub_ypos); return true; }
        if (std::strcmp(key, "sub_xpos") == 0)         { u8(&SpriteSlot::sub_xpos); return true; }
        if (std::strcmp(key, "current_status") == 0 ||
            std::strcmp(key, "status") == 0)           { u8(&SpriteSlot::current_status); return true; }
        if (std::strcmp(key, "table1504") == 0)        { u8(&SpriteSlot::table1504); return true; }
        if (std::strcmp(key, "table1510") == 0)        { u8(&SpriteSlot::table1510); return true; }
        if (std::strcmp(key, "table151c") == 0)        { u8(&SpriteSlot::table151c); return true; }
        if (std::strcmp(key, "table1528") == 0)        { u8(&SpriteSlot::table1528); return true; }
        if (std::strcmp(key, "table1534") == 0)        { u8(&SpriteSlot::table1534); return true; }
        if (std::strcmp(key, "decrementing_table1540") == 0) { u8(&SpriteSlot::decrementing_table1540); return true; }
        if (std::strcmp(key, "decrementing_table154c") == 0) { u8(&SpriteSlot::decrementing_table154c); return true; }
        if (std::strcmp(key, "decrementing_table1558") == 0) { u8(&SpriteSlot::decrementing_table1558); return true; }
        if (std::strcmp(key, "decrementing_table1564") == 0) { u8(&SpriteSlot::decrementing_table1564); return true; }
        if (std::strcmp(key, "table1570") == 0)        { u8(&SpriteSlot::table1570); return true; }
        if (std::strcmp(key, "table157c") == 0)        { u8(&SpriteSlot::table157c); return true; }
        if (std::strcmp(key, "table1588") == 0)        { u8(&SpriteSlot::table1588); return true; }
        if (std::strcmp(key, "table1594") == 0)        { u8(&SpriteSlot::table1594); return true; }
        if (std::strcmp(key, "xoffscreen_flag") == 0)  { u8(&SpriteSlot::xoffscreen_flag); return true; }
        if (std::strcmp(key, "decrementing_table15ac") == 0) { u8(&SpriteSlot::decrementing_table15ac); return true; }
        if (std::strcmp(key, "slope_surface_its_on") == 0) { u8(&SpriteSlot::slope_surface_its_on); return true; }
        if (std::strcmp(key, "table15c4") == 0)        { u8(&SpriteSlot::table15c4); return true; }
        if (std::strcmp(key, "table15d0") == 0)        { u8(&SpriteSlot::table15d0); return true; }
        if (std::strcmp(key, "no_level_collision_flag") == 0) { u8(&SpriteSlot::no_level_collision_flag); return true; }
        if (std::strcmp(key, "oamindex") == 0)         { u8(&SpriteSlot::oamindex); return true; }
        if (std::strcmp(key, "table15f6") == 0)        { u8(&SpriteSlot::table15f6); return true; }
        if (std::strcmp(key, "table1602") == 0)        { u8(&SpriteSlot::table1602); return true; }
        if (std::strcmp(key, "table160e") == 0)        { u8(&SpriteSlot::table160e); return true; }
        if (std::strcmp(key, "load_status_table_index") == 0) { u8(&SpriteSlot::load_status_table_index); return true; }
        if (std::strcmp(key, "table1626") == 0)        { u8(&SpriteSlot::table1626); return true; }
        if (std::strcmp(key, "table1632") == 0)        { u8(&SpriteSlot::table1632); return true; }
        if (std::strcmp(key, "decrementing_table163e") == 0) { u8(&SpriteSlot::decrementing_table163e); return true; }
        if (std::strcmp(key, "table164a") == 0)        { u8(&SpriteSlot::table164a); return true; }
        if (std::strcmp(key, "property_bits1656") == 0 || std::strcmp(key, "bits1656") == 0) { u8(&SpriteSlot::property_bits1656); return true; }
        if (std::strcmp(key, "property_bits1662") == 0 || std::strcmp(key, "bits1662") == 0) { u8(&SpriteSlot::property_bits1662); return true; }
        if (std::strcmp(key, "property_bits166e") == 0 || std::strcmp(key, "bits166e") == 0) { u8(&SpriteSlot::property_bits166e); return true; }
        if (std::strcmp(key, "property_bits167a") == 0 || std::strcmp(key, "bits167a") == 0) { u8(&SpriteSlot::property_bits167a); return true; }
        if (std::strcmp(key, "property_bits1686") == 0 || std::strcmp(key, "bits1686") == 0) { u8(&SpriteSlot::property_bits1686); return true; }
        if (std::strcmp(key, "yoffscreen_flag") == 0)  { u8(&SpriteSlot::yoffscreen_flag); return true; }
        if (std::strcmp(key, "table187b") == 0)        { u8(&SpriteSlot::table187b); return true; }
        if (std::strcmp(key, "property_bits190f") == 0 || std::strcmp(key, "bits190f") == 0) { u8(&SpriteSlot::property_bits190f); return true; }
        if (std::strcmp(key, "x") == 0) { int32_t iv = static_cast<int32_t>(v); s.xpos_lo = static_cast<uint8>(iv & 0xFFu); s.xpos_hi = static_cast<uint8>((iv >> 8) & 0xFFu); return true; }
        if (std::strcmp(key, "y") == 0) { int32_t iv = static_cast<int32_t>(v); s.ypos_lo = static_cast<uint8>(iv & 0xFFu); s.ypos_hi = static_cast<uint8>((iv >> 8) & 0xFFu); return true; }
        return false;
    }

    // Lee un campo de SpriteSlot por nombre y lo empuja en la pila de Lua.
    static bool SpriteSlotGetField(lua_State* L, const SpriteSlot& s, const char* key) {
        auto push = [&](uint8 SpriteSlot::* ptr) {
            lua_pushinteger(L, static_cast<lua_Integer>(s.*ptr));
        };
        if (std::strcmp(key, "spriteid") == 0)          { push(&SpriteSlot::spriteid); return true; }
        if (std::strcmp(key, "yspeed") == 0)           { push(&SpriteSlot::yspeed); return true; }
        if (std::strcmp(key, "xspeed") == 0)           { push(&SpriteSlot::xspeed); return true; }
        if (std::strcmp(key, "table00c2") == 0)        { push(&SpriteSlot::table00c2); return true; }
        if (std::strcmp(key, "ypos_lo") == 0)          { push(&SpriteSlot::ypos_lo); return true; }
        if (std::strcmp(key, "xpos_lo") == 0)          { push(&SpriteSlot::xpos_lo); return true; }
        if (std::strcmp(key, "ypos_hi") == 0)          { push(&SpriteSlot::ypos_hi); return true; }
        if (std::strcmp(key, "xpos_hi") == 0)          { push(&SpriteSlot::xpos_hi); return true; }
        if (std::strcmp(key, "sub_ypos") == 0)         { push(&SpriteSlot::sub_ypos); return true; }
        if (std::strcmp(key, "sub_xpos") == 0)         { push(&SpriteSlot::sub_xpos); return true; }
        if (std::strcmp(key, "current_status") == 0 ||
            std::strcmp(key, "status") == 0)           { push(&SpriteSlot::current_status); return true; }
        if (std::strcmp(key, "table1504") == 0)        { push(&SpriteSlot::table1504); return true; }
        if (std::strcmp(key, "table1510") == 0)        { push(&SpriteSlot::table1510); return true; }
        if (std::strcmp(key, "table151c") == 0)        { push(&SpriteSlot::table151c); return true; }
        if (std::strcmp(key, "table1528") == 0)        { push(&SpriteSlot::table1528); return true; }
        if (std::strcmp(key, "table1534") == 0)        { push(&SpriteSlot::table1534); return true; }
        if (std::strcmp(key, "decrementing_table1540") == 0) { push(&SpriteSlot::decrementing_table1540); return true; }
        if (std::strcmp(key, "decrementing_table154c") == 0) { push(&SpriteSlot::decrementing_table154c); return true; }
        if (std::strcmp(key, "decrementing_table1558") == 0) { push(&SpriteSlot::decrementing_table1558); return true; }
        if (std::strcmp(key, "decrementing_table1564") == 0) { push(&SpriteSlot::decrementing_table1564); return true; }
        if (std::strcmp(key, "table1570") == 0)        { push(&SpriteSlot::table1570); return true; }
        if (std::strcmp(key, "table157c") == 0)        { push(&SpriteSlot::table157c); return true; }
        if (std::strcmp(key, "table1588") == 0)        { push(&SpriteSlot::table1588); return true; }
        if (std::strcmp(key, "table1594") == 0)        { push(&SpriteSlot::table1594); return true; }
        if (std::strcmp(key, "xoffscreen_flag") == 0)  { push(&SpriteSlot::xoffscreen_flag); return true; }
        if (std::strcmp(key, "decrementing_table15ac") == 0) { push(&SpriteSlot::decrementing_table15ac); return true; }
        if (std::strcmp(key, "slope_surface_its_on") == 0) { push(&SpriteSlot::slope_surface_its_on); return true; }
        if (std::strcmp(key, "table15c4") == 0)        { push(&SpriteSlot::table15c4); return true; }
        if (std::strcmp(key, "table15d0") == 0)        { push(&SpriteSlot::table15d0); return true; }
        if (std::strcmp(key, "no_level_collision_flag") == 0) { push(&SpriteSlot::no_level_collision_flag); return true; }
        if (std::strcmp(key, "oamindex") == 0)         { push(&SpriteSlot::oamindex); return true; }
        if (std::strcmp(key, "table15f6") == 0)        { push(&SpriteSlot::table15f6); return true; }
        if (std::strcmp(key, "table1602") == 0)        { push(&SpriteSlot::table1602); return true; }
        if (std::strcmp(key, "table160e") == 0)        { push(&SpriteSlot::table160e); return true; }
        if (std::strcmp(key, "load_status_table_index") == 0) { push(&SpriteSlot::load_status_table_index); return true; }
        if (std::strcmp(key, "table1626") == 0)        { push(&SpriteSlot::table1626); return true; }
        if (std::strcmp(key, "table1632") == 0)        { push(&SpriteSlot::table1632); return true; }
        if (std::strcmp(key, "decrementing_table163e") == 0) { push(&SpriteSlot::decrementing_table163e); return true; }
        if (std::strcmp(key, "table164a") == 0)        { push(&SpriteSlot::table164a); return true; }
        if (std::strcmp(key, "property_bits1656") == 0 || std::strcmp(key, "bits1656") == 0) { push(&SpriteSlot::property_bits1656); return true; }
        if (std::strcmp(key, "property_bits1662") == 0 || std::strcmp(key, "bits1662") == 0) { push(&SpriteSlot::property_bits1662); return true; }
        if (std::strcmp(key, "property_bits166e") == 0 || std::strcmp(key, "bits166e") == 0) { push(&SpriteSlot::property_bits166e); return true; }
        if (std::strcmp(key, "property_bits167a") == 0 || std::strcmp(key, "bits167a") == 0) { push(&SpriteSlot::property_bits167a); return true; }
        if (std::strcmp(key, "property_bits1686") == 0 || std::strcmp(key, "bits1686") == 0) { push(&SpriteSlot::property_bits1686); return true; }
        if (std::strcmp(key, "yoffscreen_flag") == 0)  { push(&SpriteSlot::yoffscreen_flag); return true; }
        if (std::strcmp(key, "table187b") == 0)        { push(&SpriteSlot::table187b); return true; }
        if (std::strcmp(key, "property_bits190f") == 0 || std::strcmp(key, "bits190f") == 0) { push(&SpriteSlot::property_bits190f); return true; }
        if (std::strcmp(key, "x") == 0) {
            lua_pushinteger(L, static_cast<lua_Integer>(s.xpos_lo | (s.xpos_hi << 8)));
            return true;
        }
        if (std::strcmp(key, "y") == 0) {
            lua_pushinteger(L, static_cast<lua_Integer>(s.ypos_lo | (s.ypos_hi << 8)));
            return true;
        }
        return false;
    }

    static int Lua_SpriteGet(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) return 1;
        Sprite s(slot);
        lua_createtable(L, 0, 44);
        lua_pushinteger(L, s.spriteid());               lua_setfield(L, -2, "spriteid");
        lua_pushinteger(L, s.yspeed());                 lua_setfield(L, -2, "yspeed");
        lua_pushinteger(L, s.xspeed());                 lua_setfield(L, -2, "xspeed");
        lua_pushinteger(L, s.table00c2());              lua_setfield(L, -2, "table00c2");
        lua_pushinteger(L, s.ypos_lo());                lua_setfield(L, -2, "ypos_lo");
        lua_pushinteger(L, s.xpos_lo());                lua_setfield(L, -2, "xpos_lo");
        lua_pushinteger(L, s.ypos_hi());                lua_setfield(L, -2, "ypos_hi");
        lua_pushinteger(L, s.xpos_hi());                lua_setfield(L, -2, "xpos_hi");
        lua_pushinteger(L, s.sub_ypos());               lua_setfield(L, -2, "sub_ypos");
        lua_pushinteger(L, s.sub_xpos());               lua_setfield(L, -2, "sub_xpos");
        lua_pushinteger(L, s.current_status());         lua_setfield(L, -2, "current_status");
        lua_pushinteger(L, s.current_status());         lua_setfield(L, -2, "status");
        lua_pushinteger(L, s.table1504());              lua_setfield(L, -2, "table1504");
        lua_pushinteger(L, s.table1510());              lua_setfield(L, -2, "table1510");
        lua_pushinteger(L, s.table151c());              lua_setfield(L, -2, "table151c");
        lua_pushinteger(L, s.table1528());              lua_setfield(L, -2, "table1528");
        lua_pushinteger(L, s.table1534());              lua_setfield(L, -2, "table1534");
        lua_pushinteger(L, s.decrementing_table1540()); lua_setfield(L, -2, "decrementing_table1540");
        lua_pushinteger(L, s.decrementing_table154c()); lua_setfield(L, -2, "decrementing_table154c");
        lua_pushinteger(L, s.decrementing_table1558()); lua_setfield(L, -2, "decrementing_table1558");
        lua_pushinteger(L, s.decrementing_table1564()); lua_setfield(L, -2, "decrementing_table1564");
        lua_pushinteger(L, s.table1570());              lua_setfield(L, -2, "table1570");
        lua_pushinteger(L, s.table157c());              lua_setfield(L, -2, "table157c");
        lua_pushinteger(L, s.table1588());              lua_setfield(L, -2, "table1588");
        lua_pushinteger(L, s.table1594());              lua_setfield(L, -2, "table1594");
        lua_pushinteger(L, s.xoffscreen_flag());        lua_setfield(L, -2, "xoffscreen_flag");
        lua_pushinteger(L, s.decrementing_table15ac()); lua_setfield(L, -2, "decrementing_table15ac");
        lua_pushinteger(L, s.slope_surface_its_on());   lua_setfield(L, -2, "slope_surface_its_on");
        lua_pushinteger(L, s.table15c4());              lua_setfield(L, -2, "table15c4");
        lua_pushinteger(L, s.table15d0());              lua_setfield(L, -2, "table15d0");
        lua_pushinteger(L, s.no_level_collision_flag());lua_setfield(L, -2, "no_level_collision_flag");
        lua_pushinteger(L, s.oamindex());               lua_setfield(L, -2, "oamindex");
        lua_pushinteger(L, s.table15f6());              lua_setfield(L, -2, "table15f6");
        lua_pushinteger(L, s.table1602());              lua_setfield(L, -2, "table1602");
        lua_pushinteger(L, s.table160e());              lua_setfield(L, -2, "table160e");
        lua_pushinteger(L, s.load_status_table_index());lua_setfield(L, -2, "load_status_table_index");
        lua_pushinteger(L, s.table1626());              lua_setfield(L, -2, "table1626");
        lua_pushinteger(L, s.table1632());              lua_setfield(L, -2, "table1632");
        lua_pushinteger(L, s.decrementing_table163e()); lua_setfield(L, -2, "decrementing_table163e");
        lua_pushinteger(L, s.table164a());              lua_setfield(L, -2, "table164a");
        lua_pushinteger(L, s.property_bits1656());      lua_setfield(L, -2, "property_bits1656");
        lua_pushinteger(L, s.property_bits1662());      lua_setfield(L, -2, "property_bits1662");
        lua_pushinteger(L, s.property_bits166e());      lua_setfield(L, -2, "property_bits166e");
        lua_pushinteger(L, s.property_bits167a());      lua_setfield(L, -2, "property_bits167a");
        lua_pushinteger(L, s.property_bits1686());      lua_setfield(L, -2, "property_bits1686");
        lua_pushinteger(L, s.yoffscreen_flag());        lua_setfield(L, -2, "yoffscreen_flag");
        lua_pushinteger(L, s.table187b());              lua_setfield(L, -2, "table187b");
        lua_pushinteger(L, s.property_bits190f());      lua_setfield(L, -2, "property_bits190f");
        // Campos combinados (uint16).
        lua_pushinteger(L, static_cast<lua_Integer>(s.xpos())); lua_setfield(L, -2, "x");
        lua_pushinteger(L, static_cast<lua_Integer>(s.ypos())); lua_setfield(L, -2, "y");
        return 1;
    }

    static int Lua_SpriteSet(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (slot < 0 || slot >= static_cast<int32>(SpritePool::Count())) {
            lua_pushboolean(L, 0);
            return 1;
        }
        const char* key = luaL_checkstring(L, 2);
        double v = luaL_checknumber(L, 3);
        SpriteSlot& s = g_sprite_slots[slot];
        lua_pushboolean(L, SpriteSlotSetField(s, key, v) ? 1 : 0);
        return 1;
    }

    static int Lua_SpriteX(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) return 1;
        lua_pushinteger(L, static_cast<lua_Integer>(Sprite(slot).xpos()));
        return 1;
    }
    static int Lua_SpriteSetX(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) { lua_pushboolean(L, 0); return 1; }
        Sprite s(slot);
        s.set_xpos(static_cast<uint16>(luaL_checkinteger(L, 2)));
        lua_pushboolean(L, 1);
        return 1;
    }
    static int Lua_SpriteY(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) return 1;
        lua_pushinteger(L, static_cast<lua_Integer>(Sprite(slot).ypos()));
        return 1;
    }
    static int Lua_SpriteSetY(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) { lua_pushboolean(L, 0); return 1; }
        Sprite s(slot);
        s.set_ypos(static_cast<uint16>(luaL_checkinteger(L, 2)));
        lua_pushboolean(L, 1);
        return 1;
    }
    static int Lua_SpriteXSpeed(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) return 1;
        lua_pushinteger(L, static_cast<lua_Integer>(static_cast<int8>(Sprite(slot).xspeed())));
        return 1;
    }
    static int Lua_SpriteSetXSpeed(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) { lua_pushboolean(L, 0); return 1; }
        Sprite(slot).xspeed() = static_cast<uint8>(luaL_checkinteger(L, 2));
        lua_pushboolean(L, 1);
        return 1;
    }
    static int Lua_SpriteYSpeed(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) return 1;
        lua_pushinteger(L, static_cast<lua_Integer>(static_cast<int8>(Sprite(slot).yspeed())));
        return 1;
    }
    static int Lua_SpriteSetYSpeed(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) { lua_pushboolean(L, 0); return 1; }
        Sprite(slot).yspeed() = static_cast<uint8>(luaL_checkinteger(L, 2));
        lua_pushboolean(L, 1);
        return 1;
    }
    static int Lua_SpriteStatus(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) return 1;
        lua_pushinteger(L, static_cast<lua_Integer>(Sprite(slot).current_status()));
        return 1;
    }
    static int Lua_SpriteSetStatus(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) { lua_pushboolean(L, 0); return 1; }
        Sprite(slot).current_status() = static_cast<uint8>(luaL_checkinteger(L, 2));
        lua_pushboolean(L, 1);
        return 1;
    }
    static int Lua_SpriteSpriteId(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) return 1;
        lua_pushinteger(L, static_cast<lua_Integer>(Sprite(slot).spriteid()));
        return 1;
    }
    static int Lua_SpriteSetSpriteId(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) { lua_pushboolean(L, 0); return 1; }
        Sprite(slot).spriteid() = static_cast<uint8>(luaL_checkinteger(L, 2));
        lua_pushboolean(L, 1);
        return 1;
    }
    static int Lua_SpriteProperty(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) return 1;
        const char* name = luaL_checkstring(L, 2);
        Sprite s(slot);
        lua_Integer v = 0;
        // Tablas de propiedad (bitfields)
        if (std::strcmp(name, "bits1656") == 0) v = s.property_bits1656();
        else if (std::strcmp(name, "bits1662") == 0) v = s.property_bits1662();
        else if (std::strcmp(name, "bits166e") == 0) v = s.property_bits166e();
        else if (std::strcmp(name, "bits167a") == 0) v = s.property_bits167a();
        else if (std::strcmp(name, "bits1686") == 0) v = s.property_bits1686();
        else if (std::strcmp(name, "bits190f") == 0) v = s.property_bits190f();
        // Temporizadores decrementables
        else if (std::strcmp(name, "timer1540") == 0) v = s.decrementing_table1540();
        else if (std::strcmp(name, "timer1558") == 0) v = s.decrementing_table1558();
        else if (std::strcmp(name, "timer1564") == 0) v = s.decrementing_table1564();
        else if (std::strcmp(name, "timer15ac") == 0) v = s.decrementing_table15ac();
        // Tablas de estado
        else if (std::strcmp(name, "table157c") == 0) v = s.table157c();      // dirección / flip
        else if (std::strcmp(name, "table1588") == 0) v = s.table1588();      // colisión nivel (suelo/pared/techo)
        else if (std::strcmp(name, "table15f6") == 0) v = s.table15f6();      // flip vertical / estado muerte
        else if (std::strcmp(name, "table1602") == 0) v = s.table1602();      // estado aplastado/muerte
        else if (std::strcmp(name, "table1632") == 0) v = s.table1632();      // prioridad capas BG
        else { lua_pushnil(L); return 1; }
        lua_pushinteger(L, v);
        return 1;
    }
    static int Lua_SpriteSetProperty(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) { lua_pushboolean(L, 0); return 1; }
        const char* name = luaL_checkstring(L, 2);
        lua_Integer v = luaL_checkinteger(L, 3);
        Sprite s(slot);
        bool ok = false;
        // Tablas de propiedad (bitfields)
        if (std::strcmp(name, "bits1656") == 0) { s.property_bits1656() = static_cast<uint8>(v); ok = true; }
        else if (std::strcmp(name, "bits1662") == 0) { s.property_bits1662() = static_cast<uint8>(v); ok = true; }
        else if (std::strcmp(name, "bits166e") == 0) { s.property_bits166e() = static_cast<uint8>(v); ok = true; }
        else if (std::strcmp(name, "bits167a") == 0) { s.property_bits167a() = static_cast<uint8>(v); ok = true; }
        else if (std::strcmp(name, "bits1686") == 0) { s.property_bits1686() = static_cast<uint8>(v); ok = true; }
        else if (std::strcmp(name, "bits190f") == 0) { s.property_bits190f() = static_cast<uint8>(v); ok = true; }
        // Temporizadores decrementables
        else if (std::strcmp(name, "timer1540") == 0) { s.decrementing_table1540() = static_cast<uint8>(v); ok = true; }
        else if (std::strcmp(name, "timer1558") == 0) { s.decrementing_table1558() = static_cast<uint8>(v); ok = true; }
        else if (std::strcmp(name, "timer1564") == 0) { s.decrementing_table1564() = static_cast<uint8>(v); ok = true; }
        else if (std::strcmp(name, "timer15ac") == 0) { s.decrementing_table15ac() = static_cast<uint8>(v); ok = true; }
        // Tablas de estado
        else if (std::strcmp(name, "table157c") == 0) { s.table157c() = static_cast<uint8>(v); ok = true; }
        else if (std::strcmp(name, "table1588") == 0) { s.table1588() = static_cast<uint8>(v); ok = true; }
        else if (std::strcmp(name, "table15f6") == 0) { s.table15f6() = static_cast<uint8>(v); ok = true; }
        else if (std::strcmp(name, "table1602") == 0) { s.table1602() = static_cast<uint8>(v); ok = true; }
        else if (std::strcmp(name, "table1632") == 0) { s.table1632() = static_cast<uint8>(v); ok = true; }
        lua_pushboolean(L, ok ? 1 : 0);
        return 1;
    }
    static int Lua_SpriteSpawn(lua_State* L) {
        uint8 sprite_id = static_cast<uint8>(luaL_checkinteger(L, 1));
        uint16 px = static_cast<uint16>(luaL_optinteger(L, 2, 0));
        uint16 py = static_cast<uint16>(luaL_optinteger(L, 3, 0));

        int32 k = SpritePool::AllocateSlot(true);
        if (k < 0) {
            lua_pushnil(L);
            return 1;
        }
        Sprite s(k);
        s.spriteid() = sprite_id;
        s.current_status() = 1; // Se inicializa en el próximo frame
        s.set_xpos(px);
        s.set_ypos(py);
        s.xspeed() = 0;
        s.yspeed() = 0;
        InitializeNormalSpriteRAMTables(k);
        AssignEntityForSlot(k, sprite_id);
        lua_pushinteger(L, k);
        return 1;
    }
    static int Lua_SpriteKill(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) { lua_pushboolean(L, 0); return 1; }
        Sprite(slot).current_status() = 0;
        lua_pushboolean(L, 1);
        return 1;
    }
    static int Lua_SpriteStun(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) { lua_pushboolean(L, 0); return 1; }
        Sprite s(slot);
        s.current_status() = 9;        // Aturdido
        s.decrementing_table1540() = 8; // Timer de aturdido (8 frames)
        lua_pushboolean(L, 1);
        return 1;
    }
    static int Lua_SpriteDead(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) { lua_pushboolean(L, 0); return 1; }
        // current_status = 2 (muerto).
        // Slots vanilla: SprStatus02_Dead ejecuta la animación de muerte original
        // de SMW (GFX por OAM, sub_1A685 / SprStatus02_Dead).
        // Slots custom (kStatusCustomEntity): ProcessNormalSprites despacha a
        // EntityManager::UpdateCustomDeadSlot, que ejecuta el comportamiento de
        // muerte original encapsulado (gravedad) sin dibujar GFX vanilla y deja
        // el lifetime en manos de Lua (el on_update de la entidad cuenta su
        // propio temporizador y llama a Destroy()).
        Sprite(slot).current_status() = 2;
        lua_pushboolean(L, 1);
        return 1;
    }
    static int Lua_SpriteIsActive(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (!SpriteSlotExists(L, slot)) { lua_pushboolean(L, 0); return 1; }
        lua_pushboolean(L, Sprite(slot).current_status() != 0 ? 1 : 0);
        return 1;
    }
    static int Lua_SpriteList(lua_State* L) {
        lua_createtable(L, 0, 0);
        int32 n = 0;
        for (size_t i = 0; i < SpritePool::Count(); ++i) {
            if (g_sprite_slots[i].current_status != 0) {
                lua_pushinteger(L, static_cast<lua_Integer>(i));
                lua_rawseti(L, -2, ++n);
            }
        }
        return 1;
    }

    static int Lua_SpriteAllocateSlot(lua_State* L) {
        bool prefer_extended = lua_toboolean(L, 1) != 0;
        int32 slot = SpritePool::AllocateSlot(prefer_extended);
        if (slot < 0) {
            lua_pushnil(L);
        } else {
            lua_pushinteger(L, static_cast<lua_Integer>(slot));
        }
        return 1;
    }

    static int Lua_SpriteIsSlotFree(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (slot < 0 || static_cast<size_t>(slot) >= SpritePool::Count()) {
            lua_pushboolean(L, 0);
            return 1;
        }
        lua_pushboolean(L, g_sprite_slots[slot].current_status == 0 ? 1 : 0);
        return 1;
    }

    static int Lua_SpriteFreeSlot(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (slot < 0 || static_cast<size_t>(slot) >= SpritePool::Count()) {
            lua_pushboolean(L, 0);
            return 1;
        }
        g_sprite_slots[slot].current_status = 0;
        g_sprite_slots[slot].spriteid = 0;
        lua_pushboolean(L, 1);
        return 1;
    }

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
        lua_pushnumber(L, e->hitbox_w);             lua_setfield(L, -2, "hitbox_w");
        lua_pushnumber(L, e->hitbox_h);             lua_setfield(L, -2, "hitbox_h");
        lua_pushnumber(L, e->hitbox_ox);            lua_setfield(L, -2, "hitbox_ox");
        lua_pushnumber(L, e->hitbox_oy);            lua_setfield(L, -2, "hitbox_oy");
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
                if (g_sprite_slots[slot].current_status == SpritePool::kStatusCustomEntity ||
                    EntityManager::IsCustomEntitySlot(slot)) {
                    g_sprite_slots[slot].current_status = 0;
                    g_sprite_slots[slot].spriteid = 0;
                }
                EntityManager::UnmarkCustomSlot(slot);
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
        else if (std::strcmp(key, "hitbox_w") == 0) lua_pushnumber(L, static_cast<lua_Number>(e->hitbox_w));
        else if (std::strcmp(key, "hitbox_h") == 0) lua_pushnumber(L, static_cast<lua_Number>(e->hitbox_h));
        else if (std::strcmp(key, "hitbox_ox") == 0) lua_pushnumber(L, static_cast<lua_Number>(e->hitbox_ox));
        else if (std::strcmp(key, "hitbox_oy") == 0) lua_pushnumber(L, static_cast<lua_Number>(e->hitbox_oy));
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
            else if (std::strcmp(key, "vx") == 0) s.xspeed() = static_cast<uint8>(static_cast<int8>(luaL_checknumber(L, 3)));
            else if (std::strcmp(key, "vy") == 0) s.yspeed() = static_cast<uint8>(static_cast<int8>(luaL_checknumber(L, 3)));
            else if (std::strcmp(key, "status") == 0) s.current_status() = static_cast<uint8>(luaL_checknumber(L, 3));
            else if (std::strcmp(key, "sprite_id") == 0) s.spriteid() = static_cast<uint8>(luaL_checknumber(L, 3));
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
        else if (std::strcmp(key, "hitbox_w") == 0) { e->hitbox_w = static_cast<float>(luaL_checknumber(L, 3)); }
        else if (std::strcmp(key, "hitbox_h") == 0) { e->hitbox_h = static_cast<float>(luaL_checknumber(L, 3)); }
        else if (std::strcmp(key, "hitbox_ox") == 0) { e->hitbox_ox = static_cast<float>(luaL_checknumber(L, 3)); }
        else if (std::strcmp(key, "hitbox_oy") == 0) { e->hitbox_oy = static_cast<float>(luaL_checknumber(L, 3)); }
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

    int Lua_PhysicsSpawnExtSprite(lua_State* L) {
        uint8 sprite_id = static_cast<uint8>(luaL_checkinteger(L, 1));
        int16 x = static_cast<int16>(luaL_checkinteger(L, 2));
        int16 y = static_cast<int16>(luaL_checkinteger(L, 3));
        int8 xspeed = static_cast<int8>(luaL_checkinteger(L, 4));
        int8 yspeed = static_cast<int8>(luaL_checkinteger(L, 5));
        uint8 slot = EntityManager::SpawnExtSprite(sprite_id, x, y, xspeed, yspeed);
        if (slot == 0xFF) {
            lua_pushnil(L);
        } else {
            lua_pushinteger(L, static_cast<lua_Integer>(slot));
        }
        return 1;
    }

    int Lua_PhysicsSpawnClusterSprite(lua_State* L) {
        uint8 sprite_id = static_cast<uint8>(luaL_checkinteger(L, 1));
        int16 x = static_cast<int16>(luaL_checkinteger(L, 2));
        int16 y = static_cast<int16>(luaL_checkinteger(L, 3));
        int8 xspeed = static_cast<int8>(luaL_checkinteger(L, 4));
        int8 yspeed = static_cast<int8>(luaL_checkinteger(L, 5));
        uint8 slot = EntityManager::SpawnClusterSprite(sprite_id, x, y, xspeed, yspeed);
        if (slot == 0xFF) {
            lua_pushnil(L);
        } else {
            lua_pushinteger(L, static_cast<lua_Integer>(slot));
        }
        return 1;
    }

    int Lua_PhysicsSpawnOverworldSprite(lua_State* L) {
        uint8 sprite_id = static_cast<uint8>(luaL_checkinteger(L, 1));
        int16 x = static_cast<int16>(luaL_checkinteger(L, 2));
        int16 y = static_cast<int16>(luaL_checkinteger(L, 3));
        int8 xspeed = static_cast<int8>(luaL_checkinteger(L, 4));
        int8 yspeed = static_cast<int8>(luaL_checkinteger(L, 5));
        uint8 slot = EntityManager::SpawnOverworldSprite(sprite_id, x, y, xspeed, yspeed);
        if (slot == 0xFF) {
            lua_pushnil(L);
        } else {
            lua_pushinteger(L, static_cast<lua_Integer>(slot));
        }
        return 1;
    }

    int Lua_PhysicsCheckSpriteToSpriteCollision(lua_State* L) {
        int32 slot1 = static_cast<int32>(luaL_checkinteger(L, 1));
        int32 slot2 = static_cast<int32>(luaL_checkinteger(L, 2));
        bool result = EntityManager::CheckSpriteToSpriteCollision(slot1, slot2);
        lua_pushboolean(L, result ? 1 : 0);
        return 1;
    }

    int Lua_PhysicsDamageSpriteByShell(lua_State* L) {
        int32 shell_slot = static_cast<int32>(luaL_checkinteger(L, 1));
        int32 target_slot = static_cast<int32>(luaL_checkinteger(L, 2));
        EntityManager::DamageSpriteByShell(shell_slot, target_slot);
        return 0;
    }

    int Lua_PhysicsBounceSpriteOff(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        EntityManager::BounceSpriteOff(slot);
        return 0;
    }

    int Lua_YoshiGetSwallowTimer(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(EntityManager::YoshiGetSwallowTimer()));
        return 1;
    }

    int Lua_YoshiGetKeyInMouth(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(EntityManager::YoshiGetKeyInMouth()));
        return 1;
    }

    int Lua_YoshiGetColor(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(yoshi.current_yoshi_color()));
        return 1;
    }

    int Lua_YoshiSetColor(lua_State* L) {
        yoshi.current_yoshi_color() = static_cast<uint8>(luaL_checkinteger(L, 1));
        return 0;
    }

    int Lua_YoshiGetX(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(yoshi.xpos()));
        return 1;
    }

    int Lua_YoshiGetY(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(yoshi.ypos()));
        return 1;
    }

    int Lua_YoshiGetHasWings(lua_State* L) {
        lua_pushboolean(L, yoshi.yoshi_has_wings() ? 1 : 0);
        return 1;
    }

    int Lua_YoshiSetHasWings(lua_State* L) {
        yoshi.yoshi_has_wings() = lua_toboolean(L, 1) ? 1 : 0;
        return 0;
    }

    int Lua_YoshiGetStrayFlag(lua_State* L) {
        lua_pushboolean(L, yoshi.stray_yoshi_flag() ? 1 : 0);
        return 1;
    }

    int Lua_YoshiGetStompGroundFlag(lua_State* L) {
        lua_pushboolean(L, yoshi.stomp_ground_flag() ? 1 : 0);
        return 1;
    }

    int Lua_YoshiGetDuckingFlag(lua_State* L) {
        lua_pushboolean(L, yoshi.ducking_flag() ? 1 : 0);
        return 1;
    }

    int Lua_YoshiGetEggLayTimer(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(yoshi.egg_lay_timer()));
        return 1;
    }

    int Lua_YoshiGetBerryBeingEaten(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(yoshi.berry_being_eaten()));
        return 1;
    }

    int Lua_YoshiGetLaidEggContents(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(yoshi.laid_egg_contents()));
        return 1;
    }

    int Lua_YoshiGetInPipe(lua_State* L) {
        lua_pushboolean(L, yoshi.in_pipe() ? 1 : 0);
        return 1;
    }

    int Lua_YoshiGetCarryOverLevelsFlag(lua_State* L) {
        lua_pushboolean(L, yoshi.carry_over_levels_flag() ? 1 : 0);
        return 1;
    }

    // smw.graphics.* bindings
    int Lua_GraphicsSetSpriteOverride(lua_State* L) {
        uint8 sprite_id = static_cast<uint8>(luaL_checkinteger(L, 1));
        const char* texture_id = luaL_checkstring(L, 2);
        HybridRenderBackend::Instance().SetSpriteOverride(sprite_id, texture_id);
        return 0;
    }

    int Lua_GraphicsClearSpriteOverride(lua_State* L) {
        uint8 sprite_id = static_cast<uint8>(luaL_checkinteger(L, 1));
        HybridRenderBackend::Instance().ClearSpriteOverride(sprite_id);
        return 0;
    }

    int Lua_GraphicsGetSpriteOverride(lua_State* L) {
        uint8 sprite_id = static_cast<uint8>(luaL_checkinteger(L, 1));
        const char* tex = HybridRenderBackend::Instance().GetSpriteOverride(sprite_id);
        if (tex && tex[0] != '\0')
            lua_pushstring(L, tex);
        else
            lua_pushnil(L);
        return 1;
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

    // Estado de teclado para el evento "key_down" y smw.input.key_down(scancode).
    std::set<uint16_t> g_keys_down;

    int Lua_InputKeyDown(lua_State* L) {
        uint16 scancode = static_cast<uint16_t>(luaL_checkinteger(L, 1));
        lua_pushboolean(L, g_keys_down.count(scancode) ? 1 : 0);
        return 1;
    }

    // -------------------------------------------------------------------------
    // smw.ui.* bindings (elementos de HUD/UI renderizados sobre el juego,
    // en overlay_render cada frame).
    // en overlay_render cada frame).
    // -------------------------------------------------------------------------

    struct UIElement {
        int id = 0;
        int type = 0;      // 0 = texto, 1 = rect, 2 = imagen
        std::string text;
        std::string texture_id;
        int x = 0, y = 0;
        int w = 0, h = 0;
        uint8 r = 255, g = 255, b = 255, a = 255;
    };

    std::unordered_map<int, UIElement> g_ui_elements;
    int g_ui_next_id = 1;

    static UIElement* UIFind(int id) {
        auto it = g_ui_elements.find(id);
        return it == g_ui_elements.end() ? nullptr : &it->second;
    }

    static int UIUpsert(UIElement el) {
        if (el.id <= 0) {
            el.id = g_ui_next_id++;
            g_ui_elements.emplace(el.id, el);
            return el.id;
        }
        if (auto* e = UIFind(el.id)) {
            *e = el;
            e->id = el.id;
        } else {
            g_ui_elements.emplace(el.id, el);
        }
        return el.id;
    }

    static int Lua_UIText(lua_State* L) {
        int id = static_cast<int>(luaL_optinteger(L, 1, 0));
        const char* text = luaL_checkstring(L, 2);
        int x = static_cast<int>(luaL_checkinteger(L, 3));
        int y = static_cast<int>(luaL_checkinteger(L, 4));
        uint8 r = static_cast<uint8>(std::clamp<lua_Integer>(luaL_optinteger(L, 5, 255), 0, 255));
        uint8 g = static_cast<uint8>(std::clamp<lua_Integer>(luaL_optinteger(L, 6, 255), 0, 255));
        uint8 b = static_cast<uint8>(std::clamp<lua_Integer>(luaL_optinteger(L, 7, 255), 0, 255));
        UIElement el;
        el.type = 0;
        el.text = text;
        el.x = x;
        el.y = y;
        el.r = r;
        el.g = g;
        el.b = b;
        el.a = 255;
        el.id = id;
        lua_pushinteger(L, UIUpsert(el));
        return 1;
    }

    static int Lua_UIRect(lua_State* L) {
        int id = static_cast<int>(luaL_optinteger(L, 1, 0));
        int x = static_cast<int>(luaL_checkinteger(L, 2));
        int y = static_cast<int>(luaL_checkinteger(L, 3));
        int w = static_cast<int>(luaL_checkinteger(L, 4));
        int h = static_cast<int>(luaL_checkinteger(L, 5));
        uint8 r = static_cast<uint8>(std::clamp<lua_Integer>(luaL_optinteger(L, 6, 0), 0, 255));
        uint8 g = static_cast<uint8>(std::clamp<lua_Integer>(luaL_optinteger(L, 7, 0), 0, 255));
        uint8 b = static_cast<uint8>(std::clamp<lua_Integer>(luaL_optinteger(L, 8, 0), 0, 255));
        uint8 a = static_cast<uint8>(std::clamp<lua_Integer>(luaL_optinteger(L, 9, 255), 0, 255));
        UIElement el;
        el.type = 1;
        el.x = x;
        el.y = y;
        el.w = w;
        el.h = h;
        el.r = r;
        el.g = g;
        el.b = b;
        el.a = a;
        el.id = id;
        lua_pushinteger(L, UIUpsert(el));
        return 1;
    }

    static int Lua_UIImage(lua_State* L) {
        int id = static_cast<int>(luaL_optinteger(L, 1, 0));
        const char* tex = luaL_checkstring(L, 2);
        int x = static_cast<int>(luaL_checkinteger(L, 3));
        int y = static_cast<int>(luaL_checkinteger(L, 4));
        int w = static_cast<int>(luaL_optinteger(L, 5, 0));
        int h = static_cast<int>(luaL_optinteger(L, 6, 0));
        uint8 a = static_cast<uint8>(std::clamp<lua_Integer>(luaL_optinteger(L, 7, 255), 0, 255));
        UIElement el;
        el.type = 2;
        el.texture_id = tex;
        el.x = x;
        el.y = y;
        el.w = w;
        el.h = h;
        el.a = a;
        el.id = id;
        lua_pushinteger(L, UIUpsert(el));
        return 1;
    }

    static int Lua_UIRemove(lua_State* L) {
        int id = static_cast<int>(luaL_checkinteger(L, 1));
        lua_pushboolean(L, g_ui_elements.erase(id) ? 1 : 0);
        return 1;
    }

    static int Lua_UIClear(lua_State* /*L*/) {
        g_ui_elements.clear();
        return 0;
    }

    static void RenderUIElements() {
        auto& eng = LuaScriptEngine::Instance();
        uint8* dst = eng.ScenePixels();
        if (!dst || g_ui_elements.empty())
            return;
        int pitch = eng.ScenePitch();
        int dw = eng.SceneWidth();
        int dh = eng.SceneHeight();
        int scale = eng.SceneScale();
        for (const auto& kv : g_ui_elements) {
            const UIElement& el = kv.second;
            int x = el.x * scale;
            int y = el.y * scale;
            if (el.type == 0) {
                LuaConstants::DrawTextARGB(dst, pitch, dw, dh, el.text.c_str(), x, y, el.r, el.g, el.b, scale);
            } else if (el.type == 1) {
                LuaConstants::DrawRectARGB(dst, pitch, dw, dh, x, y, el.w * scale, el.h * scale, el.r, el.g, el.b, el.a);
            } else if (el.type == 2) {
                if (el.texture_id.empty())
                    continue;
                const auto* tex = HybridRenderBackend::Instance().FindTexture(el.texture_id.c_str());
                if (!tex)
                    continue;
                int w = el.w > 0 ? el.w * scale : static_cast<int>(tex->width) * scale;
                int h = el.h > 0 ? el.h * scale : static_cast<int>(tex->height) * scale;
                HybridRenderBackend::BlitTextureARGB(dst, pitch, dw, dh, *tex, x, y, w, h, false, false, el.a);
            }
        }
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
    // smw.game.* bindings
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
    // smw.game.* — funciones originales de SMW (Fase 2).
    // Envuelven rutinas de smw_0*.cpp sin modificarlas.
    // -------------------------------------------------------------------------

    int Lua_GameHurtPlayer(lua_State* /*L*/) {
        player.Hurt();
        return 0;
    }

    int Lua_GameKillPlayer(lua_State* /*L*/) {
        player.Kill();
        return 0;
    }

    int Lua_GameCheckPlayerSpriteCollision(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (slot < 0 || slot >= static_cast<int32>(SpritePool::Count())) {
            lua_pushinteger(L, 0);
            return 1;
        }
        lua_pushinteger(L, static_cast<lua_Integer>(CheckPlayerToNormalSpriteCollision(slot)));
        return 1;
    }

    int Lua_GameStompSprite(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (slot < 0 || slot >= static_cast<int32>(SpritePool::Count())) {
            lua_pushinteger(L, 0);
            return 1;
        }
        lua_pushinteger(L, static_cast<lua_Integer>(CheckPlayerToNormalSpriteCollision(slot)));
        return 1;
    }

    int Lua_GameCheckSpriteSpriteContact(lua_State* L) {
        int32 a = static_cast<int32>(luaL_checkinteger(L, 1));
        int32 b = static_cast<int32>(luaL_checkinteger(L, 2));
        if (a < 0 || a >= static_cast<int32>(SpritePool::Count()) ||
            b < 0 || b >= static_cast<int32>(SpritePool::Count())) {
            lua_pushboolean(L, 0);
            return 1;
        }
        CollInfo ca{}, cb{};
        Hitbox::GetSpriteClippingA(a, &ca);
        Hitbox::GetSpriteClippingB(b, &cb);
        Hitbox ha = Hitbox::FromCollInfoA(ca);
        Hitbox hb = Hitbox::FromCollInfoB(cb);
        lua_pushboolean(L, ha.Intersects(hb) ? 1 : 0);
        return 1;
    }

    int Lua_GameSpriteGravity(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (slot < 0 || slot >= static_cast<int32>(SpritePool::Count())) return 0;
        HandleNormalSpriteGravity(slot);
        return 0;
    }

    int Lua_GameSpriteLevelCollision(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (slot < 0 || slot >= static_cast<int32>(SpritePool::Count())) return 0;
        HandleNormalSpriteLevelCollision(slot);
        return 0;
    }

    int Lua_GameSpriteCheckFloor(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (slot < 0 || slot >= static_cast<int32>(SpritePool::Count())) { lua_pushinteger(L, 0); return 1; }
        lua_pushinteger(L, static_cast<lua_Integer>(CheckNormalSpriteLevelColl_Floor(slot)));
        return 1;
    }

    int Lua_GameSpriteCheckCeiling(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (slot < 0 || slot >= static_cast<int32>(SpritePool::Count())) { lua_pushinteger(L, 0); return 1; }
        lua_pushinteger(L, static_cast<lua_Integer>(CheckNormalSpriteLevelColl_Ceiling(slot)));
        return 1;
    }

    int Lua_GameSpriteUpdateX(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (slot < 0 || slot >= static_cast<int32>(SpritePool::Count())) { lua_pushinteger(L, 0); return 1; }
        lua_pushinteger(L, static_cast<lua_Integer>(UpdateNormalSpritePosition_X(slot)));
        return 1;
    }

    int Lua_GameSpriteUpdateY(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (slot < 0 || slot >= static_cast<int32>(SpritePool::Count())) { lua_pushinteger(L, 0); return 1; }
        lua_pushinteger(L, static_cast<lua_Integer>(UpdateNormalSpritePosition_Y(slot)));
        return 1;
    }

    int Lua_GameSpriteChangeDirection(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (slot < 0 || slot >= static_cast<int32>(SpritePool::Count())) return 0;
        ChangeNormalSpriteDirection(slot);
        return 0;
    }

    int Lua_GameSpriteFlipDirection(lua_State* L) {
        int32 slot = static_cast<int32>(luaL_checkinteger(L, 1));
        if (slot < 0 || slot >= static_cast<int32>(SpritePool::Count())) return 0;
        ChangeNormalSpriteDirection_FlipXSpeedAndDirection(slot);
        return 0;
    }

    int Lua_GameTimerStarPower(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(timers.star_power()));
        return 1;
    }
    int Lua_GameSetTimerStarPower(lua_State* L) {
        timers.star_power() = static_cast<uint8>(luaL_checkinteger(L, 1));
        return 0;
    }
    int Lua_GameTimerPlayerHurt(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(timers.player_hurt()));
        return 1;
    }
    int Lua_GameSetTimerPlayerHurt(lua_State* L) {
        timers.player_hurt() = static_cast<uint8>(luaL_checkinteger(L, 1));
        return 0;
    }
    int Lua_GameTimerEndLevel(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(timers.end_level()));
        return 1;
    }
    int Lua_GameSetTimerEndLevel(lua_State* L) {
        timers.end_level() = static_cast<uint8>(luaL_checkinteger(L, 1));
        return 0;
    }

    int Lua_GameSpritesLocked(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(game_flags.sprites_locked()));
        return 1;
    }
    int Lua_GameSetSpritesLocked(lua_State* L) {
        game_flags.sprites_locked() = static_cast<uint8>(luaL_checkinteger(L, 1));
        return 0;
    }
    int Lua_GamePause(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(game_flags.pause()));
        return 1;
    }
    int Lua_GameSetPause(lua_State* L) {
        game_flags.pause() = static_cast<uint8>(luaL_checkinteger(L, 1));
        return 0;
    }

    int Lua_GameConsecutiveEnemiesStomped(lua_State* L) {
        lua_pushinteger(L, static_cast<lua_Integer>(counters.consecutive_enemies_stomped()));
        return 1;
    }
    int Lua_GameSetConsecutiveEnemiesStomped(lua_State* L) {
        counters.consecutive_enemies_stomped() = static_cast<uint8>(luaL_checkinteger(L, 1));
        return 0;
    }

    // -------------------------------------------------------------------------
    // smw.prefabs.* — prefabs basados en sprites vanilla (Fase 4).
    // Un prefab guarda sprite_id + comportamiento; spawn_vanilla crea el slot
    // de sprite vanilla (código original de SMW) y retorna el número de slot.
    // -------------------------------------------------------------------------

    struct PrefabDef {
        uint8 sprite_id = 0xFF;
        uint32 behaviors = kBehavior_None;
        std::vector<std::string> components;
    };

    std::unordered_map<std::string, PrefabDef> g_prefabs;

    static uint32 PrefabAutoBehaviors(uint8 sprite_id) {
        if (sprite_id >= 0x00 && sprite_id <= 0x03)
            return kBehavior_Gravity | kBehavior_WalkPatrol | kBehavior_TurnOnWall | kBehavior_TurnOnLedge; // Koopas
        if (sprite_id >= 0x04 && sprite_id <= 0x07)
            return kBehavior_ShellKillable | kBehavior_Carryable; // Caparazones
        if (sprite_id >= 0x08 && sprite_id <= 0x3F)
            return kBehavior_Gravity | kBehavior_SolidTerrain | kBehavior_Stompable | kBehavior_HurtsPlayer |
                   kBehavior_StarKillable | kBehavior_FireballKillable | kBehavior_ShellKillable; // Enemigos
        return kBehavior_None;
    }

    int Lua_PrefabsDefineVanilla(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        luaL_checktype(L, 2, LUA_TTABLE);

        PrefabDef def;
        bool behaviors_explicit = false;

        lua_getfield(L, 2, "sprite_id");
        if (lua_isinteger(L, -1)) {
            def.sprite_id = static_cast<uint8>(lua_tointeger(L, -1));
        } else if (lua_isstring(L, -1)) {
            uint8 sid = 0;
            if (!LuaConstants::FindSprite(lua_tostring(L, -1), sid)) {
                lua_pushnil(L);
                lua_pushstring(L, "prefabs.define_vanilla: sprite desconocido");
                return 2;
            }
            def.sprite_id = sid;
        } else {
            lua_pushnil(L);
            lua_pushstring(L, "prefabs.define_vanilla: sprite_id requerido");
            return 2;
        }
        lua_pop(L, 1);

        uint32 behaviors = kBehavior_None;
        lua_getfield(L, 2, "behaviors");
        if (!lua_isnil(L, -1)) {
            behaviors = ResolveBehaviorMaskArg(L, -1);
            behaviors_explicit = true;
        }
        lua_pop(L, 1);

        lua_getfield(L, 2, "components");
        if (!lua_isnil(L, -1) && lua_istable(L, -1)) {
            size_t len = lua_rawlen(L, -1);
            for (size_t i = 1; i <= len; ++i) {
                lua_rawgeti(L, -1, static_cast<lua_Integer>(i));
                if (lua_isstring(L, -1)) {
                    const char* cname = lua_tostring(L, -1);
                    def.components.push_back(cname);
                    behaviors |= BehaviorMaskFromName(cname);
                }
                lua_pop(L, 1);
            }
        }
        lua_pop(L, 1);

        if (!behaviors_explicit)
            behaviors = PrefabAutoBehaviors(def.sprite_id);
        def.behaviors = behaviors;

        g_prefabs[name] = def;
        lua_pushboolean(L, 1);
        return 1;
    }

    int Lua_PrefabsSpawnVanilla(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        auto it = g_prefabs.find(name);
        if (it == g_prefabs.end()) {
            lua_pushnil(L);
            lua_pushstring(L, "prefab no definido: ");
            lua_pushstring(L, name);
            lua_concat(L, 2);
            return 2;
        }
        const PrefabDef& def = it->second;

        float px = static_cast<float>(luaL_optnumber(L, 2, 0.0f));
        float py = static_cast<float>(luaL_optnumber(L, 3, 0.0f));

        int32 k = SpritePool::AllocateSlot(true);
        if (k < 0) {
            lua_pushnil(L);
            return 1;
        }
        Sprite s(k);
        s.spriteid() = def.sprite_id;
        s.current_status() = 1; // Se inicializa en el próximo frame
        s.set_xpos(static_cast<uint16>(px));
        s.set_ypos(static_cast<uint16>(py));
        s.xspeed() = 0;
        s.yspeed() = 0;
        InitializeNormalSpriteRAMTables(k);
        AssignEntityForSlot(k, def.sprite_id);

        if (active_entities[k])
            active_entities[k]->behaviors = def.behaviors;

        lua_pushinteger(L, k);
        return 1;
    }

    int Lua_PrefabsList(lua_State* L) {
        lua_createtable(L, 0, 0);
        int32 n = 0;
        for (const auto& kv : g_prefabs) {
            lua_pushstring(L, kv.first.c_str());
            lua_rawseti(L, -2, ++n);
        }
        return 1;
    }

    int Lua_PrefabsGet(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        auto it = g_prefabs.find(name);
        if (it == g_prefabs.end()) {
            lua_pushnil(L);
            return 1;
        }
        const PrefabDef& def = it->second;
        lua_createtable(L, 0, 3);
        lua_pushinteger(L, static_cast<lua_Integer>(def.sprite_id));
        lua_setfield(L, -2, "sprite_id");
        lua_pushinteger(L, static_cast<lua_Integer>(def.behaviors));
        lua_setfield(L, -2, "behaviors");
        lua_createtable(L, static_cast<int>(def.components.size()), 0);
        for (size_t i = 0; i < def.components.size(); ++i) {
            lua_pushstring(L, def.components[i].c_str());
            lua_rawseti(L, -2, static_cast<lua_Integer>(i + 1));
        }
        lua_setfield(L, -2, "components");
        return 1;
    }

    // -------------------------------------------------------------------------
    // smw.timers.* bindings
    // -------------------------------------------------------------------------
    int Lua_TimersGetAll(lua_State* L) {
        lua_newtable(L);
        lua_pushinteger(L, static_cast<lua_Integer>(timers.star_power()));
        lua_setfield(L, -2, "star_power");
        lua_pushinteger(L, static_cast<lua_Integer>(timers.shake_layer1()));
        lua_setfield(L, -2, "shake_layer1");
        lua_pushinteger(L, static_cast<lua_Integer>(timers.end_level()));
        lua_setfield(L, -2, "end_level");
        lua_pushinteger(L, static_cast<lua_Integer>(timers.player_hurt()));
        lua_setfield(L, -2, "player_hurt");
        lua_pushinteger(L, static_cast<lua_Integer>(timers.give1up()));
        lua_setfield(L, -2, "give1up");
        return 1;
    }

    int Lua_TimerGet(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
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
    // smw.misc.* bindings
    // -------------------------------------------------------------------------
    int Lua_MiscGet(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        if (std::string(name) == "game_mode") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.game_mode()));
        } else if (std::string(name) == "screens_in_lvl") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.screens_in_lvl()));
        } else if (std::string(name) == "level_layout_flags") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.level_layout_flags()));
        } else if (std::string(name) == "exit_level_action") {
            lua_pushinteger(L, static_cast<lua_Integer>(misc.exit_level_action()));
        } else {
            lua_pushnil(L);
        }
        return 1;
    }

    int Lua_MiscSet(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        uint8 value = static_cast<uint8>(luaL_checkinteger(L, 2)) & 0xFFu;
        if (std::string(name) == "game_mode") {
            misc.game_mode() = value;
        } else if (std::string(name) == "screens_in_lvl") {
            misc.screens_in_lvl() = value;
        } else if (std::string(name) == "level_layout_flags") {
            misc.level_layout_flags() = value;
        } else if (std::string(name) == "exit_level_action") {
            misc.exit_level_action() = value;
        } else {
            return luaL_error(L, "unknown misc field: %s", name);
        }
        return 0;
    }

    // -------------------------------------------------------------------------
    // smw.game_flags.* bindings
    // -------------------------------------------------------------------------
    int Lua_GameFlagsGet(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        if (std::string(name) == "pause") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.pause()));
        } else if (std::string(name) == "ice_level") {
            lua_pushinteger(L, static_cast<lua_Integer>(game_flags.ice_level()));
        } else {
            lua_pushnil(L);
        }
        return 1;
    }

    int Lua_GameFlagsSet(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        uint8 value = static_cast<uint8>(luaL_checkinteger(L, 2)) & 0xFFu;
        if (std::string(name) == "pause") {
            game_flags.pause() = value;
        } else if (std::string(name) == "ice_level") {
            game_flags.ice_level() = value;
        } else {
            return luaL_error(L, "unknown game flag: %s", name);
        }
        return 0;
    }

    // -------------------------------------------------------------------------
    // smw.mirror.* bindings
    // -------------------------------------------------------------------------
    int Lua_MirrorGet(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        if (std::string(name) == "current_layer1_xpos") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.current_layer1_xpos()));
        } else if (std::string(name) == "m7_xpos") {
            lua_pushinteger(L, static_cast<lua_Integer>(mirror.m7_xpos()));
        } else {
            lua_pushnil(L);
        }
        return 1;
    }

    int Lua_MirrorSet(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        uint8 value = static_cast<uint8>(luaL_checkinteger(L, 2)) & 0xFFu;
        if (std::string(name) == "current_layer1_xpos") {
            mirror.current_layer1_xpos() = value;
        } else {
            return luaL_error(L, "unknown mirror field: %s", name);
        }
        return 0;
    }

    // -------------------------------------------------------------------------
    // smw.events.* bindings
    // -------------------------------------------------------------------------
    int Lua_EventsEmit(lua_State* L) {
        const char* event_name = luaL_checkstring(L, 1);
        LuaScriptEngine::Instance().EmitEvent(event_name);
        return 0;
    }

    // -------------------------------------------------------------------------
    // smw.level.* — escritura de tiles Map16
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
    // smw.audio.* — volumen y pausa
    // -------------------------------------------------------------------------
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

    int Lua_AudioLoadClip(lua_State* L) {
        const char* name = luaL_checkstring(L, 1);
        std::string path = ResolveModPath(luaL_checkstring(L, 2));
        bool ok = SdlAudioBackend::Instance().LoadNamedClip(name, path);
        lua_pushboolean(L, ok ? 1 : 0);
        return 1;
    }

    int Lua_AudioCreateSource(lua_State* L) {
        lua_pushinteger(L, SdlAudioBackend::Instance().CreateSource());
        return 1;
    }

    int Lua_AudioSourceSetClip(lua_State* L) {
        int id = static_cast<int>(luaL_checkinteger(L, 1));
        const char* name = luaL_checkstring(L, 2);
        lua_pushboolean(L, SdlAudioBackend::Instance().SourceSetClip(id, name) ? 1 : 0);
        return 1;
    }

    int Lua_AudioSourcePlay(lua_State* L) {
        int id = static_cast<int>(luaL_checkinteger(L, 1));
        lua_pushboolean(L, SdlAudioBackend::Instance().SourcePlay(id) ? 1 : 0);
        return 1;
    }

    int Lua_AudioSourceStop(lua_State* L) {
        int id = static_cast<int>(luaL_checkinteger(L, 1));
        lua_pushboolean(L, SdlAudioBackend::Instance().SourceStop(id) ? 1 : 0);
        return 1;
    }

    int Lua_AudioSourceSetVolume(lua_State* L) {
        int id = static_cast<int>(luaL_checkinteger(L, 1));
        float volume = static_cast<float>(luaL_checknumber(L, 2)); // 0.0 .. 1.0
        lua_pushboolean(L, SdlAudioBackend::Instance().SourceSetVolume(id, volume) ? 1 : 0);
        return 1;
    }

    int Lua_AudioSourceSetLoop(lua_State* L) {
        int id = static_cast<int>(luaL_checkinteger(L, 1));
        bool loop = lua_toboolean(L, 2) != 0;
        lua_pushboolean(L, SdlAudioBackend::Instance().SourceSetLoop(id, loop) ? 1 : 0);
        return 1;
    }

    int Lua_AudioSourceAttach(lua_State* L) {
        int id = static_cast<int>(luaL_checkinteger(L, 1));
        int entity_id = static_cast<int>(luaL_checkinteger(L, 2)); // -1 = mundo / desasociar
        lua_pushboolean(L, SdlAudioBackend::Instance().SourceAttach(id, entity_id) ? 1 : 0);
        return 1;
    }

    int Lua_AudioSourceDetach(lua_State* L) {
        int id = static_cast<int>(luaL_checkinteger(L, 1));
        lua_pushboolean(L, SdlAudioBackend::Instance().SourceAttach(id, -1) ? 1 : 0);
        return 1;
    }

    int Lua_AudioSourceSetPosition(lua_State* L) {
        int id = static_cast<int>(luaL_checkinteger(L, 1));
        float x = static_cast<float>(luaL_checknumber(L, 2));
        float y = static_cast<float>(luaL_checknumber(L, 3));
        lua_pushboolean(L, SdlAudioBackend::Instance().SourceSetPosition(id, x, y) ? 1 : 0);
        return 1;
    }

    int Lua_AudioSourcePlayOneShot(lua_State* L) {
        int id = static_cast<int>(luaL_checkinteger(L, 1));
        const char* name = luaL_checkstring(L, 2);
        lua_pushboolean(L, SdlAudioBackend::Instance().SourcePlayOneShot(id, name) ? 1 : 0);
        return 1;
    }

    int Lua_AudioListenerSet(lua_State* L) {
        float x = static_cast<float>(luaL_checknumber(L, 1));
        float y = static_cast<float>(luaL_checknumber(L, 2));
        SdlAudioBackend::Instance().ListenerSet(x, y);
        return 0;
    }

    int Lua_AudioListenerFollowPlayer(lua_State* L) {
        bool follow = lua_toboolean(L, 1) != 0;
        SdlAudioBackend::Instance().ListenerFollowPlayer(follow);
        return 0;
    }

    int Lua_AudioListenerGet(lua_State* L) {
        float x = 0.0f, y = 0.0f;
        SdlAudioBackend::Instance().ListenerGet(x, y);
        lua_pushnumber(L, x);
        lua_pushnumber(L, y);
        return 2;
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
        { "load_sfx",   Lua_AudioLoadSfx },
        { "load_music", Lua_AudioLoadMusic },
        { "play_sfx",   Lua_AudioPlaySfx },
        { "play_music", Lua_AudioPlayMusic },
        { "stop_music", Lua_AudioStopMusic },
        { "set_sfx_volume",   Lua_AudioSetSfxVolume },
        { "set_music_volume", Lua_AudioSetMusicVolume },
        { "pause_music",   Lua_AudioPauseMusic },
        { "resume_music",  Lua_AudioResumeMusic },
        { "load_clip",     Lua_AudioLoadClip },
        { "create_source", Lua_AudioCreateSource },
        { "source_set_clip",   Lua_AudioSourceSetClip },
        { "source_play",       Lua_AudioSourcePlay },
        { "source_stop",       Lua_AudioSourceStop },
        { "source_set_volume", Lua_AudioSourceSetVolume },
        { "source_set_loop",   Lua_AudioSourceSetLoop },
        { "source_attach",     Lua_AudioSourceAttach },
        { "source_detach",     Lua_AudioSourceDetach },
        { "source_set_position", Lua_AudioSourceSetPosition },
        { "source_play_one_shot", Lua_AudioSourcePlayOneShot },
        { "listener_set",   Lua_AudioListenerSet },
        { "listener_follow_player", Lua_AudioListenerFollowPlayer },
        { "listener_get",   Lua_AudioListenerGet },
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

    static const luaL_Reg kSpriteFuncs[] = {
        { "get",          Lua_SpriteGet },
        { "set",          Lua_SpriteSet },
        { "x",            Lua_SpriteX },
        { "set_x",        Lua_SpriteSetX },
        { "y",            Lua_SpriteY },
        { "set_y",        Lua_SpriteSetY },
        { "xspeed",       Lua_SpriteXSpeed },
        { "set_xspeed",   Lua_SpriteSetXSpeed },
        { "yspeed",       Lua_SpriteYSpeed },
        { "set_yspeed",   Lua_SpriteSetYSpeed },
        { "status",       Lua_SpriteStatus },
        { "set_status",   Lua_SpriteSetStatus },
        { "spriteid",     Lua_SpriteSpriteId },
        { "set_spriteid", Lua_SpriteSetSpriteId },
        { "property",     Lua_SpriteProperty },
        { "set_property", Lua_SpriteSetProperty },
        { "spawn",        Lua_SpriteSpawn },
        { "kill",         Lua_SpriteKill },
        { "stun",         Lua_SpriteStun },
        { "dead",         Lua_SpriteDead },
        { "is_active",    Lua_SpriteIsActive },
        { "list",         Lua_SpriteList },
        { "allocate_slot", Lua_SpriteAllocateSlot },
        { "is_slot_free",  Lua_SpriteIsSlotFree },
        { "free_slot",     Lua_SpriteFreeSlot },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kSpriteFuncs, 0);
    lua_setfield(L_, -2, "sprite");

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
        { "key_down",   Lua_InputKeyDown },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kInputFuncs, 0);
    lua_setfield(L_, -2, "input");

    static const luaL_Reg kUIFuncs[] = {
        { "text",   Lua_UIText },
        { "rect",   Lua_UIRect },
        { "image",  Lua_UIImage },
        { "remove", Lua_UIRemove },
        { "clear",  Lua_UIClear },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kUIFuncs, 0);
    lua_setfield(L_, -2, "ui");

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

    // smw.game.* — estado y bucle del juego
    static const luaL_Reg kGameFuncs[] = {
        { "get_mode",                 Lua_GameGetMode },
        { "set_mode",                 Lua_GameSetMode },
        { "process_mode",             Lua_GameProcessMode },
        { "run_one_frame",            Lua_GameRunOneFrame },
        { "poll_inputs",              Lua_GamePollInputs },
        { "hurt_player",              Lua_GameHurtPlayer },
        { "kill_player",              Lua_GameKillPlayer },
        { "check_player_sprite_collision", Lua_GameCheckPlayerSpriteCollision },
        { "stomp_sprite",             Lua_GameStompSprite },
        { "check_sprite_sprite_contact", Lua_GameCheckSpriteSpriteContact },
        { "sprite_gravity",           Lua_GameSpriteGravity },
        { "sprite_level_collision",   Lua_GameSpriteLevelCollision },
        { "sprite_check_floor",       Lua_GameSpriteCheckFloor },
        { "sprite_check_ceiling",     Lua_GameSpriteCheckCeiling },
        { "sprite_update_x",          Lua_GameSpriteUpdateX },
        { "sprite_update_y",          Lua_GameSpriteUpdateY },
        { "sprite_change_direction",  Lua_GameSpriteChangeDirection },
        { "sprite_flip_direction",    Lua_GameSpriteFlipDirection },
        { "timer_star_power",         Lua_GameTimerStarPower },
        { "set_timer_star_power",     Lua_GameSetTimerStarPower },
        { "timer_player_hurt",        Lua_GameTimerPlayerHurt },
        { "set_timer_player_hurt",    Lua_GameSetTimerPlayerHurt },
        { "timer_end_level",          Lua_GameTimerEndLevel },
        { "set_timer_end_level",      Lua_GameSetTimerEndLevel },
        { "sprites_locked",           Lua_GameSpritesLocked },
        { "set_sprites_locked",       Lua_GameSetSpritesLocked },
        { "pause",                    Lua_GamePause },
        { "set_pause",                Lua_GameSetPause },
        { "consecutive_enemies_stomped", Lua_GameConsecutiveEnemiesStomped },
        { "set_consecutive_enemies_stomped", Lua_GameSetConsecutiveEnemiesStomped },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kGameFuncs, 0);
    lua_setfield(L_, -2, "game");

    static const luaL_Reg kPrefabFuncs[] = {
        { "define_vanilla", Lua_PrefabsDefineVanilla },
        { "spawn_vanilla",  Lua_PrefabsSpawnVanilla },
        { "list",           Lua_PrefabsList },
        { "get",            Lua_PrefabsGet },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kPrefabFuncs, 0);
    lua_setfield(L_, -2, "prefabs");

    // smw.timers.* — acceso a temporizadores de SMW
    static const luaL_Reg kTimersFuncs[] = {
        { "get_all", Lua_TimersGetAll },
        { "get",     Lua_TimerGet },
        { "set",     Lua_TimerSet },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kTimersFuncs, 0);
    lua_setfield(L_, -2, "timers");

    // smw.misc.* — estado misceláneo de juego
    static const luaL_Reg kMiscFuncs[] = {
        { "get", Lua_MiscGet },
        { "set", Lua_MiscSet },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kMiscFuncs, 0);
    lua_setfield(L_, -2, "misc");

    // smw.game_flags.* — banderas del juego
    static const luaL_Reg kGameFlagsFuncs[] = {
        { "get", Lua_GameFlagsGet },
        { "set", Lua_GameFlagsSet },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kGameFlagsFuncs, 0);
    lua_setfield(L_, -2, "game_flags");

    // smw.mirror.* — espejos de registros PPU
    static const luaL_Reg kMirrorFuncs[] = {
        { "get", Lua_MirrorGet },
        { "set", Lua_MirrorSet },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kMirrorFuncs, 0);
    lua_setfield(L_, -2, "mirror");

    // smw.events.* — emitir eventos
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
        { "spawn_ext_sprite",       Lua_PhysicsSpawnExtSprite },
        { "spawn_cluster_sprite",   Lua_PhysicsSpawnClusterSprite },
        { "spawn_overworld_sprite", Lua_PhysicsSpawnOverworldSprite },
        { "check_sprite_collision", Lua_PhysicsCheckSpriteToSpriteCollision },
        { "damage_sprite_by_shell",    Lua_PhysicsDamageSpriteByShell },
        { "bounce_sprite_off",         Lua_PhysicsBounceSpriteOff },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kPhysicsFuncs, 0);
    lua_setfield(L_, -2, "physics");

    // smw.yoshi.* — estado de Yoshi (backup directo de g_ram).
    static const luaL_Reg kYoshiFuncs[] = {
        { "get_swallow_timer", Lua_YoshiGetSwallowTimer },
        { "get_key_in_mouth",  Lua_YoshiGetKeyInMouth },
        { "get_color",         Lua_YoshiGetColor },
        { "set_color",         Lua_YoshiSetColor },
        { "get_x",             Lua_YoshiGetX },
        { "get_y",             Lua_YoshiGetY },
        { "get_has_wings",     Lua_YoshiGetHasWings },
        { "set_has_wings",     Lua_YoshiSetHasWings },
        { "get_stray_flag",    Lua_YoshiGetStrayFlag },
        { "get_stomp_ground",  Lua_YoshiGetStompGroundFlag },
        { "get_ducking",       Lua_YoshiGetDuckingFlag },
        { "get_egg_lay_timer", Lua_YoshiGetEggLayTimer },
        { "get_berry_eaten",   Lua_YoshiGetBerryBeingEaten },
        { "get_egg_contents",  Lua_YoshiGetLaidEggContents },
        { "get_in_pipe",       Lua_YoshiGetInPipe },
        { "get_carry_over",    Lua_YoshiGetCarryOverLevelsFlag },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kYoshiFuncs, 0);
    lua_setfield(L_, -2, "yoshi");

    // smw.graphics.* — overrides de texturas PNG para sprites vanilla.
    static const luaL_Reg kGraphicsFuncs[] = {
        { "set_sprite_override", Lua_GraphicsSetSpriteOverride },
        { "clear_sprite_override", Lua_GraphicsClearSpriteOverride },
        { "get_sprite_override", Lua_GraphicsGetSpriteOverride },
        { nullptr, nullptr }
    };
    lua_newtable(L_);
    luaL_setfuncs(L_, kGraphicsFuncs, 0);
    lua_setfield(L_, -2, "graphics");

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

void LuaScriptEngine::SetKeyState(uint16 scancode, bool down) {
    if (down) {
        if (g_keys_down.insert(static_cast<uint16_t>(scancode)).second)
            EmitLuaInt("key_down", static_cast<int>(scancode));
    } else {
        g_keys_down.erase(static_cast<uint16_t>(scancode));
    }
}

bool LuaScriptEngine::IsKeyDown(uint16 scancode) {
    return g_keys_down.count(static_cast<uint16_t>(scancode)) > 0;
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
    scene_pixels_ = dst_pixels;
    scene_pitch_ = dst_pitch;
    scene_w_ = dst_w;
    scene_h_ = dst_h;
    scene_scale_ = std::max(1, render_scale);

    int logical_w = std::max(1, dst_w / scene_scale_);
    int logical_h = std::max(1, dst_h / scene_scale_);

    // Dibujar elementos de smw.ui.* encima del juego.
    RenderUIElements();

    auto it = event_refs_.find("overlay_render");
    if (it != event_refs_.end() && !it->second.empty())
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
