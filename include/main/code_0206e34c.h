#pragma once

#include "types.h"
#include "main/code_020655e0.h"
#include "main/code_0206549c.h"
#include "main/code_020b20b0.h"
#include "main/code_02066774.h"
#include "main/code_02066e28.h"

extern u8 data_020e8494[];

struct Unk0206e45c {
    /* 00 */ Vec3 mUnk_00;
    /* 0c */ Vec3 mUnk_0c;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ u8 pad_2c[0x8];
    /* 34 */ Unk020655e0B *mUnk_34;
    /* 38 */ u8 pad_38[0x8];
    /* 40 */ void (*mUnk_40)(struct Unk02024a4c *, struct Unk020655e0 *);
    /* 44 */ u8 pad_44;
    /* 45 */ u8 mUnk_45;
    /* 46 */ u8 pad_46[0x2];
    /* 48 */ s32 mUnk_48;
};

class EffectControl : public EffectBase {
public:
    virtual ~EffectControl();
};

void func_0206e3f8(Unk020655e0B *a, Unk020655e0B **b);
void func_0206e430(Unk020655e0B *a, Unk020655e0B **b);
Unk0206e45c *func_0206e45c(Unk020655e0B *a);
void func_0206e48c(Unk0206a318B *a, Vec3 *b);
void func_0206e5b0(Vec3 *a, s32 b);
u8 func_0206e634(s32 a);
s16 func_0206e66c(Vec3 *a);
