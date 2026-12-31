#pragma once

#include <array>
#include <string>
#include <unordered_map>
#include <vector>
#include "render_manager.h"

// Hybrid rendering backend implementing IRenderBackend:
// - Keeps 100% legacy PPU/OAM rendering for all un-modded sprites and backgrounds.
// - Loads external PNG textures from "mods/gfx/" and "mods/*/gfx/" using stb_image.
// - Composites queued SpriteDrawCmd overlays directly into the ARGB8888 output
//   buffer (works identically with both SDL2 and OpenGL output methods).
// - Has NO 128-sprite or 32-per-scanline OAM limit for queued PNG overlays.
// - Automatically overlays any "sprite_XX.png" (2-digit hex sprite ID) found in
//   mods/ when that sprite slot is active on screen (zero overhead when unused).
class HybridRenderBackend : public IRenderBackend {
public:
    struct Texture {
        int width = 0;
        int height = 0;
        std::vector<uint32> argb; // ARGB8888 pixels (0xAARRGGBB)
    };

    struct PlayerPoseFrame {
        std::string texture_id;
        int anchor_x = 24;
        int anchor_y = 16;
        bool exported_facing_right = true;
        int layer_index = 0;
        int cape_variant = -1; // 0..3 when animated via cape_anim.png, -1 otherwise
    };

    struct CapeAnimFrame {
        std::string texture_id;
        int anchor_x = 24;
        int anchor_y = 16;
        bool in_front = false;
        bool exported_facing_right = true;
        int layer_index = 0;
    };

    HybridRenderBackend() = default;
    ~HybridRenderBackend() override = default;

    // Set the monotonic layer index assigned to subsequently loaded textures.
    void SetCurrentLayerIndex(int layer_index) { current_layer_index_ = layer_index; }
    int CurrentLayerIndex() const { return current_layer_index_; }

    // Activate this backend on RenderManager, optionally scan mods/ for PNG textures,
    // and register the automatic sprite_XX.png overlay hook.
    void Initialize(const std::string& mods_root = "mods", bool auto_scan_mods = true);

    // Re-scan mods/ directory for PNG textures without losing backend registration.
    size_t ReloadFromModsDir(const std::string& mods_root = "mods");

    // Load a single PNG file and cache it under texture_id.
    // If texture_id matches "sprite_XX" (2-digit hex), registers an auto-override.
    bool LoadTexturePng(const std::string& texture_id, const std::string& path);

    // Scan a single gfx directory for *.png files (keyed by filename stem).
    size_t LoadTexturesFromGfxDir(const std::string& gfx_dir);

    // Recursively scan an organized sprites/ directory for:
    //   - Player sprite sheets: sprites/player/{mario,luigi}/{small,big,fire,cape}/sheet.json
    //   - Individual sprite PNGs (and sprite_XX.png auto-overrides)
    size_t LoadTexturesFromSpritesDir(const std::string& sprites_dir);

    // Load and slice a single player entity/form sheet.json + strip PNGs.
    size_t LoadPlayerSheetManifest(const std::string& manifest_path, uint8 character, uint8 powerup);

    // Scan a gfx_sheets/ directory for *.png files (keyed as "gfx_sheets/<stem>").
    size_t LoadTexturesFromGfxSheetsDir(const std::string& sheets_dir);

    // Scan mods/gfx/ and mods/*/gfx/ for *.png files (keyed by filename stem).
    size_t LoadTexturesFromModsDir(const std::string& mods_root = "mods");

    // Apply PaletteManager recoloring to loaded player PNG frames when permitted by layer rules.
    size_t ApplyPaletteOverridesToLoadedPngs();

    // Called from PlayerDraw() when the player is visible this frame.
    // Returns true if a custom PNG frame replaced the player (caller should skip legacy OAM writes).
    bool TryQueuePlayerOverlay();
    bool HasAnyPlayerOverride() const { return player_override_count_ > 0; }

    bool HasTexture(const std::string& texture_id) const;
    const Texture* FindTexture(const std::string& texture_id) const;
    size_t TextureCount() const { return textures_.size(); }
    void ClearTextures();

    // Establece/limpia el override de textura PNG para un sprite vanilla (ID 0x00-0xFF).
    // Cuando el sprite con ese sprite_id está activo en pantalla, se dibuja la textura
    // PNG en lugar de los tiles OAM legacy.
    void SetSpriteOverride(uint8 sprite_id, const std::string& texture_id);
    void ClearSpriteOverride(uint8 sprite_id);
    const char* GetSpriteOverride(uint8 sprite_id) const;

    // Draw a cached texture scaled/positioned into an ARGB8888 destination buffer.
    static void BlitTextureARGB(uint8* dst_pixels, int dst_pitch, int dst_w, int dst_h,
                                const Texture& tex, int x, int y, int w, int h,
                                bool flip_x = false, bool flip_y = false, uint8 opacity = 255,
                                int8 ppu_priority = -1, int render_scale = 1);

    // IRenderBackend overrides
    void UploadOAM(const uint8* oam_data, uint32 size) override;
    void DrawFrame() override;
    void SubmitSpriteOverlay(const SpriteDrawCmd& cmd) override;
    void FlushOverlays(uint8* dst_pixels, int dst_pitch,
                       int dst_w, int dst_h, int render_scale) override;

    static HybridRenderBackend& Instance();

private:
    void QueueAutomaticSpriteOverlays();
    void RegisterSpriteOverrideIfApplicable(const std::string& texture_id);

    static uint32 MakePlayerPoseKey(uint8 character, uint8 powerup, uint8 pose) {
        return (static_cast<uint32>(character & 1) << 16) |
               (static_cast<uint32>(powerup & 3) << 8) |
               static_cast<uint32>(pose);
    }

    static uint32 MakeCapeFrameKey(uint8 character, int variant, uint8 cape_image) {
        return (static_cast<uint32>(character & 1) << 16) |
               (static_cast<uint32>(variant & 0xF) << 8) |
               static_cast<uint32>(cape_image);
    }

    std::unordered_map<std::string, Texture> textures_;
    std::unordered_map<uint32, PlayerPoseFrame> player_poses_;
    std::unordered_map<uint32, CapeAnimFrame> cape_frames_;
    size_t player_override_count_ = 0;
    int current_layer_index_ = 0;
    std::vector<SpriteDrawCmd> pending_overlays_;
    std::array<std::string, 256> sprite_overrides_{};
    size_t sprite_override_count_ = 0;
    bool frame_hook_installed_ = false;
};
