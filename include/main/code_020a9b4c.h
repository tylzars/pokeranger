#pragma once

#include "types.h"
#include "main/code_020b20e8.h"

struct Unk020a9b4cB {
    /* 00 */ u32 *mUnk_00;
    /* 04 */ s32 mUnk_04;
};

struct Unk020a9b4cC : Unk020a9b4cB {
    /* 08 */ s32 mUnk_08;
};

struct Unk020a9b4cD : Unk020a9b4cB {
    /* 08 */ u32 *mUnk_08;
};

struct Unk020a9b4cE : Unk020a9b4cB {
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 pad_0c[0x8];
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
};

struct Unk020a9b4cF : Unk020a9b4cB {
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 pad_18[0x8];
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
};

struct Unk020a9b4cG {
    /* 00 */ u8 mUnk_00;
};

struct Unk020a9b4cA {
    /* 00 */ Unk020a9b4cB **mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

extern u32 data_020ef298[];
extern u32 data_020ef2a4[];
extern u32 data_020ef2a8[];
extern u32 data_020ef2b4[];
extern u32 data_020ef2c0[];
extern u32 data_020ef2cc[];
extern u32 data_020ef2d8[];
extern u32 data_020ef2e4[];
extern u32 data_020ef2f0[];
extern u32 data_020ef2fc[];
extern u32 data_020ef308[];
extern u32 data_020ef314[];
extern u32 data_020ef320[];
extern u32 data_020ef32c[];
extern u32 data_020ef338[];
extern u32 data_020ef344[];
extern u32 data_020ef49c[];
extern u32 data_020ef4c0[];
extern u32 data_020ef4e4[];

void func_020a9b4c(void *param_1, Unk020a9b4cA *b);
void func_020af244(Unk020a9b4cA *a, Unk020a9b4cB **b, Unk020a9b4cG c);
