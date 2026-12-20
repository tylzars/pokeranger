#pragma once

#include "types.h"
#include "main/code_020b7ac8.h"

struct Unk02058848A;

class UnkStruct_02002970 : public UnkStruct_020b7ac8 {
public:
    UnkStruct_02002970();
    virtual ~UnkStruct_02002970();
    virtual s32 func_v2(s32 a, ...);
    virtual s32 func_v3(s32 a, ...);
    virtual void func_v8(s32 a, ...);

    /* 10 */ Unk02058848A *mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ void *mUnk_18;
    /* 1c */ s32 mUnk_1c;
};
