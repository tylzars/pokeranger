#pragma once

#include "types.h"
#include "main/code_02003260.h"

typedef struct Unk0206549c {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 pad_0c[0x18];
    /* 24 */ s32 mUnk_24;
    /* 28 */ u8 pad_28[0x4];
    /* 2c */ Unk02003260G mUnk_2c;
    /* 34 */ u8 pad_34[0x4];
    /* 38 */ struct Unk0206549c *mUnk_38;
    /* 3c */ struct Unk0206549c *mUnk_3c;
    /* 40 */ u8 pad_40[4];
    /* 44 */ u8 mUnk_44;
    /* 45 */ u8 mUnk_45;
    /* 46 */ u8 mUnk_46;
    /* 47 */ u8 pad_47;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
} Unk0206549c;

typedef struct Unk0206549cB {
    /* 00 */ Unk0206549c *mUnk_00;
} Unk0206549cB;

Unk0206549c *func_0206549c(Unk0206549cB *p, s32 q);
void func_020656c8(Unk0206549c *p, Unk0206549cB *q);
void func_02065700(Unk0206549c *p, Unk0206549cB *q);
