#pragma once

#include "types.h"
#include "main/unk_types.h"

class UnkStruct_020fa568 {
public:
    virtual ~UnkStruct_020fa568();
};

class UnkStruct_020fa974 : public UnkStruct_020fa568 {
public:
    virtual ~UnkStruct_020fa974();
    virtual s32 func_v2();

    /* 04 */ void *mUnk_04;
    /* 08 */ s32 mUnk_08;
};

class UnkStruct_020fa9a4 : public UnkStruct_020fa568 {
public:
    virtual ~UnkStruct_020fa9a4();
    virtual s32 func_v2();

    /* 04 */ void *mUnk_04;
    /* 08 */ s32 mUnk_08;
};

class UnkStruct_020fa9d4 : public UnkStruct_020fa568 {
public:
    virtual ~UnkStruct_020fa9d4();
    virtual s32 func_v2();

    /* 04 */ void *mUnk_04;
};

class UnkStruct_020fa57c : public UnkStruct_0201f360 {
public:
    UnkStruct_020fa57c();
    virtual ~UnkStruct_020fa57c();
    virtual UnkStruct_0201e8d0B * func_v118();
    virtual s32 func_v119(s32 a, s32 b, s32 c);

    /* 34 */ void *mUnk_34;
    /* 38 */ void *mUnk_38;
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
    /* 7c */ Unk020fb59cC mUnk_7c;
    /* 90 */ Unk020fb59cC mUnk_90;
    /* a4 */ Unk020fb59cC mUnk_a4;
    /* b8 */ Unk020fb59cC mUnk_b8;
    /* cc */ Unk020fb59cC mUnk_cc;
    /* e0 */ Unk020fb59cC mUnk_e0;
    /* f4 */ Unk020fb59cC mUnk_f4;
};
