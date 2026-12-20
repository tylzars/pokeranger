#pragma once

#include "types.h"
#include "main/code_020b20e8.h"

class Unk020a9b4cB {
public:
    Unk020a9b4cB(s32 a) : mUnk_04(a) {}
    virtual s32 func_v0(u32 a, Vec3 *b) = 0;

    /* 04 */ s32 mUnk_04;
};

struct Unk020a9b4cG {
    /* 00 */ u8 mUnk_00;
};

struct Unk020a9b4cA {
    /* 00 */ Unk020a9b4cB **mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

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
extern u32 data_020ef4e4[];

void func_020a9b4c(void *param_1, Unk020a9b4cA *b);
