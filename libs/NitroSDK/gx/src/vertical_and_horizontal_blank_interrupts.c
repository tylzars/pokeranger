#include "vertical_and_horizontal_blank_interrupts.h"

u32 GX_HBlankIntr(s32 enable) {
    u32 prevEnable;

    prevEnable = reg_GX_DISPSTAT & 0x10;
    if (enable != 0) {
        reg_GX_DISPSTAT |= 0x10;
    } else {
        reg_GX_DISPSTAT &= ~0x10;
    }
    return prevEnable;
}

u32 GX_VBlankIntr(BOOL enable) {
    u32 previous;

    previous = reg_GX_DISPSTAT & 0x8;
    if (enable != 0) {
        reg_GX_DISPSTAT |= 0x8;
    } else {
        reg_GX_DISPSTAT &= ~0x8;
    }
    return previous;
}
