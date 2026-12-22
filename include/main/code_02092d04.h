#pragma once

#include "types.h"
#include "main/code_02090a0c.h"
#include "main/code_02095940.h"
#include "main/code_020075cc.h"
#include "main/code_02003260G.h"
#include "main/code_02058450.h"
#include "main/code_02002398.h"
#include "main/code_0209b0fc.h"

struct Unk02005450B;
struct Billboard;
struct Unk02007048B;
class Unk02040018E;
struct Unk02044bd4;
struct Unk0204fc00B;
struct Unk0206549c;
struct Unk0206a318B;
struct Unk020f4734B;

struct Yakumono;
struct Unk02040018R;

struct Unk02092d04J {
    /* 00 */ const void *mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mUnk_0f;
    /* 10 */ u8 pad_10;
    /* 11 */ signed char mUnk_11;
    /* 12 */ signed char mUnk_12;
    /* 13 */ u8 mUnk_13;
    /* 14 */ signed char mUnk_14;
    /* 15 */ signed char mUnk_15;
    /* 16 */ u8 mUnk_16;
    /* 17 */ u8 mUnk_17;
    /* 18 */ u8 pad_18;
    /* 19 */ u8 mUnk_19;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 mUnk_1d;
    /* 1e */ u8 mUnk_1e;
};

struct Unk02092d04L {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 mUnk_18;
    /* 19 */ signed char mUnk_19;
    /* 1a */ signed char mUnk_1a;
    /* 1b */ signed char mUnk_1b;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 pad_1d[2];
    /* 1f */ u8 mUnk_1f;
    /* 20 */ u8 pad_20[0x4];
    /* 24 */ s32 mUnk_24;
};

struct Unk02092d04I {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ Unk02092d04J *mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 mUnk_14;
    /* 15 */ u8 mUnk_15;
    /* 16 */ s16 mUnk_16;
    /* 18 */ s16 mUnk_18;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
    /* 1c */ u32 *mUnk_1c;
    /* 20 */ u8 pad_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 mUnk_23;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ u8 pad_2c[2];
    /* 2e */ s16 mUnk_2e;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34;
    /* 36 */ u16 mUnk_36;
    /* 38 */ Unk02092d04L mUnk_38[4];
};

struct Unk02092d04N {
    /* 00 */ Unk02092d04I *mUnk_00;
    /* 04 */ s32 mUnk_04;
};

struct Unk02092d04K {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s16 mUnk_08;
};

struct Unk02092d04M {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 mUnk_0a;
    /* 0b */ u8 mUnk_0b;
    /* 0c */ u8 pad_0c[0x10];
};

struct Unk02092d04R {
    /* 00 */ s32 mUnk_00;
};

struct Unk02092d04Q {
    /* 00 */ u8 pad_00[0x65];
    /* 65 */ u8 mUnk_65;
};

struct Unk02092d04C {
    Unk02092d04C() {
        mUnk_00 = 0;
        mUnk_04 = 0;
    }

    /* 00 */ Unk0206a318B *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

struct Unk02092d04D : public Unk020075cc {
    Unk02092d04D() {
        func_020075fc(this);
    }
    ~Unk02092d04D() {}
};

struct Unk02092d04B {
    Unk02092d04B();

    /* 00 */ Unk02095940 mUnk_00[2];
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 pad_19[3];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ signed char mUnk_20;
    /* 21 */ u8 pad_21[3];
    /* 24 */ Unk02092d04C mUnk_24[3];
    /* 48 */ s16 mUnk_48;
    /* 4a */ s16 mUnk_4a;
    /* 4c */ s16 mUnk_4c;
    /* 4e */ s16 mUnk_4e;
    /* 50 */ s16 mUnk_50;
    /* 52 */ u8 pad_52[2];
    /* 54 */ Unk02092d04D mUnk_54;
    /* 68 */ Unk02092d04D mUnk_68;
    /* 7c */ u8 mUnk_7c;
    /* 7d */ u8 mUnk_7d;
    /* 7e */ u8 mUnk_7e;
    /* 7f */ u8 pad_7f;
    /* 80 */ s16 mUnk_80;
    /* 82 */ s16 mUnk_82;
    /* 84 */ s32 mUnk_84;
    /* 88 */ s16 mUnk_88;
    /* 8a */ s16 mUnk_8a;
    /* 8c */ s16 mUnk_8c;
    /* 8e */ s16 mUnk_8e;
    /* 90 */ s16 mUnk_90;
    /* 92 */ s16 mUnk_92;
    /* 94 */ s16 mUnk_94;
    /* 96 */ u8 pad_96[2];
};

struct Unk02092d04F {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ Unk02003260G mUnk_0c;
};

struct Unk02092d04E {
    Unk02092d04E() {}
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    union {
        /* 04 */ u8 pad_04[0x2];
        /* 04 */ s16 mUnk_04;
    };
    /* 06 */ s16 mUnk_06;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ u16 mUnk_24;
    /* 26 */ u8 mUnk_26;
    /* 27 */ u8 mUnk_27;
    /* 28 */ u8 mUnk_28;
    /* 29 */ u8 mUnk_29;
    /* 2a */ u8 mUnk_2a;
    /* 2b */ u8 mUnk_2b;
    /* 2c */ u8 mUnk_2c;
    /* 2d */ u8 mUnk_2d;
    /* 2e */ u8 mUnk_2e;
    /* 2f */ u8 mUnk_2f;
    /* 30 */ Unk02092d04F mUnk_30[8];
};

// A map object that Pokemon moves can act on; its data comes from the yakumonolist and yakumono tables.
struct Yakumono : public Character {
    Yakumono(Unk02040018R *b, Unk02040018E *c);
    virtual ~Yakumono();
    virtual s32 func_02002290();
    virtual s32 func_02002294();
    virtual s32 func_020022a4();
    virtual s32 func_020022bc();
    virtual s32 func_020022cc();
    virtual s32 func_020022d0();
    virtual s32 func_020022e4();
    virtual s32 func_020022f0();
    virtual s32 func_02003e88(s32 a);
    virtual s32 func_02002314();
    virtual s32 func_02002318();
    virtual s32 func_0200231c();
    virtual s32 func_02002324(s32 a, u32 b, s32 c);
    virtual s32 func_02002328(s32 a, s32 b, s32 c);
    virtual s32 func_0200233c(s32 a);
    virtual s32 func_020043f4(Vec3 *a, s32 b);
    virtual Vec3 func_02002354(s32 a);
    virtual Vec3 func_02002374(s32 a);
    virtual s32 func_02002394();
    virtual Vec3 func_02002398();
    virtual void func_020023b8();
    virtual void func_020023f4(s32 a);
    virtual Unk02005450B **func_020023fc();
    virtual s32 func_02003d78();
    virtual s32 func_0200240c();
    virtual void func_02002430();
    virtual void func_020045d4();
    virtual void func_0200455c();
    virtual void vfunc_0c();
    virtual s32 func_v70(s32 a, s32 b);
    virtual Vec3 func_02002434();
    virtual void func_v2(CollCommon *a);
    virtual void func_020024ac(Unk0206549c *a);
    virtual Vec3 func_02002504(s32 a);
    virtual void vfunc_14();

    /* 480 */ Yakumono **mUnk_480;
    /* 484 */ Yakumono *mUnk_484;
    /* 488 */ Yakumono *mUnk_488;
    /* 48c */ s32 mUnk_48c;
    /* 490 */ Unk020f4734B *mUnk_490;
    /* 494 */ Unk02092d04I *mUnk_494;
    /* 498 */ Unk02092d04J *mUnk_498;
    /* 49c */ Unk02090a0c mUnk_49c;
    /* 4d0 */ MapFgmHandle mUnk_4d0;
    /* 4f0 */ u8 mUnk_4f0;
    /* 4f1 */ u8 mUnk_4f1;
    /* 4f2 */ u8 mUnk_4f2;
    /* 4f3 */ u8 mUnk_4f3;
    /* 4f4 */ u8 mUnk_4f4;
    /* 4f5 */ u8 pad_4f5[0x3];
    /* 4f8 */ Unk02044bd4 *mUnk_4f8;
    /* 4fc */ s32 mUnk_4fc;
    /* 500 */ s32 mUnk_500;
    /* 504 */ s32 mUnk_504;
    /* 508 */ u32 mUnk_508;
    /* 50c */ s32 mUnk_50c;
    /* 510 */ Unk02092d04K *mUnk_510;
    /* 514 */ s16 mUnk_514;
    /* 516 */ s16 mUnk_516;
    /* 518 */ u16 mUnk_518;
    /* 51a */ s16 mUnk_51a;
    /* 51c */ Unk02092d04L *mUnk_51c;
    /* 520 */ Unk02092d04B mUnk_520;
    /* 5b8 */ s32 mUnk_5b8;
    /* 5bc */ s32 mUnk_5bc;
    /* 5c0 */ Billboard *mUnk_5c0;
    /* 5c4 */ s32 mUnk_5c4[3];
    /* 5d0 */ u16 mUnk_5d0;
    /* 5d2 */ u8 pad_5d2[0x12];
    /* 5e4 */ Unk02092d04M mUnk_5e4[3];
    /* 638 */ u8 pad_638[0xc];
    /* 644 */ Unk0204fc00B *mUnk_644;
    /* 648 */ Unk02058450D mUnk_648;
    /* 650 */ Unk02007048B *mUnk_650[19];
    /* 69c */ s32 mUnk_69c;
    /* 6a0 */ Unk02007048B *mUnk_6a0[19];
};

void func_020452a0(Unk02044bd4 *chain);
