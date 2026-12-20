#pragma once

#include "types.h"

struct Unk020a7828D;
struct Unk020f4fbcD;
struct UnkStruct_020a7828;

s32 func_020a6d18(UnkStruct_020a7828 *a);
void func_020a71a4(UnkStruct_020a7828 *a, u16 b, u16 c, s32 d, s32 e, s32 f);
void func_020a7268(UnkStruct_020a7828 *a);
s32 func_020a7420(UnkStruct_020a7828 *a, u16 b, s32 c, Unk020a7828D *d, s32 e);

typedef struct Unk020f4fbcC {
    /* 0 */ Unk020f4fbcD *mUnk_00;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
} Unk020f4fbcC;

s32 func_020a74f0(UnkStruct_020a7828 *a, Unk020f4fbcC *b, Unk020a7828D *c, s32 d);
s32 func_020a7638(UnkStruct_020a7828 *a, Unk020f4fbcC *b, Unk020a7828D *c, s32 d);
void func_020a7714(UnkStruct_020a7828 *a);
void func_020a77a8(UnkStruct_020a7828 *a);

typedef struct Unk020f4fbcD {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u8 pad_04[0x2];
    /* 06 */ u16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
} Unk020f4fbcD;
