#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include "mod_loader.h"

struct lua_State;

// Real Lua 5.4 scripting engine implementing IScriptEngine.
// Exposes the "smw" Lua API table to mods:
//   - smw.log(msg), smw.get_frame(), smw.get_game_mode(), smw.get_loaded_mods()
//   - smw.on(event_name, fn)
//   - smw.scene.start(name), stop(), is_active(), clear(r,g,b), gradient(...), draw_image(...)
//   - smw.audio.load_sfx(ch,id,path), load_music(id,path), play_sfx(ch,id), play_music(id), stop_music()
//   - smw.gfx.load_png(id,path), has_texture(id), texture_size(id), draw(...)
//   - smw.player.get(), set(tbl), hurt(), kill()
//   - smw.save.save_slot(slot), load_slot(slot)
//   - smw.entities.dynamic_count(), legacy_count(), total_count()
class LuaScriptEngine : public IScriptEngine {
public:
    LuaScriptEngine() = default;
    ~LuaScriptEngine() override;

    // Create the Lua 5.4 VM, register the "smw" API, subscribe to EventSystem,
    // and install this engine on ModLoader.
    void Initialize();

    // Shut down the Lua VM cleanly.
    void Shutdown();

    // IScriptEngine overrides
    const char* Name() const override { return "Lua 5.4"; }
    bool LoadModScript(const ModManifest& manifest, const std::string& script_path) override;
    void Reset() override;

    // Custom mod scene hooks called by main.cpp when IsSceneActive() is true.
    bool IsSceneActive() const { return scene_active_; }
    const std::string& SceneName() const { return scene_name_; }
    void StartScene(const std::string& name);
    void StopScene();
    void UpdateScene(uint32 inputs);
    void RenderScene(uint8* dst_pixels, int dst_pitch, int dst_w, int dst_h, int render_scale);
    void RenderOverlay(uint8* dst_pixels, int dst_pitch, int dst_w, int dst_h, int render_scale);

    // Current scene render target (valid only during "scene_render" callbacks).
    uint8* ScenePixels() const { return scene_pixels_; }
    int ScenePitch() const { return scene_pitch_; }
    int SceneWidth() const { return scene_w_; }
    int SceneHeight() const { return scene_h_; }
    int SceneScale() const { return scene_scale_; }

    // Helpers used by Lua C bindings.
    const std::string& CurrentModDir() const { return current_mod_dir_; }
    void AddEventCallback(const std::string& event_name, int lua_ref);
    void SetFrameCounter(uint32 frame) { frame_counter_ = frame; }
    uint32 FrameCounter() const { return frame_counter_; }

    // Mouse input hooks called by main.cpp in logical SMW coordinates (0..255, 0..223).
    void SetMouseState(int x, int y, uint32 buttons_mask);
    void EmitMouseDown(int x, int y, int button);
    int MouseX() const { return mouse_x_; }
    int MouseY() const { return mouse_y_; }
    uint32 MouseButtons() const { return mouse_buttons_; }

    // Teclado para el evento "key_down" (se emite al presionar) y
    // smw.input.key_down(scancode) (estado actual).
    void SetKeyState(uint16 scancode, bool down);
    bool IsKeyDown(uint16 scancode);

    // Safe deferred mod reload (triggered by smw.mods.reload()).
    void RequestReload() { reload_pending_ = true; }
    void ProcessPendingReload();

    // Named event helpers for C++ menu hooks (e.g. FileSelect "MODS" option).
    bool HasEvent(const char* event_name) const;
    void EmitEvent(const char* event_name);

    // Submenu extension flag for native File Select (hides BG3 text while keeping BG intact).
    bool IsSubmenuActive() const { return submenu_active_; }
    void SetSubmenuActive(bool active) { submenu_active_ = active; }

    static LuaScriptEngine& Instance();

private:
    void OpenVm();
    void RegisterApi();
    void SubscribeEngineEvents();
    void ClearEventRefs();
    void EmitLuaVoid(const char* event_name);
    void EmitLuaInt(const char* event_name, int value);
    void EmitLuaBool(const char* event_name, bool value);
    void EmitLuaTwoInts(const char* event_name, int a, int b);
    bool HandleCallError(int status, const char* context);

    lua_State* L_ = nullptr;

public:
    // Animation system helper (static, access via Instance()).
    static void EmitLuaIntStringInt(const char* event_name, int a, const char* str, int b);
    bool events_subscribed_ = false;
    std::unordered_map<std::string, std::vector<int>> event_refs_;
    std::string current_mod_dir_;
    uint32 frame_counter_ = 0;

    bool scene_active_ = false;
    std::string scene_name_;
    uint8* scene_pixels_ = nullptr;
    int scene_pitch_ = 0;
    int scene_w_ = 0;
    int scene_h_ = 0;
    int scene_scale_ = 1;

    int mouse_x_ = 0;
    int mouse_y_ = 0;
    uint32 mouse_buttons_ = 0;
    bool reload_pending_ = false;
    bool submenu_active_ = false;
};
