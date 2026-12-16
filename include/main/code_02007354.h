#pragma once

#include "types.h"
#include "main/unk_types.h"

struct Unk02007354 {
    Unk02007354();
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual s32 *vfunc_08();
    virtual void vfunc_0c();
    /* 0x04 */ Unk02007354 *mUnk_04;
    /* 0x08 */ Unk02007354 *mUnk_08;
    /* 0x0c */ u32 mUnk_0c;
    /* 0x10 */ u8 pad_10[0x10];
    /* 0x20 */ s32 mUnk_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ s32 mUnk_28;
    /* 0x2c */ signed char mUnk_2c;
};

void func_02007354(Unk02007354 *a);
