#pragma once

#include "types.h"
#include "main/code_0208cca4.h"

class UnkStruct_021073c4;

class CommuScrollBarCtrl : public UnkStruct_020eb828 {
public:
    CommuScrollBarCtrl(s32 a);
    ~CommuScrollBarCtrl();
    virtual void func_v0();
    virtual void func_v1(s32 a);
    virtual void func_v2(s32 a, s32 b);
    virtual void func_v3();
    virtual s32 func_v4(s32 a, s32 b);
    virtual s32 func_v5(u32 a, u32 b);

    /* 1c */ void *mUnk_1c;
    /* 20 */ UnkStruct_021073c4 *mUnk_20[4];
};
