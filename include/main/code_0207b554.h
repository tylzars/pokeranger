#pragma once

#include "types.h"
#include "main/unk_types.h"

struct Unk020ea5ccB {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
};

struct Unk020ea5c4 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 pad_05[0x3];
    /* 08 */ Unk020ea5ccB *mUnk_08;
    /* 0c */ u32 *mUnk_0c;
};

extern u8 data_020e8600[];
extern Unk020ea5c4 data_020ea5c4[];

struct Unk020ea5cc {
    /* 00 */ Unk020ea5ccB *mUnk_00;
    /* 04 */ u8 pad_04[0xc];
};

extern u8 data_020ea5c8[];
extern Unk020ea5cc data_020ea5cc[];

void func_0208e350(void *a, s32 b);
void func_0208e334(void *a, s32 b);
void func_0208e2c4(void *a, s32 b);
void func_0208e458(void *a);
void func_0208e1d4(void *a, s32 b, s32 c, s32 d, s32 e);
