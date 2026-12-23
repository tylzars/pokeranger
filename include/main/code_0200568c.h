#pragma once

#include "types.h"
#include "main/code_020651f8.h"

struct Unk02003260A;

Unk02003260A *func_0200568c(Unk02003260A *a);

extern u8 data_020e434c[];
extern u8 data_020e44f0[];
extern u8 data_020e4508[];
extern u8 data_020e4530[];
extern u8 data_020e48fc[];
extern u8 data_020e4b90[];
extern u8 data_020e48ec[];

class CollCommon {
public:
    CollCommon();
    CollCommon(u8 b, s32 c);
    virtual ~CollCommon();
    virtual void func_v2(CollCommon *a);
    virtual s32 vfunc_3();
    virtual Vec3 *vfunc_4() = 0;
    virtual Vec3 *vfunc_5() = 0;
    virtual s32 vfunc_6();
    virtual s32 vfunc_7();

    /* 04 */ u8 mKindBits;
    /* 05 */ u8 mTargetMask;
    /* 06 */ u8 mUnk_06;
    /* 07 */ u8 mFlags;
    /* 08 */ CollisionShape mShape;
    /* 34 */ s32 mOwner;
    /* 38 */ CollCommon *mPrev;
    /* 3c */ CollCommon *mNext;
};
