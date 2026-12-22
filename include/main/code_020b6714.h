#pragma once

#include "types.h"
#include "main/code_020b6780.h"

struct Unk020b6714;
extern Unk020b6714 *data_020f5008;

typedef struct Unk020b6714 {
    Unk020b6714() {
        mUnk_00 = 0;
        mUnk_01 = 0;
        mUnk_04 = 0;
        mUnk_08 = 0;
        data_020f5008 = this;
    }

    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ Unk020b6780 mUnk_0c[0x200];
} Unk020b6714;

void func_020b6750(Unk020b6714 *a, s32 b);
void func_020b6714(Unk020b6714 *a, s32 b, s32 c);
void func_020b6618(Unk020b6714 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_020b6674(Unk020b6714 *a, s32 b, s32 c, s32 d, s32 e);
void func_020b66c8(Unk020b6714 *a, s32 b, s32 c, s32 d);
