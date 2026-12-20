#pragma once

#include "types.h"
#include "main/code_020834ec.h"

struct Unk02082178A {
    /* 00 */ s16 mUnk_00[7];
};

extern u8 data_020eb2a0[];
extern u8 data_020eb2b8[];
extern u8 data_020eb158[];
extern u8 data_020eb300[];
extern u8 data_020eb2d8[];
extern u8 data_020eb2f0[];

class UnkStruct_0208339c : public UnkStruct_020837b4 {
public:
    UnkStruct_0208339c(const Unk020737c8D &a, s32 b, s32 c);
    virtual ~UnkStruct_0208339c();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6(s32 a, s32 b, s32 c);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10(s32 a);
    virtual s32 func_v11(s32 a, s32 b, s32 c);
    virtual void func_v20(s32 a, s32 b);
    virtual s32 func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual void func_v29();
    virtual void func_v30();
    virtual void func_v31();
    virtual void func_v32();

    /* 5fbe */ u8 pad_5fbe[0x2];
    /* 5fc0 */ void *mUnk_5fc0;
    /* 5fc4 */ void *mUnk_5fc4;
    /* 5fc8 */ Unk020295fc *mUnk_5fc8[5];
    /* 5fdc */ Unk020295fc *mUnk_5fdc[3];
    /* 5fe8 */ s32 mUnk_5fe8;
    /* 5fec */ s32 mUnk_5fec;
    /* 5ff0 */ UnkStruct_0208eebc mUnk_5ff0;
    /* 6060 */ UnkStruct_0208eebc mUnk_6060;
    /* 60d0 */ s32 mUnk_60d0;
    /* 60d4 */ s32 mUnk_60d4;
    /* 60d8 */ s32 mUnk_60d8;
    /* 60dc */ s32 mUnk_60dc;
    /* 60e0 */ s32 mUnk_60e0;
    /* 60e4 */ s32 mUnk_60e4;
    /* 60e8 */ s32 mUnk_60e8;
    /* 60ec */ u8 mUnk_60ec;
    /* 60ed */ u8 mUnk_60ed;
};
