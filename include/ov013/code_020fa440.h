#pragma once

#include "types.h"
#include "ov015/code_02108400.h"

struct Unk0210922c;
class UnkStruct_021033d4;

void func_ov013_020fa440(UnkStruct_021033d4 *a);

struct Unk020fa500B {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ s32 mUnk_10;
    /* 14 */ u32 mUnk_14;
    /* 18 */ s32 mUnk_18;
};

struct Unk0210922c {
    /* 0x00 */ Unk0210a210B mUnk_00;
    /* 0x04 */ u16 *mUnk_04;
    /* 0x08 */ u16 *mUnk_08;
};

extern Unk0210922c data_ov013_0210702c;
extern u8 data_ov013_02107ea0[];
