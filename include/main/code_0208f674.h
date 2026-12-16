#pragma once

#include "types.h"
#include "main/code_02029ab4.h"

struct Unk0208f674C {
    /* 0x00 */ void *mUnk_00;
};

struct Unk0208f674B {
    /* 0x00 */ u8 pad_00[0xc];
    /* 0x0c */ Unk0208f674C *mUnk_0c;
};

struct Unk0208f674 {
    /* 0x000 */ Unk0208f674B *mUnk_00;
    /* 0x004 */ u8 pad_004[0xc00];
    /* 0xc04 */ u8 mUnk_0c04[0x20];
    /* 0xc24 */ Unk02029ab4 mUnk_0c24;
    /* 0xc50 */ u8 pad_0c50[0x3d];
    /* 0xc8d */ u8 mUnk_0c8d;
    /* 0xc8e */ u8 pad_0c8e[0x33];
    /* 0xcc1 */ u8 mUnk_0cc1;
    /* 0xcc2 */ u8 pad_0cc2[2];
    /* 0xcc4 */ u32 mUnk_0cc4;
};

void func_0208f674(Unk0208f674 *a, u8 b);
