#pragma once

#include "types.h"
#include "main/code_020b2624.h"
#include "main/code_02000ec0.h"

class UnkStruct_02000dd8 : public UnkStruct_02000ef0 {
public:
    UnkStruct_02000dd8(u32 *a, s32 b);
    virtual ~UnkStruct_02000dd8();
    virtual s32 func_020010bc();
    virtual s32 func_020010cc(u32 a);
    virtual s32 func_020010dc(u32 a);
    virtual s32 func_020010ec(u32 a);
    virtual s32 func_020010fc();
    virtual s32 func_02001104();
    virtual s32 func_0200110c();
    virtual s32 func_0200111c();
    virtual u32 *func_02001130(s32 a);
    virtual void func_02001164(u32 *a);
    virtual s32 func_02001174();

    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 mUnk_23;
    /* 24 */ Unk020b2624 mUnk_24;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};
