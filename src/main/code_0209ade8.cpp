#include "main/code_0209ade8.h"

#pragma thumb off

// non-matching: regs: the final orr at +0x34 writes r2, the loaded word at +0x54 is in r1, and the compares at +0x44
// and +0x58 use those (r1 and r2 in the other order); same size
s32 func_0209aecc(void) {
    u32 i;
    u32 a = func_020d26e0();
    u32 b = ((a & 0xff) << 24) | (((a >> 8) & 0xff) << 16) | (((a >> 16) & 0xff) << 8) | ((a >> 24) & 0xff);
    for (i = 0; i < data_020edc08[i]; i++) {
        if (b == data_020edc08[i]) {
            return 1;
        }
    }
    return 0;
}

s32 func_0209ae80(void) {
    func_020d2a24();
    if (func_020d2720() == 0) {
        return 0;
    }
    if (func_020d2690() != 0x3130) {
        return 0;
    }
    return func_0209aecc() != 0 ? 1 : 0;
}

u32 func_0209ae50(void) {
    u32 a;
    if (func_0209ae80() == 0) {
        return 0;
    }
    func_020d2224(0x8100000, &a);
    return a;
}

s32 func_0209ade8(u8 *a, s32 b) {
    s32 c;
    if (func_0209ae80() == 0) {
        return 0;
    }
    if (b == 0) {
        b = func_0209ae50();
    }
    c = func_020d2390(0x08100010, (u32) a, b) != 0 ? 1 : 0;
    if (CTRDG_IsExisting() == 0) {
        return 0;
    }
    return c;
}
