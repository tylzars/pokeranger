#pragma once

#include "types.h"

class UnkStruct_020b2760 {
public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0c();
    virtual void vfunc_10();
    virtual void vfunc_14(void *a);

    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ void *mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
};

extern void *data_020e4134[];
extern void *data_020e4094[];
extern u8 data_020e40f8[];

UnkStruct_020b2760 *func_020b2760(UnkStruct_020b2760 *a, u32 b, u32 c);
