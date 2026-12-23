#pragma once

#include "types.h"

struct ModeBank {
    ModeBank();
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

void func_0201f114(ModeBank &a, s32 b);
void func_0201f0f4(ModeBank &a, s32 b);
void func_0201f0d4(ModeBank &a, s32 b);
void func_0201f0b4(ModeBank &a, s32 b);
void func_0201f094(ModeBank &a, s32 b);
void func_0201f074(ModeBank &a, s32 b);
void func_0201f054(ModeBank &a, s32 b);
void func_0201f034(ModeBank &a, s32 b);
