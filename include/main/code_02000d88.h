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
    virtual s32 func_v9();
    virtual s32 func_v10();
    virtual s32 func_v11();
    virtual s32 func_v12();
    virtual u32 *func_v13(s32 a);
    virtual void func_v14(u32 *a);
    virtual void func_v15();

    /* 10 */ UnkStruct_02000dc8 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
};
