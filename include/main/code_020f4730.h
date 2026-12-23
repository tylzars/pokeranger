#pragma once

#include "types.h"
#include "main/code_020b62ac.h"

typedef struct Unk020f4730B {
    /* 00 */ signed char mUnk_00;
    /* 01 */ signed char mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 mUnk_03;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
} Unk020f4730B;

typedef struct Unk020f4730 {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 pad_01[0x3];
    /* 04 */ Unk020b63a0 mUnk_04[4];
    /* 34 */ Unk020f4730B mUnk_34[4];
    /* 84 */ void *mUnk_84[4];
    /* 94 */ struct Shadow *mUnk_94;
    /* 98 */ u8 mUnk_98[0xc];
} Unk020f4730;
extern Unk020f4730 *gShadowMgr;
