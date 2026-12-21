#pragma once

#include "types.h"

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
extern u8 data_ov001_020fef94[];
extern u8 data_ov001_020fefa8[];
extern u8 data_ov001_020fefbc[];
extern u8 data_ov001_020fefd4[];
extern u8 data_ov001_020fefec[];
extern u8 data_ov001_020ff004[];
extern u8 data_ov001_020ff01c[];
extern u8 data_ov001_020ff034[];
extern u8 data_ov001_020ff04c[];
extern u8 data_ov001_020ff064[];
extern u8 data_ov001_020ff07c[];
extern u8 data_ov001_020ff094[];
extern u8 data_ov001_020ff0ac[];
extern u8 data_ov001_020ff0c4[];
extern u8 data_ov001_020ff0dc[];
extern u8 data_ov001_020ff0f4[];
extern u8 data_ov001_020ff10c[];
extern u8 data_ov001_020ff124[];
extern u8 data_ov001_020ff13c[];
extern u8 data_ov001_020ff154[];
extern u8 data_ov001_020ff16c[];
extern u8 data_ov001_020ff184[];
extern u8 data_ov001_020ff19c[];
extern u8 data_ov001_020ff1b4[];
extern u8 data_ov001_020ff1cc[];
extern u8 data_ov001_020ff1e4[];
extern u8 data_ov001_020ff1fc[];
extern u8 data_ov001_020ff214[];
extern u8 data_ov001_020ff22c[];
extern u8 data_ov001_020ff244[];
extern u8 data_ov001_020ff25c[];
extern u8 data_ov001_020ff274[];
extern u8 data_ov001_020ff28c[];
extern u8 data_ov001_020ff2a4[];
extern u8 data_ov001_020ff2bc[];
extern u8 data_ov001_020ff2d0[];
extern u8 data_ov001_020ff2e4[];
extern u8 data_ov001_020ff2f8[];
extern u8 data_ov001_020ff30c[];
extern u8 data_ov001_020ff320[];
extern u8 data_ov001_020ff334[];
extern u8 data_ov001_020ff34c[];
extern u8 data_ov001_020ff364[];
extern u8 data_ov001_020ff37c[];
extern u8 data_ov001_020ff394[];
extern u8 data_ov001_020ff3a8[];
extern u8 data_ov001_020ff3bc[];
extern u8 data_ov001_020ff3d0[];
extern u8 data_ov001_020ff3e4[];
extern u8 data_ov001_020ff3f8[];
extern u8 data_ov001_020ff40c[];
extern u8 data_ov001_020ff420[];
extern u8 data_ov001_020ff434[];
extern u8 data_ov001_020ff448[];
extern u8 data_ov001_020ff45c[];
extern u8 data_ov001_020ff474[];
extern u8 data_ov001_020ff48c[];
extern u8 data_ov001_020ff4a4[];
extern u8 data_ov001_020ff4bc[];
extern u8 data_ov001_020ff4dc[];
extern u8 data_ov001_020ff4fc[];
extern u8 data_ov001_020ff51c[];
extern u8 data_ov001_020ff53c[];
extern u8 data_ov001_020ff560[];
extern u8 data_ov001_020ff584[];
extern u8 data_ov001_020ff5a4[];
extern u8 data_ov001_020ff5c4[];
extern u8 data_ov001_020ff5d8[];
extern u8 data_ov001_020ff5ec[];
extern u8 data_ov001_020ff604[];

void func_ov001_020fad9c(Unk020fad9c *a);
void func_ov001_020fb59c(Unk020fad9cE *a);
