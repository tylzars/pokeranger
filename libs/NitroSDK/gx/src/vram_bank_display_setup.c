#include "vram_bank_display_setup.h"
#include "code_020c1f28.h"
u16 gSavedDispMode;

void GX_DispOff(void) {
    u32 cnt = reg_GX_DISPCNT;

    gDispOn = 0;
    gSavedDispMode = (cnt & 0x30000) >> 16;
    reg_GX_DISPCNT = cnt & ~0x30000;
}
