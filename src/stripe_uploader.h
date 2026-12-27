#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for VRAM stripe image upload queue.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
struct StripeUploader_t {
    uint16& index() { return stripe_image_upload; }
    uint8* data() { return stripe_image_upload_data; }
};

extern StripeUploader_t stripe_uploader;
