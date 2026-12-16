#pragma once

#include "types.h"

struct Unk02029ab4D {
    /* 0x00 */ s32 mUnk_00;
};

struct Unk02029ab4C {
    /* 0x00 */ Unk02029ab4D *mUnk_00;
};

struct Unk02029ab4B {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ Unk02029ab4C *mUnk_04;
};

struct Unk02029ab4 {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ Unk02029ab4C *mUnk_20;
    /* 0x24 */ Unk02029ab4B *mUnk_24;
    /* 0x28 */ u16 mUnk_28;
};

void func_02029ab4(Unk02029ab4 *a, void *b, u32 c);
void func_02029b14(Unk02029ab4 *a, void *b, u32 c);
void func_02029b74(Unk02029ab4 *a, void *b, u32 c);
void func_02029be8(Unk02029ab4 *a, void *b, u32 c);
