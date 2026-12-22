#pragma once

#include "types.h"
#include "main/code_020b7ac8.h"
#include "code_020c1718.h"
#include "code_020c1734.h"

extern "C" void VBlankIntrWait();
extern s16 data_020df688[];

void func_ov001_020facc4(s32 a, s16 b);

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

class Land2;

class Back2 {
public:
    Back2();
    virtual void func_v0(u32 a) = 0;
    void func_ov001_020fdd6c(s32 b);

    /* 04 */ Unk020fb59cC mUnk_04;
    /* 18 */ Unk020fb59cC mUnk_18;
    /* 2c */ Unk020fb59cC mUnk_2c;
    /* 40 */ Unk020fb59cC mUnk_40;
    /* 54 */ Unk020fb59cC mUnk_54;
    /* 68 */ Unk020fb59cC mUnk_68;
};

class Land2 : public Back2 {
public:
    Land2();
    virtual void func_v0(u32 b);
    void func_ov001_020fd744(s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
    void func_ov001_020fd84c(s32 b, s16 c, s16 d);

    /* 7c */ Unk020fb59cC mUnk_7c;
    /* 90 */ Unk020fb59cC mUnk_90;
    /* a4 */ Unk020fb59cC mUnk_a4;
    /* b8 */ Unk020fb59cC mUnk_b8;
    /* cc */ Unk020fb59cC mUnk_cc;
    /* e0 */ Unk020fb59cC mUnk_e0;
    /* f4 */ Unk020fb59cC mUnk_f4;
};

class Sea2 : public Back2 {
public:
    Sea2();
    virtual void func_v0(u32 b);
    void func_ov001_020fcf98(s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
    void func_ov001_020fd128(s32 b, s32 c, s32 d, s32 e);

    /* 7c */ Unk020fb59cC mUnk_7c;
    /* 90 */ Unk020fb59cC mUnk_90;
    /* a4 */ Unk020fb59cC mUnk_a4;
    /* b8 */ Unk020fb59cC mUnk_b8;
    /* cc */ Unk020fb59cC mUnk_cc;
    /* e0 */ Unk020fb59cC mUnk_e0;
};

class Forest2 : public Back2 {
public:
    Forest2();
    virtual void func_v0(u32 b);
    void func_ov001_020fb964(s16 b, s16 c, s32 d, s16 e, s32 f, u8 g);
    void func_ov001_020fba8c(s16 b, s16 c, s32 d, s32 e);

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
    void func_ov001_020fac00();
    void func_ov001_020fad9c();

    /* 00 */ Unk020fb6ccB *mUnk_00;
    /* 04 */ Back2 *mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mUnk_0f;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u32 mUnk_14;
    /* 18 */ u32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 20 */ UnkStruct_020b7ac8 mUnk_20;
};

void func_ov001_020fce5c(s32 a, s32 b, s32 c, s32 d, u32 e, s32 *f, s32 *g, s32 *h);

void func_ov001_020fd6c8(s32 a, s16 b, s16 c);
void func_ov001_020fda34(Land2 *a, Unk020fb59cC *b, s32 c, s32 d, s16 e);
void func_ov001_020fe460(Unk020fb59cC *a, s32 b, s16 c, s32 d, s16 e, s32 f, s32 g, s32 h, s32 i);
void func_ov001_020fe5ac(Unk020fb59cC *a, s32 b, s16 c, s32 d, s16 e, s32 f, s32 g, s32 h);

s16 func_ov001_020feabc(s32 a);
s16 func_ov001_020fead4(s32 a);
