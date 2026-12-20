#pragma once

#include "types.h"
#include "main/unk_types.h"

class UnkStruct_020fb6cc;
class Unk020fb6ccB;
class UnkStruct_020fb6ccC;

class UnkStruct_020fa568 {
public:
    virtual ~UnkStruct_020fa568();
    virtual s32 func_v2() = 0;
};

class UnkStruct_020fa974 : public UnkStruct_020fa568 {
public:
    UnkStruct_020fa974();
    virtual ~UnkStruct_020fa974();
    virtual s32 func_v2();

    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

class UnkStruct_020fa9a4 : public UnkStruct_020fa568 {
public:
    UnkStruct_020fa9a4();
    virtual ~UnkStruct_020fa9a4();
    virtual s32 func_v2();

    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

class UnkStruct_020fa9d4 : public UnkStruct_020fa568 {
public:
    UnkStruct_020fa9d4();
    virtual ~UnkStruct_020fa9d4();
    virtual s32 func_v2();

    /* 04 */ u32 mUnk_04;
};

class UnkStruct_020fa57c : public UnkStruct_0201f360 {
public:
    UnkStruct_020fa57c();
    virtual ~UnkStruct_020fa57c();
    virtual UnkStruct_0201e8d0B *func_v118();
    virtual void func_v119();

    /* 34 */ UnkStruct_020fb6cc *mUnk_34;
    /* 38 */ UnkStruct_020fa568 *mUnk_38;
};

struct Unk020fab80B {
    /* 00 */ u8 mUnk_00;
};

struct Unk020fab80 {
    /* 00 */ void *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

struct Unk020fb59cC {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
};

class Unk020fb6ccB {
public:
    Unk020fb6ccB();
    ~Unk020fb6ccB();

    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ Unk020fb59cC mUnk_08;
    /* 1c */ Unk020fb59cC mUnk_1c;
};

class UnkStruct_020fb59c {
public:
    UnkStruct_020fb59c();
    virtual void func_v0(s32 a);

    /* 04 */ Unk020fb59cC mUnk_04;
    /* 18 */ Unk020fb59cC mUnk_18;
    /* 2c */ Unk020fb59cC mUnk_2c;
    /* 40 */ Unk020fb59cC mUnk_40;
    /* 54 */ Unk020fb59cC mUnk_54;
    /* 68 */ Unk020fb59cC mUnk_68;
};

class UnkStruct_020fb6ccC : public UnkStruct_020fb59c {
public:
    UnkStruct_020fb6ccC();
    /* 7c */ Unk020fb59cC mUnk_7c;
    /* 90 */ Unk020fb59cC mUnk_90;
    /* a4 */ Unk020fb59cC mUnk_a4;
    /* b8 */ Unk020fb59cC mUnk_b8;
    /* cc */ Unk020fb59cC mUnk_cc;
    /* e0 */ Unk020fb59cC mUnk_e0;
    /* f4 */ Unk020fb59cC mUnk_f4;
    /* 108 */ Unk020fb59cC mUnk_108;
    /* 11c */ Unk020fb59cC mUnk_11c;
    /* 130 */ Unk020fb59cC mUnk_130;
    /* 144 */ Unk020fb59cC mUnk_144;
    /* 158 */ Unk020fb59cC mUnk_158;
    /* 16c */ Unk020fb59cC mUnk_16c;
    /* 180 */ Unk020fb59cC mUnk_180;
    /* 194 */ Unk020fb59cC mUnk_194;
};

class UnkStruct_020fb6cc {
public:
    UnkStruct_020fb6cc();
    ~UnkStruct_020fb6cc();

    /* 00 */ Unk020fb6ccB *mUnk_00;
    /* 04 */ UnkStruct_020fb6ccC *mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mUnk_0f;
    /* 10 */ u8 mUnk_10[0x4];
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 20 */ UnkStruct_020b7ac8 mUnk_20;
};
