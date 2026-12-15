#pragma once

#include "types.h"

struct Unk0202a3f0 {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 mUnk_20;
    /* 0x24 */ s32 mUnk_24;
    /* 0x28 */ u8 pad_28[0x1c];
    /* 0x44 */ Unk0202a3f0 *mUnk_44;
    /* 0x48 */ Unk0202a3f0 *mUnk_48;
};

int func_0202a3f0(Unk0202a3f0 *a, Unk0202a3f0 *b);
int func_0202a428(Unk0202a3f0 *a, Unk0202a3f0 *b);
