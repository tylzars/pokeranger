#include "vram_bank_display_setup.h"

extern u16 gDispOn[2];
extern u16 gSavedDispMode;

void GX_DispOff(void) {
    u32 cnt = reg_GX_DISPCNT;

    gDispOn[0] = 0;
    gSavedDispMode = (cnt & 0x30000) >> 16;
    reg_GX_DISPCNT = cnt & ~0x30000;
}
