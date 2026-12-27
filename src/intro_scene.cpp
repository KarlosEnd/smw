#include "intro_scene.h"
#include "audio_manager.h"
#include "hybrid_render_backend.h"
#include "sdl_audio_backend.h"
#include <algorithm>
#include <cstdio>
#include <filesystem>

namespace fs = std::filesystem;

namespace {
    constexpr uint8 kIntroSfxChannel = 3;
    constexpr uint8 kIntroSfxId = 0xFE;
    constexpr int kFadeInFrames = 30;
    constexpr int kHoldFrames = 120;
    constexpr int kFadeOutFrames = 30;
    constexpr int kTotalFrames = kFadeInFrames + kHoldFrames + kFadeOutFrames;
    constexpr int kMinSkipFrame = 15;

    constexpr const char* kLogoPath = "mods/intro/gfx/logo.png";
    constexpr const char* kAudioPath = "mods/intro/audio/intro.wav";
    constexpr const char* kLogoTexId = "intro_logo";

    bool g_active = false;
    bool g_has_logo = false;
    bool g_has_audio = false;
    bool g_audio_played = false;
    int g_frame = 0;
}

bool IntroScene::Initialize() {
    g_active = false;
    g_has_logo = false;
    g_has_audio = false;
    g_audio_played = false;
    g_frame = 0;

    std::error_code ec;
    if (fs::exists(kLogoPath, ec)) {
        g_has_logo = HybridRenderBackend::Instance().LoadTexturePng(kLogoTexId, kLogoPath);
    }
    if (fs::exists(kAudioPath, ec)) {
        g_has_audio = SdlAudioBackend::Instance().LoadSfxWav(kIntroSfxChannel, kIntroSfxId, kAudioPath);
    }

    if (g_has_logo || g_has_audio) {
        g_active = true;
        printf("[IntroScene] Active (logo=%s, audio=%s) — press any button to skip.\n",
               g_has_logo ? kLogoPath : "none",
               g_has_audio ? kAudioPath : "none");
    }
    return g_active;
}

bool IntroScene::IsActive() {
    return g_active;
}

void IntroScene::Skip() {
    g_active = false;
}

void IntroScene::Update(uint32 inputs) {
    if (!g_active)
        return;

    if (!g_audio_played && g_has_audio) {
        g_audio_played = true;
        AudioManager::PlaySfx3(kIntroSfxId);
    }

    if (g_frame >= kMinSkipFrame && inputs != 0) {
        g_active = false;
        return;
    }

    ++g_frame;
    if (g_frame >= kTotalFrames) {
        g_active = false;
    }
}

void IntroScene::Render(uint8* dst_pixels, int dst_pitch, int dst_w, int dst_h) {
    if (!dst_pixels || dst_w <= 0 || dst_h <= 0)
        return;

    // Smooth dark blue-to-black vertical gradient backdrop.
    for (int y = 0; y < dst_h; ++y) {
        uint32 t = static_cast<uint32>(y * 28 / std::max(1, dst_h));
        uint32 r = 8 + t / 4;
        uint32 g = 12 + t / 2;
        uint32 b = 28 + t;
        uint32 color = 0xFF000000u | (r << 16) | (g << 8) | b;
        uint32* row = reinterpret_cast<uint32*>(dst_pixels + y * dst_pitch);
        std::fill_n(row, dst_w, color);
    }

    // Compute fade opacity (0..255).
    uint8 opacity = 255;
    if (g_frame < kFadeInFrames) {
        opacity = static_cast<uint8>(g_frame * 255 / kFadeInFrames);
    } else if (g_frame >= kFadeInFrames + kHoldFrames) {
        int rem = kTotalFrames - g_frame;
        opacity = static_cast<uint8>(std::max(0, rem * 255 / kFadeOutFrames));
    }

    const HybridRenderBackend::Texture* tex = HybridRenderBackend::Instance().FindTexture(kLogoTexId);
    if (!tex || tex->width <= 0 || tex->height <= 0)
        return;

    // Fit cleanly inside the viewport (keeping aspect ratio, max 85% width / 75% height).
    int max_w = (dst_w * 85) / 100;
    int max_h = (dst_h * 75) / 100;
    int draw_w = tex->width;
    int draw_h = tex->height;
    if (draw_w > max_w) {
        draw_h = (draw_h * max_w) / draw_w;
        draw_w = max_w;
    }
    if (draw_h > max_h) {
        draw_w = (draw_w * max_h) / draw_h;
        draw_h = max_h;
    }
    int draw_x = (dst_w - draw_w) / 2;
    int draw_y = (dst_h - draw_h) / 2;

    HybridRenderBackend::BlitTextureARGB(dst_pixels, dst_pitch, dst_w, dst_h,
                                         *tex, draw_x, draw_y, draw_w, draw_h,
                                         false, false, opacity);
}
