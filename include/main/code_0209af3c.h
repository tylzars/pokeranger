#pragma once

#include "types.h"
#include "main/code_0209b054.h"

typedef struct Unk020f475c {
    /* 000 */ s32 mUnk_000;
    /* 004 */ u8 pad_004[0x4];
    /* 008 */ s32 mUnk_008;
    /* 00c */ u8 pad_00c[0x20];
    /* 02c */ s32 mUnk_02c;
    /* 030 */ Unk0209b054B mUnk_030[0x80];
    /* 430 */ s32 mUnk_430;
    /* 434 */ u8 pad_434[0x20];
    /* 454 */ s32 mUnk_454;
    /* 458 */ s32 mUnk_458;
    /* 45c */ s32 mUnk_45c;
    /* 460 */ s32 mUnk_460;
    /* 464 */ s32 mUnk_464;
    /* 468 */ s16 mUnk_468;
    /* 46a */ u8 mUnk_46a[0x2];
    /* 46c */ s32 mUnk_46c;
} Unk020f475c;

void func_0209af3c(Unk020f475c *a);
void func_0209af58(Unk020f475c *a);
s32 func_0209af74(Unk020f475c *a, Vec3 b, s32 c, s32 d, s32 e, s32 f);
s32 func_0209b00c(Unk020f475c *a, s32 b, s32 c, s32 d, s32 e);
