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

class UnkStruct_02046c30 {
public:
    UnkStruct_02046c30();
    ~UnkStruct_02046c30();

    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 mUnk_03;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 mUnk_06[7];
    /* 0d */ u8 pad_0d[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 mUnk_14;
    /* 15 */ u8 mUnk_15;
    /* 16 */ u8 mUnk_16;
    /* 17 */ u8 pad_17;
    /* 18 */ u8 mUnk_18[0x30];
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
    /* 5c */ Vec3 mUnk_5c;
    /* 68 */ Vec3 mUnk_68;
    /* 74 */ u8 pad_74[4];
    /* 78 */ s32 mUnk_78;
    /* 7c */ u8 pad_7c[0x10];
};

class UnkStruct_02045bc0 {
public:
    UnkStruct_02045bc0();
    virtual ~UnkStruct_02045bc0();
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

    /* 04 */ UnkStruct_02046e18 *mUnk_04;
    /* 08 */ UnkStruct_02046c30 mUnk_08[1];
};
