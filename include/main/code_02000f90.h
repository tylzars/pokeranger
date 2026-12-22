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

class UnkStruct_02000f90;
extern UnkStruct_02000f90 *data_020f1868;

class Unk02000f90A {
public:
    Unk02000f90A() {
        data_020f1868 = (UnkStruct_02000f90 *) this;
    }
};

class UnkStruct_02000f90 : public Unk02000f90A {
public:
    UnkStruct_02000f90();
    UnkStruct_02000f90(Unk02000b88B *a);
    static void operator delete(void *a) {
        ::operator delete(a);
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

class UnkStruct_0200103c;

struct Unk02001378B {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ s32 mUnk_04;
    /* 08 */ UnkStruct_0200103c *mUnk_08;
    /* 0c */ UnkStruct_0200103c *mUnk_0c;
};

class UnkStruct_0200103c {
public:
    UnkStruct_0200103c();
    virtual ~UnkStruct_0200103c();
    virtual s32 func_v2();
    virtual UnkStruct_0200103c *func_v3();
    virtual UnkStruct_0200103c *func_v4();
    virtual void func_v5(Unk02001378B *a);
    virtual void func_v6(Unk02001378B *a);
    virtual void func_v7(Unk02001378B *a);
    virtual void func_v8();

    /* 04 */ Unk02001378B *mUnk_04;
    /* 08 */ UnkStruct_0200103c *mUnk_08;
    /* 0c */ UnkStruct_0200103c *mUnk_0c;
};
