#pragma once

#include "types.h"
#include "main/code_02061324.h"
#include "main/code_0205f2c4.h"

struct Unk0205f738 {
    /* 000 */ u8 pad_000[0x42];
    /* 042 */ u8 mUnk_42;
    /* 043 */ u8 mUnk_43;
    /* 044 */ u8 mUnk_44;
    /* 045 */ u8 mUnk_45;
    /* 046 */ u8 pad_046[0x2];
    /* 048 */ u8 mUnk_48;
    /* 049 */ u8 pad_049[0x7];
    /* 050 */ Unk0205f2c4B mUnk_50;
    /* 07c */ Unk0205f2c4C mUnk_7c;
    /* 0a8 */ Unk0205f2c4E mUnk_a8;
    /* 0e0 */ Unk0205f2c4D mUnk_e0;
    /* 118 */ Unk02061324 mUnk_118;
};

void func_0205f738(Unk0205f738 *a, int b, int c);
void func_0205f7b0(Unk0205f738 *a, s32 b);
void func_0205f7bc(Unk0205f738 *a, s32 b);
void func_0205f7d8(Unk0205f738 *a, s32 b);
void func_0205f7e0(Unk0205f738 *a, s32 b);
void func_0205f7fc(Unk0205f738 *a, s32 b, s32 c);
void func_0205f804(Unk0205f738 *a, s32 b);
