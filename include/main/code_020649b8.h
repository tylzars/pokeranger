#pragma once

#include "types.h"

struct Unk020649b8B {
    /* 00 */ u8 pad_00[7];
    /* 07 */ u8 mUnk_07;
    /* 08 */ u8 pad_08[0x34];
    /* 3c */ Unk020649b8B *mUnk_3c;
};

struct Unk020649b8 {
    /* 00 */ Unk020649b8B *mUnk_00;
};

void func_020649b8();
s32 func_020649bc();
extern Unk020649b8 data_020f44b8;
void func_020649c4(Unk020649b8 *a);
