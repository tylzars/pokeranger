#pragma once

#include "types.h"
#include "main/code_020519cc.h"
#include "main/code_02065784.h"
#include "main/code_0206576c.h"

struct Unk020657c4B {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
};

struct Unk020657c4C {
    /* 00 */ u8 pad_00[0x7c];
    /* 7c */ s32 mUnk_7c;
    /* 80 */ s32 mUnk_80;
    /* 84 */ s32 mUnk_84;
};

extern Unk020657c4B *data_020e822c[];

void func_020657c4(Unk020519ccE *a);
void func_02065ac4(Unk020519ccE *a);
void func_0206323c(u8 *a, Vec3 *b);
void func_02063218(u8 *a);
