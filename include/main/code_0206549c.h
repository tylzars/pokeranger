#pragma once

#include "types.h"
#include "main/code_02003260.h"

// A placed ring-shaped area that characters, the capture line and other areas test against.
typedef struct Unk0206549c {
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
    /* 2c */ Unk02003260G mUnk_2c;
    /* 34 */ void *mUnk_34;
    /* 38 */ struct Unk0206549c *mUnk_38;
    /* 3c */ struct Unk0206549c *mUnk_3c;
    /* 40 */ void (*mUnk_40)(struct Unk0206549c *, struct Unk0206549c *);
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

Unk0206549c *func_0206549c(Unk0206549cB *list, s32 areaId);
void UnlinkHitArea(Unk0206549c *area, Unk0206549cB *list);
void LinkHitArea(Unk0206549c *area, Unk0206549cB *list);
