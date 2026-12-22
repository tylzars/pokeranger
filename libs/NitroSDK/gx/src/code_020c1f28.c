#include "code_020c1f28.h"
#include "registers.h"
#include "vram_bank_display_setup.h"

u16 gDispOn = 1;
u32 GXi_DmaId = 3;
u16 gVramLockId;

void GX_DispOn(void) {
    u16 a;
    gDispOn = 1;
    a = gSavedDispMode;
    switch (a) {
        default:
            reg_GX_DISPCNT = reg_GX_DISPCNT & ~0x30000 | a << 16;
            break;

        case 0:
            reg_GX_DISPCNT |= 0x10000;
            break;
    }
}

void GX_SetGraphicsMode(u32 dispMode, u32 bgMode, u32 bg0As) {
    u16 f;
    u32 r;

    f = gDispOn;
    r = reg_GX_DISPCNT;
    gSavedDispMode = dispMode;
    if (f == 0) {
        dispMode = 0;
    }
    reg_GX_DISPCNT = (r & 0xfff0fff0) | (dispMode << 16) | bgMode | (bg0As << 3);
    if (gSavedDispMode == 0) {
        gDispOn = 0;
    }
}

// Sets the background mode of the sub screen (DISPCNT bits 0-2).
void GXS_SetGraphicsMode(u32 bgMode) {
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x7) | bgMode;
}

// Writes the master brightness register: 0 for no change, 0x4000 | brightness to brighten, 0x8000 | -brightness to
// darken.
void GXx_SetMasterBrightness_(vu16 *reg, s32 brightness) {
    if (brightness == 0) {
        *reg = 0;
        return;
    }
    if (brightness > 0) {
        *reg = brightness | 0x4000;
    } else {
        *reg = -brightness | 0x8000;
    }
}
