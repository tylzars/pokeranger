#pragma once

#include "types.h"
#include "main/code_020b2c1c.h"
#include "main/code_02003260.h"

struct Unk02000b88B;

struct Unk020b0e6cB {
    /* 00 */ void *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

class UnkStruct_02000f90 {
public:
    UnkStruct_02000f90();
    UnkStruct_02000f90(Unk02000b88B *a);
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    virtual ~UnkStruct_02000f90();
    virtual void func_02000fe0();
    void func_020b0d20();

    /* 04 */ Unk020b0e6cB mUnk_04[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ Unk020f4fd8 mUnk_24;
    /* 34 */ s32 mUnk_34;
};

class UnkStruct_0200103c {
public:
    UnkStruct_0200103c();
    virtual ~UnkStruct_0200103c();
    virtual s32 func_0200108c();
    virtual s32 func_02001094();
    virtual s32 func_0200109c();
    virtual s32 func_020010a4();
    virtual s32 func_020010ac(s32 a);
    virtual void func_020010b4(s32 a);
    virtual void func_020010b8();

    /* 04 */ void *mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
};
