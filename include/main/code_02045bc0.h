#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020346f0.h"
#include "main/code_02001af4.h"
#include "main/code_02074ad4.h"
#include "main/code_020194b0.h"

struct Unk02003260A;

struct Unk02045bc0B {
    /* 00 */ u8 pad_00[0x88];
    /* 88 */ s32 mUnk_88;
    /* 8c */ s32 mUnk_8c;
};

class UnkStruct_02045bc0 {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2(s32 a);
    virtual void vfunc_3();
    virtual void vfunc_4(s32 a);
    virtual void vfunc_5(s32 a);
    virtual void vfunc_6(s32 a, s32 b);
    virtual void vfunc_7(s32 a, Vec3 *b);
    virtual void vfunc_8(s32 a, Vec3 *b);
    virtual void vfunc_9(s32 a);
    virtual void vfunc_10(s32 a);
    virtual void vfunc_11(s32 a, s32 b);
    virtual s32 vfunc_12(s32 a, Unk020346f0D *b, Unk02003260A *c);
    virtual s32 vfunc_13(s32 a);
    virtual s32 vfunc_14(s32 a, Unk02003260A *b);

    void func_02045bc0(s32 a);

    /* 04 */ UnkStruct_02046b58 *mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 pad_09[0x1];
    /* 0a */ u8 mUnk_0a;
    /* 0b */ u8 pad_0b[0x85];
    /* 90 */ u8 mUnk_90;
};
