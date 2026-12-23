#pragma once

#include "types.h"

class Unk020519ccH;
class EffectControl;
struct Unk0206e77c;

s32 func_0206ca98(s32 a);
void func_0206c838(EffectControl *a, s32 b);
void func_0206c7d0(EffectControl *a);
void func_0206c6ec(EffectControl *a);
void func_0206c66c(EffectControl *a);
void func_0206c650(EffectControl *a);
void func_0206c58c(EffectControl *a);
void func_0206c508(EffectControl *a);
void func_0206c440(EffectControl *a, s32 b);
void func_0206c2fc(EffectControl *a, s32 b, s32 c);
void func_0206c2f0(Unk0206e77c *a);
void func_0206c054(Unk020519ccH *a);
void func_0206c018(Unk020519ccH *a);
void func_0206bfcc(Unk020519ccH *a, s32 b);
void func_0206bfb4(Unk020519ccH *a, s32 b);

typedef struct Unk020f46b8 {
    Unk020f46b8() {
        mUnk_50 = 0;
    }
    /* 00 */ u16 mUnk_00;
    /* 02 */ u8 pad_02[0x4e];
    /* 50 */ s32 mUnk_50;
} Unk020f46b8;

extern Unk020f46b8 data_020f46b8;
