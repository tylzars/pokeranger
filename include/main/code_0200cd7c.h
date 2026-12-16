#pragma once

#include "types.h"
#include "main/code_02007bc4.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "main/code_020054e0.h"
#include "main/code_02010000.h"

class Unk0200cd7cA {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2(UnkStruct_02007bc4 *a);
    virtual s32 vfunc_3();
    virtual s32 vfunc_4();
    /* 0x04 */ u32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ u8 pad_10[0x19];
    /* 0x29 */ u8 mUnk_29;
    /* 0x2a */ u8 pad_2a[0x1];
    /* 0x2b */ u8 mUnk_2b;
    /* 0x2c */ u8 mUnk_2c;
    /* 0x2d */ u8 mUnk_2d;
    /* 0x2e */ u8 pad_2e[0x2];
    /* 0x30 */ Vec3 mUnk_30;
    /* 0x3c */ s32 mUnk_3c;
};

// Declared here until the code that defines them is added.
s32 func_020587c8(void *a, Vec3 *b);

void func_0200cd7c(UnkStruct_02007bc4 *a);
void func_0200cedc(UnkStruct_02007bc4 *a);
void func_0200d140(UnkStruct_02007bc4 *a);
