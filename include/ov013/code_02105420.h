#pragma once

#include "types.h"
#include "main/code_020b7ac8.h"

class Unk0208fc40;

extern void *data_ov013_02107400[];

class UnkStruct_02105420 {
public:
    UnkStruct_02105420(s32 a);
    ~UnkStruct_02105420();
    virtual void func_v0();
    virtual void func_v1(s32 a);
    virtual void func_v2(s32 a, s32 b);
    virtual void func_v3();
    virtual s32 func_v4(s32 a, s32 b);
    virtual s32 func_v5(s32 a, s32 b);

    /* 04 */ UnkStruct_020b7ac8 mUnk_04;
    /* 14 */ s8 mUnk_14;
    /* 15 */ s8 mUnk_15;
    /* 16 */ u8 mUnk_16;
    /* 17 */ u8 mUnk_17;
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 mUnk_19;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
    /* 1c */ void *mUnk_1c;
    /* 20 */ Unk0208fc40 *mUnk_20[4];
};
