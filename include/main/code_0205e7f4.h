#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020519cc.h"
#include "main/code_020b63a0.h"

struct Unk0205e7f4C {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
};

struct Unk0205e7f4B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 mUnk_19;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
};

struct Unk0205e7f4 {
    /* 00 */ UnkStruct_020519cc *mUnk_00;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u16 mUnk_06;
    /* 08 */ s32 mUnk_08;
    /* 0c */ Unk020b63a0 mUnk_0c;
    /* 18 */ s32 mUnk_18;
    /* 1c */ Unk0205e7f4B *mUnk_1c;
};

extern u8 data_020ddcf4[];
extern u8 data_020ddcfc[];

// Declared here until the code that defines it is added.
u8 func_0205e7ec(Unk0205e7f4 *a);

void func_0205e7f4(Unk0205e7f4 *a);
void func_0205e9fc(Unk0205e7f4 *a);
void func_0205eab0(Unk0205e7f4 *a);
void func_0205ebf0(Unk0205e7f4 *a);
Unk0205e7f4 *func_0205ed34(Unk0205e7f4 *a);
Unk0205e7f4 *func_0205ed54(Unk0205e7f4 *a, UnkStruct_020519cc *b);
