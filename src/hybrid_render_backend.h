#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include "render_manager.h"

// Hybrid rendering backend implementing IRenderBackend.
// - Keeps 100% legacy PPU/OAM rendering for all un-modded sprites and backgrounds.
// - Loads external PNG textures from "mods/gfx/" and "mods/*/gfx/" using stb_image.
// - Composites queued SpriteDrawCmd overlays directly into the ARGB8888 output buffer
//   (works with both SDL2 and OpenGL output methods).
class HybridRenderBackend : public IRenderBackend {
public:
    struct Texture {
        int width = 0;
        int height = 0;
        std::vector<uint32> argb; // ARGB8888 pixels (0xAARRGGBB)
    };

    HybridRenderBackend() = default;
    ~HybridRenderBackend() override = default;

    // Activate this backend on RenderManager and scan mods/ for PNG textures.
    void Initialize(const std::string& mods_root = "mods");

    // Load a PNG file and cache it under texture_id.
    bool LoadTexturePng(const std::string& texture_id, const std::string& path);

    // Scan mods/gfx/ and mods/*/gfx/ for *.png files (keyed by filename stem).
    size_t LoadTexturesFromModsDir(const std::string& mods_root = "mods");

    const Texture* FindTexture(const std::string& texture_id) const;
    void ClearTextures();

    // Draw a cached texture scaled/positioned into an ARGB8888 destination buffer.
    static void BlitTextureARGB(uint8* dst_pixels, int dst_pitch, int dst_w, int dst_h,
                                const Texture& tex, int x, int y, int w, int h,
                                bool flip_x = false, bool flip_y = false, uint8 opacity = 255);

    // Composite all queued SpriteDrawCmd overlays into dst_pixels and clear the queue.
    void FlushOverlays(uint8* dst_pixels, int dst_pitch, int dst_w, int dst_h);

    // IRenderBackend overrides
    void UploadOAM(const uint8* oam_data, uint32 size) override;
    void DrawFrame() override;
    void SubmitSpriteOverlay(const SpriteDrawCmd& cmd) override;

    static HybridRenderBackend& Instance();

private:
    std::unordered_map<std::string, Texture> textures_;
    std::vector<SpriteDrawCmd> pending_overlays_;
};
