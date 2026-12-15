#pragma once

#include "types.h"

struct Unk0202c408D {
    /* 0x0 */ u8 pad_00[8];
    /* 0x8 */ u8 mUnk_08;
    /* 0x9 */ u8 mUnk_09;
};

struct Unk0202c408C {
    /* 0x00 */ u8 pad_00[0x2c];
    /* 0x2c */ Unk0202c408D *mUnk_2c;
};

struct Unk0202c408B {
    /* 0x0 */ Unk0202c408C *mUnk_00;
    /* 0x4 */ u32 mUnk_04;
};

struct Unk0202c408 {
    /* 0x0 */ Unk0202c408B *mUnk_00;
};

u32 func_0202c408(Unk0202c408 *a, s32 b);
