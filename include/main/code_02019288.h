#pragma once

#include "types.h"

struct Unk020194b0;
struct Unk020f4fc8C;
struct Unk020f4fc8D;

void func_02019288(Unk020194b0 *a, s32 b);
void func_020192c0(Unk020194b0 *a, s32 b);
void func_020192f4(Unk020194b0 *a, s32 b);
void func_0201931c(Unk020194b0 *a);
s32 func_0201936c(Unk020194b0 *a, s32 b);
int func_020193c8(Unk020194b0 *a, s32 b);
int func_02019408(Unk020194b0 *a, s32 b);
void func_02019448(Unk020194b0 *a, s32 b);
void func_0201947c(Unk020194b0 *a, s32 b);

typedef struct Unk020f4fc8B {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ Unk020f4fc8D *mUnk_0c;
    /* 10 */ u8 pad_10[0x2];
    /* 12 */ u8 mUnk_12;
    /* 13 */ u8 mUnk_13;
    /* 14 */ u32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 pad_1c[0x4];
    /* 20 */ u16 mUnk_20;
    /* 22 */ u16 mUnk_22;
    /* 24 */ s32 mUnk_24;
    /* 28 */ u8 pad_28[0x4];
} Unk020f4fc8B;

typedef struct Unk020f4fc8 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ Unk020f4fc8C *mUnk_0c;
    /* 10 */ Unk020f4fc8B *mUnk_10;
} Unk020f4fc8;

extern Unk020f4fc8 *data_020f4fc8;
