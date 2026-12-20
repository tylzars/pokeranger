#pragma once

#include "types.h"
#include "main/code_02002760.h"
#include "main/code_02046e3c.h"

struct Unk02003260A;

extern u8 data_020dc6d4[];
extern u8 data_020e45c4[];
extern u8 data_020e4768[];
extern u8 data_020e4780[];
extern u8 data_020e47a8[];

u8 *func_02005c60();
Unk02003260A *func_02005d08(Unk02003260A *a);
s32 func_02005d58();
void func_02005d9c();
s32 func_02005da0();
s32 func_02005da4();
s32 func_02005da8();
void func_02005db0();
s32 func_02005db4();
s32 func_02005db8();
s32 func_02005dbc();
void func_02005dc0();
s32 func_02005dc4();
s32 func_02005dc8();
void func_02005dcc();
void func_02005dd0();

class UnkStruct_02005d5c {
public:
    UnkStruct_02005d5c();
    virtual ~UnkStruct_02005d5c();

    /* 04 */ s32 mUnk_04;
};

class UnkStruct_02003c88 : public UnkStruct_02002760 {
public:
    virtual ~UnkStruct_02003c88();
    virtual void func_v2();
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual void func_v8();
    virtual void func_v9();
};

class UnkStruct_02005c68 : public UnkStruct_02046e18 {
public:
    UnkStruct_02005c68();
    virtual ~UnkStruct_02005c68();
    virtual void func_v2(s32 a);
    virtual s32 func_v3();

    /* 28 */ s32 mUnk_28;
};

class UnkStruct_02005c98 : public UnkStruct_02002760 {
public:
    virtual ~UnkStruct_02005c98();
    virtual void func_v2();
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual void func_v8();
    virtual void func_v9();
};

class UnkStruct_02005cd0 : public UnkStruct_02002760 {
public:
    virtual ~UnkStruct_02005cd0();
    virtual void func_v2();
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual void func_v8();
    virtual void func_v9();
};
