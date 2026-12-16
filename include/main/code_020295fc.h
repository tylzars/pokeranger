#pragma once

#include "types.h"
#include "main/code_020020d4.h"

struct Unk020295fc {
    Unk020295fc(u16 a);
    Unk020295fc(Unk020295fc &a);
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0c();
    virtual void vfunc_10();
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ u32 mUnk_0c;
    /* 0x10 */ u32 mUnk_10;
    /* 0x14 */ u32 mUnk_14;
    /* 0x18 */ u32 mUnk_18;
    /* 0x1c */ s32 mUnk_1c;
    /* 0x20 */ s32 mUnk_20;
    /* 0x24 */ s32 mUnk_24;
    /* 0x28 */ u16 mUnk_28;
    /* 0x2a */ signed char mUnk_2a;
    /* 0x2b */ signed char mUnk_2b;
    /* 0x2c */ signed char mUnk_2c;
    /* 0x2d */ u8 mUnk_2d;
    /* 0x2e */ u8 mUnk_2e;
    /* 0x2f */ u8 pad_2f;
    /* 0x30 */ s32 mUnk_30;
    /* 0x34 */ Unk020020d4 mUnk_34;
    /* 0x44 */ Unk020295fc *mUnk_44;
    /* 0x48 */ Unk020295fc *mUnk_48;
};

void func_02029eb4(Unk020295fc *a);
void func_020295fc(Unk020295fc *a);
