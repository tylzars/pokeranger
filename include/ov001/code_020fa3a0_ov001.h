#pragma once

#include "types.h"
#include "main/code_0201f150.h"

class UnkStruct_020fb6cc;

extern "C" void VBlankIntrWait();

extern u8 data_ov001_020feed8[];
extern s32 data_ov001_020feef4;
extern char data_ov001_020fede4[];
extern char data_ov001_020fedfc[];
extern char data_ov001_020fee14[];

void func_ov001_020facc4(s32 a, s16 b);

struct Unk020fab80B {
    /* 00 */ u8 mUnk_00;
};

struct Unk020fab80 {
    void func_ov001_020fabd4(s32 b, Unk020fab80B c);
    void func_ov001_020fab80(s32 b);
    Unk020fab80 *func_ov001_020fab58();

    /* 00 */ void *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

class UnkStruct_020fa568 {
public:
    virtual ~UnkStruct_020fa568();
    virtual s32 func_v2() = 0;
};

class State0 : public UnkStruct_020fa568 {
public:
    State0();
    virtual ~State0();
    virtual s32 func_v2();

    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

class State1 : public UnkStruct_020fa568 {
public:
    State1();
    virtual ~State1();
    virtual s32 func_v2();

    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

class State2 : public UnkStruct_020fa568 {
public:
    State2();
    virtual ~State2();
    virtual s32 func_v2();

    /* 04 */ u32 mUnk_04;
};

class ModeWarning : public Mode {
public:
    ModeWarning();
    virtual ~ModeWarning();
    virtual UnkStruct_0201e8d0B *func_v118();
    virtual void func_v119();

    /* 34 */ UnkStruct_020fb6cc *mUnk_34;
    /* 38 */ UnkStruct_020fa568 *mUnk_38;
};

class UnkStruct_020fad9cB {
public:
    virtual void func_v0();
    virtual void func_v1();
    virtual void func_v2(s32 a);
    virtual void func_v3();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v6();
    virtual void func_v7();
    virtual void func_v8(s32 a);
};

struct Unk020fb59cC {
    void func_ov001_020fe6b8(s32 b, s32 c, s32 d, s32 e);
    void func_ov001_020fe7d4(s32 b, s32 c, s32 d);
    Unk020fb59cC *func_ov001_020fe8b8(s32 b, const char *c, s32 d, s32 e, const char *f, s32 g);
    Unk020fb59cC *func_ov001_020fea0c(s32 b, const void *c, s32 d, s32 e, const void *f, s32 g);

    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
};

enum Unk020fd744 { Unk020fd744_0, Unk020fd744_1, Unk020fd744_2 };

static inline u32 func_ov001_020fd744_inline2(Unk020fd744 f, s32 y, s32 x, u32 p, u32 k) {
    return ((x << 23) | ((y << 20) | ((p >> 3) | (f << 26) | 0x40000000))) | k;
}

struct Unk020fad9cE {
    /* 00 */ void *mUnk_00;
    /* 04 */ Unk020fb59cC mUnk_04[21];
};

class Unk020fb6ccB {
public:
    Unk020fb6ccB();
    ~Unk020fb6ccB();
    void func_ov001_020fe050(s32 b, s32 c, s32 d, s32 e, s32 f);
    void func_ov001_020fe120(s32 b);

    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ Unk020fb59cC mUnk_08;
    /* 1c */ Unk020fb59cC mUnk_1c;
};

struct Unk020fad9c {
    /* 00 */ Unk020fb6ccB *mUnk_00;
    /* 04 */ Unk020fad9cE *mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mUnk_0f;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u32 mUnk_14;
    /* 18 */ u32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 20 */ UnkStruct_020fad9cB mUnk_20;
};

extern u8 data_ov001_020feafc[];
extern u8 data_ov001_020feb40[];
extern u8 data_ov001_020fef60[];
extern u8 data_ov001_020fef6c[];
extern u8 data_ov001_020fef84[];
extern u8 data_ov001_020fef90[];
extern char data_ov001_020fef94[];
extern char data_ov001_020fefa8[];
extern char data_ov001_020fefbc[];
extern char data_ov001_020fefd4[];
extern char data_ov001_020fefec[];
extern char data_ov001_020ff004[];
extern char data_ov001_020ff01c[];
extern char data_ov001_020ff034[];
extern char data_ov001_020ff04c[];
extern char data_ov001_020ff064[];
extern char data_ov001_020ff07c[];
extern char data_ov001_020ff094[];
extern char data_ov001_020ff0ac[];
extern char data_ov001_020ff0c4[];
extern char data_ov001_020ff0dc[];
extern char data_ov001_020ff0f4[];
extern char data_ov001_020ff10c[];
extern char data_ov001_020ff124[];
extern char data_ov001_020ff13c[];
extern char data_ov001_020ff154[];
extern char data_ov001_020ff16c[];
extern char data_ov001_020ff184[];
extern char data_ov001_020ff19c[];
extern char data_ov001_020ff1b4[];
extern char data_ov001_020ff1cc[];
extern char data_ov001_020ff1e4[];
extern char data_ov001_020ff1fc[];
extern char data_ov001_020ff214[];
extern char data_ov001_020ff22c[];
extern char data_ov001_020ff244[];
extern char data_ov001_020ff25c[];
extern char data_ov001_020ff274[];
extern char data_ov001_020ff28c[];
extern char data_ov001_020ff2a4[];
extern char data_ov001_020ff2bc[];
extern char data_ov001_020ff2d0[];
extern char data_ov001_020ff2e4[];
extern char data_ov001_020ff2f8[];
extern char data_ov001_020ff30c[];
extern char data_ov001_020ff320[];
extern char data_ov001_020ff334[];
extern char data_ov001_020ff34c[];
extern char data_ov001_020ff364[];
extern char data_ov001_020ff37c[];
extern char data_ov001_020ff394[];
extern char data_ov001_020ff3a8[];
extern char data_ov001_020ff3bc[];
extern char data_ov001_020ff3d0[];
extern char data_ov001_020ff3e4[];
extern char data_ov001_020ff3f8[];
extern char data_ov001_020ff40c[];
extern char data_ov001_020ff420[];
extern char data_ov001_020ff434[];
extern char data_ov001_020ff448[];
extern char data_ov001_020ff45c[];
extern char data_ov001_020ff474[];
extern char data_ov001_020ff48c[];
extern char data_ov001_020ff4a4[];
extern char data_ov001_020ff4bc[];
extern char data_ov001_020ff4dc[];
extern char data_ov001_020ff4fc[];
extern char data_ov001_020ff51c[];
extern char data_ov001_020ff53c[];
extern char data_ov001_020ff560[];
extern char data_ov001_020ff584[];
extern char data_ov001_020ff5a4[];
extern char data_ov001_020ff5c4[];
extern char data_ov001_020ff5d8[];
extern char data_ov001_020ff5ec[];
extern char data_ov001_020ff604[];

void func_ov001_020fad9c(Unk020fad9c *a);
void func_ov001_020fb59c(Unk020fad9cE *a);
