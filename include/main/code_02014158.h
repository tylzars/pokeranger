#pragma once

#include "types.h"
#include "main/code_02002760.h"

class Unk0200cd7cA;
class UnkStruct_02007bc4;

struct Unk020147b4A {
    /* 0x00 */ void *mUnk_00;
    /* 0x04 */ void *mUnk_04;
};

void func_0201417c(Unk0200cd7cA *a, UnkStruct_02007bc4 *b, s32 c, s32 d);
s32 func_020147b0();
Unk020147b4A *func_020147b4(Unk020147b4A *a);

class UnkStruct_020138ec : public UnkStruct_02002760 {
public:
    virtual ~UnkStruct_020138ec();
    virtual void func_v2(s32 a);
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual void func_v8();
    virtual void func_v9();

    /* 05 */ u8 pad_05[0x3];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 mUnk_19;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 pad_1d[0x3];
    /* 20 */ s32 mUnk_20;
    /* 24 */ u16 mUnk_24;
    /* 26 */ u16 mUnk_26;
};
