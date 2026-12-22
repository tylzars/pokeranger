#pragma once

#include "types.h"
#include "main/code_02053f40.h"
#include "main/code_02066774.h"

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
    /* 08 */ HSN::CameraStd mUnk_08;
    /* 4c */ Vec3 mUnk_4c;
    /* 58 */ Vec3 mUnk_58;
    /* 64 */ s32 mUnk_64;
    /* 68 */ EffectBase mUnk_68;
    /* 320 */ EffectBase mUnk_320;
};

class Unk02046ed8A {
public:
    virtual s32 vfunc_0();
};
