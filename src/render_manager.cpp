#include "render_manager.h"
#include "variables.h"
#include "smw_rtl.h"
#include "snes/snes.h"
#include "snes/ppu.h"
#include "oam_buffer.h"
#include "pc_sprite_renderer.h"
#include <string.h>

namespace {
    IRenderBackend* g_active_backend = nullptr;
}

void RenderManager::SetBackend(IRenderBackend* backend) {
    g_active_backend = backend;
}

IRenderBackend* RenderManager::GetBackend() {
    return g_active_backend;
}

OamEnt* RenderManager::GetOamBuffer() {
    return oam_state.buf();
}

void RenderManager::UploadOAM() {
    if (g_active_backend) {
        g_active_backend->UploadOAM(g_ram + 0x200, kOamBufferSize);
        return;
    }
    memcpy(g_ppu->oam, g_ram + 0x200, kOamBufferSize);
    RtlPpuWrite(OAMADDH, 0x80);
    RtlPpuWrite(OAMADDL, oam_state.mirror_address_lo());
    PcSpriteRenderer::BuildDrawList(g_ppu->oam, g_ppu->highOam, oam_state.mirror_address_lo(), true);
}

void RenderManager::DrawFrame() {
    if (g_active_backend) {
        g_active_backend->DrawFrame();
        return;
    }
    SmwDrawPpuFrame();
}

void RenderManager::SubmitSpriteOverlay(const SpriteDrawCmd& cmd) {
    if (g_active_backend) {
        g_active_backend->SubmitSpriteOverlay(cmd);
    }
}

void RenderManager::FlushOverlays(uint8* dst_pixels, int dst_pitch,
                                  int dst_w, int dst_h, int render_scale) {
    if (g_active_backend) {
        g_active_backend->FlushOverlays(dst_pixels, dst_pitch, dst_w, dst_h, render_scale);
    }
}
