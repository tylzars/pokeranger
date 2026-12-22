#include "main/code_0209ade8.h"

#pragma thumb off

u32 data_020edc08[11] = {0x5a50334a, 0x5a50344a, 0x5a50354a, 0x5a50364a, 0x5a50374a, 0x5a52334a,
                         0x5a52344a, 0x5a52354a, 0x5a52364a, 0x5a52374a, 0};

s32 func_0209aecc(void) {
    u32 i;
    u32 c;
    u32 a = GetAgbIdWord();
    u32 b = ((a & 0xff) << 24) | (((a >> 8) & 0xff) << 16) | (((a >> 16) & 0xff) << 8) | ((a >> 24) & 0xff);
    for (i = 0; i < (c = data_020edc08[i]); i++) {
        if (b == c) {
            return 1;
        }
    }
    return 0;
}

s32 func_0209ae80(void) {
    InitCartridge();
    if (IsAgbCartridgeExisting() == 0) {
        return 0;
    }
    if (GetAgbMakerCode() != 0x3130) {
        return 0;
    }
    return func_0209aecc() != 0 ? 1 : 0;
}

u32 func_0209ae50(void) {
    u32 a;
    if (func_0209ae80() == 0) {
        return 0;
    }
    ReadCartridge32(0x8100000, &a);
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
    c = CopyCartridge16(0x08100010, (u32) a, b) != 0 ? 1 : 0;
    if (CTRDG_IsExisting() == 0) {
        return 0;
    }
    return c;
}
