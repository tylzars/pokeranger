#pragma once

#include "types.h"
#include "main/code_02007558.h"

struct Unk02007010 {
    /* 0x00 */ u8 pad_00[0x4c];
    /* 0x4c */ s32 mUnk_4c;
    /* 0x50 */ s32 mUnk_50;
    /* 0x54 */ s32 mUnk_54;
    /* 0x58 */ u8 pad_58[0x30];
    /* 0x88 */ u16 mUnk_88;
    /* 0x8a */ u8 pad_8a[2];
    /* 0x8c */ Unk02007558 mUnk_8c;
};

void func_02007010(Unk02007010 *a);
void func_0200702c(Unk02007010 *a, Vec3 *b);
