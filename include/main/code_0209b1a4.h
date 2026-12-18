#pragma once

#include "types.h"
#include "main/code_0209b118.h"

struct Unk0209b1a4B {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
};

struct Unk0209b1a4 : public Unk0209b118B {
    /* 0x0c */ Unk0209b118B mUnk_0c;
    /* 0x18 */ void *mUnk_18;
    /* 0x1c */ Unk0209b1a4B **mUnk_1c;
    /* 0x20 */ void *mUnk_20;
    /* 0x24 */ s32 *mUnk_24;
    /* 0x28 */ s32 mUnk_28;
    /* 0x2c */ s32 mUnk_2c;
    /* 0x30 */ u8 pad_30[0x404];
    /* 0x434 */ s32 mUnk_434[8];
    /* 0x454 */ s32 mUnk_454;
    /* 0x458 */ s32 mUnk_458;
    /* 0x45c */ s32 mUnk_45c;
    /* 0x460 */ s32 mUnk_460;
    /* 0x464 */ s32 mUnk_464;
    /* 0x468 */ s16 mUnk_468;
    /* 0x46a */ u8 pad_46a[0x2];
};

void func_0209b1a4(void *a, Unk0209b118 *b, Unk0209b118 *c);
u32 func_0209b1b4(Unk0209b1a4 *a, s32 b);
u32 *func_0209b1c8(Unk0209b1a4 *a, s32 b);
