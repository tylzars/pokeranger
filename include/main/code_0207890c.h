#pragma once

#include "types.h"

struct Unk020295fc;

class Unk0207890cB {
public:
    virtual ~Unk0207890cB();
};

class UnkStruct_0207890c {
public:
    UnkStruct_0207890c();
    UnkStruct_0207890c(s16 a, s16 b);
    virtual ~UnkStruct_0207890c();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();

    void func_020785e4(s32 a, s32 b, s32 c);
    void func_020785fc(const u8 *a);
    void func_020786c4(s32 a, s32 b);
    void func_020786ec(s32 a, s32 b, s32 c, u8 d);
    void func_02078718();

    /* 04 */ Unk020295fc *mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ s16 mUnk_0e;
    /* 10 */ s16 mUnk_10;
    /* 12 */ s16 mUnk_12;
    /* 14 */ s16 mUnk_14;
    /* 16 */ s16 mUnk_16;
    /* 18 */ s16 mUnk_18;
    /* 1a */ s8 mUnk_1a;
};

struct Unk0207e554C {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s16 mUnk_0c;
};

struct Unk0207e554B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
};
