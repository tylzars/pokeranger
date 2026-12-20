#pragma once

#include "types.h"
#include "main/code_020834ec.h"

class UnkStruct_0208339c;

s32 func_02081b3c(UnkStruct_0208339c *a, s32 b, s32 c);
void func_02081bc8(UnkStruct_0208339c *a, s32 b);
void func_02081c00(UnkStruct_0208339c *a);
void func_02081d50(UnkStruct_0208339c *a);
void func_02081e50(UnkStruct_0208339c *a);

extern u8 data_020eb310[];
extern u8 data_020eb328[];

class UnkStruct_02081964 : public UnkStruct_020837b4 {
public:
    UnkStruct_02081964(const Unk020737c8D &a, s32 b);
    virtual ~UnkStruct_02081964();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6(s32 a, s32 b, s32 c);
    virtual void func_v10(s32 a);
    virtual s32 func_v11(s32 a, s32 b, s32 c);
    virtual s32 func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual void func_v29();
    virtual void func_v30();
    virtual void func_v31();
    virtual void func_v32();
    virtual void func_v33();
    virtual void func_v34();

    /* 5fbe */ u8 pad_5fbe[0x2];
    /* 5fc0 */ void *mUnk_5fc0;
    /* 5fc4 */ void *mUnk_5fc4;
    /* 5fc8 */ Unk020295fc *mUnk_5fc8;
    /* 5fcc */ Unk020295fc *mUnk_5fcc[3];
    /* 5fd8 */ s32 mUnk_5fd8;
    /* 5fdc */ s32 mUnk_5fdc;
    /* 5fe0 */ s32 mUnk_5fe0;
    /* 5fe4 */ u8 mUnk_5fe4;
};
