#pragma once

#include "types.h"
#include "main/code_02000d88.h"

s32 func_02000ec0();

class UnkStruct_02000ef0 : public UnkStruct_02000d88 {
public:
    UnkStruct_02000ef0(u32 *a, s32 b);
    virtual ~UnkStruct_02000ef0();

    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 mUnk_23;
};

inline UnkStruct_02000ef0::UnkStruct_02000ef0(u32 *a, s32 b) : UnkStruct_02000d88(a, b) {
    mUnk_20 = 4;
    mUnk_21 = 0;
    mUnk_22 = 1;
    mUnk_23 = 0;
}
