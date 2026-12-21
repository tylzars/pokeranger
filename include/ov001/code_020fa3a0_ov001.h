#pragma once

#include "types.h"
#include "main/code_0201f150.h"

class UnkStruct_020fb6cc;

extern "C" void VBlankIntrWait();

extern u8 data_ov001_020feed8[];
extern s32 data_ov001_020feef4;
extern u8 data_ov001_020fede4[];
extern u8 data_ov001_020fedfc[];
extern u8 data_ov001_020fee14[];

void func_ov001_020facc4(s32 a, s16 b);
void func_ov001_020fac00(UnkStruct_020fb6cc *a);

struct Unk020fab80B {
    /* 00 */ u8 mUnk_00;
};

struct Unk020fab80 {
    /* 00 */ void *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

void func_ov001_020fabd4(Unk020fab80 *a, s32 b, Unk020fab80B c);
void func_ov001_020fab80(Unk020fab80 *a, s32 b);
Unk020fab80 *func_ov001_020fab58(Unk020fab80 *a);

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
