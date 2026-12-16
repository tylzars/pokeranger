#pragma once

#include "types.h"
#include "main/code_02003260.h"
#include "main/code_0206f4cc.h"

struct Unk02069c40 {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ Unk0206f9a0 *mUnk_04;
    /* 0x08 */ u8 pad_08[0x32];
    /* 0x3a */ u8 mUnk_3a;
    /* 0x3b */ u8 pad_3b[3];
    /* 0x3e */ u8 mUnk_3e;
};

extern Unk0206f4cc *data_020f471c;

int func_02069c40(void *a, u32 b, Unk02003260A *c, u8 d, Unk02069c40 *e);
