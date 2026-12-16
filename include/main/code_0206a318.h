#pragma once

#include "types.h"

typedef struct Unk0206a318B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u8 pad_02[0x32];
    /* 34 */ s16 mUnk_34;
    /* 36 */ s16 mUnk_36;
    /* 38 */ s16 mUnk_38;
    /* 3a */ u8 pad_3a[0x12];
    /* 4c */ s32 mUnk_4c;
    /* 50 */ u8 pad_50[0x10];
} Unk0206a318B;

typedef struct Unk0206a318 {
    /* 00 */ u8 pad_00[4];
    /* 04 */ Unk0206a318B *mUnk_04;
    /* 08 */ u8 pad_08[0x12];
    /* 1a */ u16 mUnk_1a;
} Unk0206a318;

typedef struct Unk0206a318C {
    /* 00 */ Unk0206a318B *mUnk_00;
    /* 04 */ s32 mUnk_04;
} Unk0206a318C;

extern s32 data_020e846c;

Unk0206a318B *func_0206a318(Unk0206a318 *p);
void func_0206ee10(Unk0206a318C *p, s32 q);
void func_0206f048(Unk0206a318C *p, Unk0206a318B *q);
