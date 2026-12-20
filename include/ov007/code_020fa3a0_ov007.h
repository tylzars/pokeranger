#pragma once

#include "types.h"
#include "main/code_020075cc.h"
#include "main/code_020147d4.h"
#include "main/code_02064648.h"
#include "main/code_02007340.h"
#include "main/code_0209892c.h"
#include "main/code_02098ad4.h"
#include "main/code_0202c330.h"
#include "main/code_02048acc.h"
#include "main/code_02097f4c.h"
#include "main/code_02088c34.h"
#include "main/code_0207208c.h"
#include "main/code_0201f150.h"
#include "main/code_0202ad04.h"
#include "main/code_02066774.h"
#include "main/code_0208eebc.h"
#include "main/code_02097f74.h"
#include "main/code_020b7ac8.h"

extern Vec3 *data_ov007_020fb500[];
extern Vec4 data_ov007_020fb4d8;
extern u8 data_ov007_020fb5c4[];
extern u8 data_ov007_020fb5e8[];
extern u8 data_ov007_020fb7c8[];
extern u8 data_ov007_020fb7e4[];
extern char data_ov007_020fb7f8[];
extern char data_ov007_020fb810[];
extern char data_ov007_020fb82c[];

void func_ov007_020fafb4();

inline UnkStruct_0202b5b0::~UnkStruct_0202b5b0() {}

inline UnkStruct_0202b57c::~UnkStruct_0202b57c() {
    data_020f3988 = 0;
}

struct Unk02007340B {
    Unk02007340B() {
        func_02007340(mUnk_00);
    }

    /* 00 */ u32 mUnk_00[7];
};

struct Unk02097f4cB : public Unk02097f4c {
    Unk02097f4cB() {
        func_0209892c(this);
    }
};

struct Unk020f4754B : public Unk020f4754 {
    Unk020f4754B() {
        func_02098fac(this);
    }
    ~Unk020f4754B() {
        func_02098f18(this);
    }
};

class UnkStruct_020b4d5cB : public UnkStruct_020b4d5c {
public:
    virtual s32 func_v0();
    virtual void func_v1();
};

class UnkStruct_ov007_020fa3a0 : public UnkStruct_02066b4c {
public:
    UnkStruct_ov007_020fa3a0();
    virtual ~UnkStruct_ov007_020fa3a0();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v6();

    /* 2b6 */ u16 mUnk_2b6;
    /* 2b8 */ u16 mUnk_2b8;
    /* 2ba */ u8 mUnk_2ba;
};

class UnkStruct_020fb318 : public UnkStruct_ov007_020fa3a0 {
public:
    UnkStruct_020fb318(s32 b);
    virtual ~UnkStruct_020fb318();
    virtual void func_v4();
    virtual void func_v6();
    void func_020fafcc();
    void func_020fb00c();
    void func_020fb038();
    void func_020fb0c0(s32 b);
    void func_020fb1e4();

    /* 2bb */ u8 pad_2bb[0x1];
    /* 2bc */ Unk02007048B *mUnk_2bc;
    /* 2c0 */ Unk020075cc mUnk_2c0;
    /* 2d4 */ Vec3 mUnk_2d4;
    /* 2e0 */ s32 mUnk_2e0;
    /* 2e4 */ s32 mUnk_2e4;
    /* 2e8 */ s32 mUnk_2e8;
    /* 2ec */ u8 mUnk_2ec;
    /* 2ed */ u8 mUnk_2ed;
};

class UnkStruct_020fadf8 : public UnkStruct_0201f360 {
public:
    UnkStruct_020fadf8();
    virtual ~UnkStruct_020fadf8();
};

class UnkStruct_020fa8d4 : public UnkStruct_020fadf8 {
public:
    UnkStruct_020fa8d4();
    virtual ~UnkStruct_020fa8d4();
    virtual UnkStruct_0201e8d0B *func_v118();
    virtual void func_v119();
    s32 func_020fa3e8(s32 b, s32 c);

    /* 0034 */ UnkStruct_02064648 mUnk_0034;
    /* 003c */ UnkStruct_020b4d5cB mUnk_003c;
    /* 0080 */ Unk02007340B mUnk_0080;
    /* 009c */ UnkStruct_020b7ac8 mUnk_009c;
    /* 00ac */ Unk02014c24 mUnk_00ac;
    /* 3180 */ UnkStruct_0202b57c mUnk_3180;
    /* 31d0 */ Unk020f4fd0 mUnk_31d0;
    /* 31d4 */ Unk02097f4cB mUnk_31d4;
    /* 3200 */ UnkStruct_02097f74 mUnk_3200;
    /* 3230 */ Unk020f4754B mUnk_3230;
    /* 329c */ UnkStruct_0209a610 *mUnk_329c;
    /* 32a0 */ u8 mUnk_32a0[0x800];
    /* 3aa0 */ void *mUnk_3aa0;
    /* 3aa4 */ Unk0202c330 mUnk_3aa4;
    /* 3acc */ Unk02048accA mUnk_3acc;
    /* 90d4 */ UnkStruct_020fb318 mUnk_90d4;
    /* 93c4 */ UnkStruct_020fb318 mUnk_93c4;
    /* 96b4 */ UnkStruct_0208eebc mUnk_96b4;
    /* 9724 */ s32 mUnk_9724;
    /* 9728 */ u8 mUnk_9728;
};
