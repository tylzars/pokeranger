#include "display_mode_and_brightness.h"
#include "registers.h"

u16 gSavedDispMode;

void GX_DispOff(void) {
    u32 cnt = reg_GX_DISPCNT;

    gDispOn = 0;
    gSavedDispMode = (cnt & 0x30000) >> 16;
    reg_GX_DISPCNT = cnt & ~0x30000;
}

u16 gDispOn = 1;
u32 GXi_DmaId = 3;
u16 gVramLockId;

void GX_DispOn(void) {
    u16 dispMode;
    gDispOn = 1;
    dispMode = gSavedDispMode;
    switch (dispMode) {
        default:
            reg_GX_DISPCNT = reg_GX_DISPCNT & ~0x30000 | dispMode << 16;
            break;

        case 0:
            reg_GX_DISPCNT |= 0x10000;
            break;
    }
}

void GX_SetGraphicsMode(u32 dispMode, u32 bgMode, u32 bg0As) {
    u16 dispOn;
    u32 dispCnt;

    dispOn = gDispOn;
    dispCnt = reg_GX_DISPCNT;
    gSavedDispMode = dispMode;
    if (dispOn == 0) {
        dispMode = 0;
    }
    reg_GX_DISPCNT = (dispCnt & 0xfff0fff0) | (dispMode << 16) | bgMode | (bg0As << 3);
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
