#pragma once

#include "types.h"
#include "main/code_020651f8.h"

struct Unk02003260A;

Unk02003260A *func_0200568c(Unk02003260A *a);

extern u8 data_020e434c[];
extern u8 data_020e44f0[];
extern u8 data_020e4508[];
extern u8 data_020e4530[];
extern u8 data_020e48fc[];
extern u8 data_020e4b90[];
extern u8 data_020e48ec[];

class UnkStruct_02064f60 {
public:
    UnkStruct_02064f60();
    UnkStruct_02064f60(u8 b, s32 c);
    virtual ~UnkStruct_02064f60();
    virtual void func_v2(UnkStruct_02064f60 *a);
    virtual s32 func_v3();
    virtual Vec3 *vfunc_4();
    virtual Vec3 *vfunc_5();
    virtual s32 vfunc_6();
    virtual s32 func_v7();

    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 mUnk_06;
    /* 07 */ u8 mUnk_07;
    /* 08 */ Unk020651f8 mUnk_08;
    /* 34 */ s32 mUnk_34;
    /* 38 */ UnkStruct_02064f60 *mUnk_38;
    /* 3c */ UnkStruct_02064f60 *mUnk_3c;
};
