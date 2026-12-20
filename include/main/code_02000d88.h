#pragma once

#include "types.h"
#include "main/code_02000f90.h"

class UnkStruct_02000dc8 {
public:
    UnkStruct_02000dc8();
    virtual ~UnkStruct_02000dc8();
};

class UnkStruct_02000d88 : public UnkStruct_0200103c {
public:
    UnkStruct_02000d88();
    UnkStruct_02000d88(u32 *a, s32 b);
    virtual ~UnkStruct_02000d88();
    virtual s32 func_020010bc();
    virtual s32 func_020010cc(u32 a);
    virtual s32 func_020010dc(u32 a);
    virtual s32 func_020010ec(u32 a);
    virtual s32 func_020010fc();
    virtual s32 func_02001104();
    virtual s32 func_0200110c();

    /* 10 */ UnkStruct_02000dc8 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
};
