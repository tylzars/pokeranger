#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020655e0.h"
#include "main/code_02007010.h"

extern u8 data_020e6af4[];
extern u8 data_020e6b08[];

class UnkStruct_02047104 {
public:
    UnkStruct_02047104();
    ~UnkStruct_02047104();
    void func_02046ed8();

    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 mUnk_03;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08[0x30];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ Vec3 mUnk_4c;
    /* 58 */ Vec3 mUnk_58;
    /* 64 */ s32 mUnk_64;
    /* 68 */ u8 mUnk_68[0x2b8];
    /* 320 */ u8 mUnk_320[0x2b8];
};

class Unk02046ed8A {
public:
    virtual s32 vfunc_0();
};
