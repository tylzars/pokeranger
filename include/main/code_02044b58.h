#pragma once

#include "types.h"
#include "main/code_020346f0.h"

struct Unk02044b58D {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u8 pad_02[10];
};

struct Unk02044b58B {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u8 pad_02[0x6];
    /* 0x08 */ Unk02044b58D *mUnk_08;
};

struct Unk02044b58E {
    /* 0x00 */ void *mUnk_00;
    /* 0x04 */ void *mUnk_04;
    /* 0x08 */ u8 pad_08[0x20];
};

struct Unk02044b58 {
    /* 0x000 */ Unk02044b58B *mUnk_000;
    /* 0x004 */ UnkStruct_020346f0 *mUnk_004;
    /* 0x008 */ void *mUnk_008[10];
    /* 0x030 */ u8 mUnk_030[0x20];
    /* 0x050 */ u16 mUnk_050;
    /* 0x052 */ u16 mUnk_052;
    /* 0x054 */ s32 mUnk_054;
    /* 0x058 */ s32 mUnk_058;
    /* 0x05c */ s32 mUnk_05c;
    /* 0x060 */ u8 mUnk_060[0x5];
    /* 0x065 */ u8 mUnk_065;
    /* 0x066 */ u8 mUnk_066;
    /* 0x067 */ u8 pad_067[0x1ad];
    /* 0x214 */ Unk02044b58E mUnk_214[1];
};

void func_02044b58(Unk02044b58 *a, s32 b, s32 c, s32 d);
