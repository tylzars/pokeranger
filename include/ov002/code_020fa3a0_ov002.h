#pragma once

#include "types.h"
#include "main/code_02003260G.h"
#include "main/code_02046e3c.h"
#include "main/code_02053f40.h"
#include "main/code_02096248.h"
#include "main/code_020b7ac8.h"

struct Unk02003260A;
struct Billboard;
class UnkStruct_020b2690;

struct Unk020fb90c;
class UnkStruct_0204774c;
class Map;

// Declared here until the code that defines them is added.
s32 func_ov002_02106d04(Unk020fb90c *a, s32 b);

extern char data_ov002_0210c884[];
extern char data_ov002_0210c894[];
extern char data_ov002_0210c870[];
extern char data_ov002_0210c550[];

struct Unk020fae10F {
    /* 00 */ const u8 *mUnk_00[3];
};

extern Unk020fae10F data_ov002_0210c4e4;

class UnkStruct_020fa8f8 : public TPTarget {
public:
    UnkStruct_020fa8f8();
    virtual ~UnkStruct_020fa8f8();
    virtual s32 func_v4(s32 a, s32 b);
    virtual s32 func_v70(s32 a, s32 b);
};

struct Unk0210b9d8D {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ UnkStruct_020b2690 *mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
};

class UnkStruct_020fb560 : public Unk02003260G {
public:
    void func_ov002_020fb560();
    void func_ov002_020fb6f8(Unk02003260A *a, Vec3 *b, s16 c);

    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 pad_09;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ Vec3 mUnk_10;
    /* 1c */ Vec3 mUnk_1c;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ UnkStruct_020b7ac8 mUnk_30;
};

class UnkStruct_020fb778 {
public:
    void func_ov002_020fb778();

    /* 00 */ u8 pad_00[0x15];
    /* 15 */ u8 mUnk_15;
};

class Unk020fae10D : public UnkStruct_020b4d5c {
public:
    Unk020fae10D() {}
    virtual s32 func_v0();
    virtual void func_v1();
};

struct Unk020fae10B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ Map *mUnk_04;
    /* 08 */ UnkStruct_0204774c *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
};

class UnkStruct_020fae10 : public Unk020fae10B {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    UnkStruct_020fae10(Unk020fae10B *a);
    void func_ov002_020fa95c();
    void func_ov002_020faa4c();
    BOOL func_ov002_020fad88();
    UnkStruct_020fae10 *func_ov002_020fad98();

    /* 24 */ Billboard *mUnk_24;
    /* 28 */ Billboard *mUnk_28;
    /* 2c */ Billboard *mUnk_2c;
    /* 30 */ Billboard *mUnk_30;
    /* 34 */ u8 *mUnk_34;
    /* 38 */ u8 *mUnk_38;
    /* 3c */ Unk020fae10D mUnk_3c;
    /* 80 */ u32 mUnk_80[7];
    /* 9c */ s32 mUnk_9c;
    /* a0 */ u8 mUnk_a0;
};

#include "main/code_0209b244.h"
#include "main/code_020a7828.h"
#include "main/code_0201f150.h"
#include "main/code_02092d04.h"

struct Unk02003260C;
struct Unk02014c24;
struct Unk0210b130A;
class Unk02040018E;
struct Unk020f18ac;
class MapSnatch;
class Map;

struct Unk020af558A;
class ZSortCamera;
class UnkStruct_020fae10;
class ModeField;

struct Unk020fb90cB {
    Unk020fb90cB() {
        mUnk_00.mUnk_00 = 0;
    }

    /* 00 */ Unk02003260G mUnk_00;
    /* 08 */ s32 mUnk_08;
};

struct Unk020fb90cD {
    /* 00 */ s32 mUnk_00[5];
};

struct Unk020fb90cC {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 mUnk_0a;
    /* 0b */ u8 pad_0b;
    /* 0c */ Unk020fb90cD mUnk_0c;
};

struct Unk020fb90cE {
    Unk020fb90cE() {
        mUnk_08 = 0;
    }

    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 pad_05[0x3];
    union {
        /* 08 */ s32 mUnk_08;
        /* 08 */ Unk02003260G mUnk_08B;
    };
};

struct Unk020fb90cK {
    /* 00 */ s16 mUnk_00;
    /* 02 */ u16 mUnk_02;
};

struct Unk020fb90cF : Unk02003260G {
    Unk020fb90cF() {
        mUnk_00 = 0;
    }
};

struct Unk020fb90cG {
    Unk020fb90cG();
    ~Unk020fb90cG();

    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0x4];
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 pad_09[0x27];
    /* 30 */ UnkStruct_020b7ac8 mUnk_30;
};

struct Unk020fb90cH {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ Unk02003260G mUnk_0c;
};

struct Unk020fb90cI {
    /* 00 */ Unk020fb90cH mUnk_00[8];
};

struct Unk020fb90cL {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

class Unk020fdeb4B;

struct Unk020fb90cJ {
    Unk020fb90cJ() {
        func_0201f4d4((UnkStruct_0201f3d0 *) this);
    }

    /* 00 */ s16 mUnk_00;
};

class Unk0210b9d8C {
public:
    virtual void func_v0();
    virtual void func_v1();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v6();
    virtual void func_v7();
    virtual void func_v8();
    virtual void func_v9();
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17(s32 a, s32 b);
};

struct Unk0210b9d8E {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 pad_01[0x3];
    /* 04 */ s32 mUnk_04;
    /* 08 */ Unk02003260A *mUnk_08;
};

struct Unk020fb90c {
    Unk020fb90c(s32 b, ModeField *c);
    ~Unk020fb90c();

    void func_ov002_020fb8f4();
    void func_ov002_020fb908(s32 b);
    s32 func_ov002_020fb128();
    void func_ov002_020fb14c();
    void func_ov002_020fb350();
    void func_ov002_020fb74c();
    BOOL func_ov002_020fb780();
    BOOL func_ov002_020fb82c();
    void func_ov002_020fb854(BOOL a);
    void func_ov002_020fb898(s32 a, Unk02003260A *b, u8 c);
    s32 func_ov002_020fdeb4();
    s32 func_ov002_020fe284(s32 a, MapSnatch *b);
    s32 func_ov002_020fe4a4(s32 a);
    s32 func_ov002_020fe4c8(s32 a);
    s32 func_ov002_020fe4ec(s32 a);
    s32 func_ov002_020fe510(s32 a);
    s32 func_ov002_020fe534(s32 a);
    s32 func_ov002_020fe558(s32 a);
    void func_ov002_020fe57c();
    void func_ov002_020fe580(s32 a);
    s32 func_ov002_020fe5a0();
    void func_ov002_020fe5c0(s32 a);
    s32 func_ov002_020fe5d4();
    s32 func_ov002_020fe5dc();
    void func_ov002_020fe610(u8 a);
    s32 func_ov002_020fe614(s32 a);
    s32 func_ov002_020fe65c(s32 a);
    s32 func_ov002_020fe668(s32 a, UnkStruct_020346f0 *b, UnkStruct_020346f0 *c, UnkStruct_020346f0 *d);
    s32 func_ov002_020fe6c8(UnkStruct_020346f0 *a, UnkStruct_020346f0 *b);
    s32 func_ov002_020fe710(s32 a, Unk02003260A *b);
    s32 func_ov002_020fe738();
    s32 func_ov002_020fe764();
    s32 func_ov002_020fe7c8(s32 a);
    s32 func_ov002_020fe7e8(s32 a, u8 b);
    s32 func_ov002_020fe81c(s32 a, const char *b, s32 c);
    s32 func_ov002_020fe880(s32 a, u8 b, u8 c);
    s32 func_ov002_020fe8b8(s32 a, UnkStruct_020346f0 *b, u8 c, u8 d);
    s32 func_ov002_020fe9e4(s32 a, const char *b, s32 c);
    s32 func_ov002_020feac0(s32 a, s32 b);
    s32 func_ov002_020febf0(u32 a);
    s32 func_ov002_020feca0(u32 a, s32 b);
    Unk02003260C *func_ov002_020fed34();
    s32 func_ov002_020ff694();
    void func_ov002_020ff7ec();
    void func_ov002_020ff938();
    BOOL func_ov002_020ff9ac();

    /* 000 */ ModeField *mUnk_00;
    /* 004 */ s32 mUnk_04;
    /* 008 */ s32 mUnk_08;
    /* 00c */ u8 mUnk_0c;
    /* 00d */ u8 mUnk_0d;
    /* 00e */ u8 mUnk_0e;
    /* 00f */ u8 mUnk_0f;
    /* 010 */ u8 mUnk_10;
    /* 011 */ u8 mUnk_11;
    /* 012 */ u8 mUnk_12;
    /* 013 */ u8 mUnk_13;
    /* 014 */ u8 mUnk_14;
    /* 015 */ u8 mUnk_15;
    /* 016 */ u8 pad_016[0x2];
    /* 018 */ s32 mUnk_18;
    union {
        /* 01c */ Unk02003260C *mUnk_1c;
        /* 01c */ Map *mUnk_1cB;
        /* 01c */ MapSnatch *mUnk_1cC;
        /* 01c */ Unk02040018E *mUnk_1cD;
    };
    union {
        /* 020 */ s32 mUnk_20;
        /* 020 */ u8 *mUnk_20B;
        /* 020 */ ZSortCamera *mUnk_20C;
    };
    /* 024 */ UnkStruct_020b7ac8 mUnk_24[4];
    /* 064 */ s32 mUnk_64;
    /* 068 */ s32 mUnk_68;
    /* 06c */ char mUnk_6c[0x10];
    /* 07c */ u8 mUnk_7c;
    /* 07d */ u8 mUnk_7d;
    /* 07e */ u8 mUnk_7e;
    /* 07f */ u8 mUnk_7f;
    /* 080 */ s32 mUnk_80;
    /* 084 */ u16 mUnk_84;
    /* 086 */ u16 mUnk_86;
    union {
        /* 088 */ s32 mUnk_88;
        /* 088 */ Unk02003260G mUnk_88B;
    };
    union {
        struct {
            /* 090 */ s32 mUnk_90;
            /* 094 */ s32 mUnk_94;
            /* 098 */ s32 mUnk_98;
        };
        /* 090 */ Vec3 mUnk_90B;
    };
    union {
        /* 09c */ Unk0210b9d8C *mUnk_9c;
        /* 09c */ s32 mUnk_9cB;
    };
    /* 0a0 */ u8 mUnk_a0;
    /* 0a1 */ u8 mUnk_a1;
    /* 0a2 */ u16 mUnk_a2;
    union {
        /* 0a4 */ s32 mUnk_a4;
        /* 0a4 */ Unk02003260A *mUnk_a4B;
    };
    /* 0a8 */ u8 mUnk_a8;
    /* 0a9 */ u8 mUnk_a9;
    /* 0aa */ u8 mUnk_aa;
    /* 0ab */ u8 mUnk_ab;
    /* 0ac */ s32 mUnk_ac;
    union {
        /* 0b0 */ s32 mUnk_b0;
        /* 0b0 */ Unk02003260G mUnk_b0B;
    };
    union {
        /* 0b8 */ s32 mUnk_b8;
        /* 0b8 */ Unk02003260G mUnk_b8B;
    };
    /* 0c0 */ s32 mUnk_c0;
    /* 0c4 */ Unk020fb90cL mUnk_c4[0x18];
    /* 184 */ u8 mUnk_184;
    /* 185 */ u8 pad_185[0x3];
    /* 188 */ s32 mUnk_188;
    /* 18c */ s32 mUnk_18c;
    /* 190 */ s32 mUnk_190;
    /* 194 */ s32 mUnk_194;
    /* 198 */ s32 mUnk_198;
    /* 19c */ Unk0210b9d8E mUnk_19c[4];
    /* 1cc */ u8 mUnk_1cc;
    /* 1cd */ u8 pad_1cd[0x3];
    /* 1d0 */ s32 mUnk_1d0;
    /* 1d4 */ u8 mUnk_1d4;
    /* 1d5 */ u8 pad_1d5[0x3];
    union {
        /* 1d8 */ Unk02003260C *mUnk_1d8;
        /* 1d8 */ UnkStruct_0204774c *mUnk_1d8B;
        /* 1d8 */ Unk020fdeb4B *mUnk_1d8C;
        /* 1d8 */ Unk02040018E *mUnk_1d8D;
    };
    /* 1dc */ u8 pad_1dc[0xc];
    /* 1e8 */ UnkStruct_020fae10 *mUnk_1e8;
    /* 1ec */ Unk020fb90cJ mUnk_1ec;
    /* 1ee */ s16 mUnk_1ee;
    /* 1f0 */ s16 mUnk_1f0;
    /* 1f2 */ s16 mUnk_1f2;
    /* 1f4 */ Vec3 mUnk_1f4;
    /* 200 */ s32 mUnk_200;
    /* 204 */ s32 mUnk_204;
    /* 208 */ s32 mUnk_208;
    /* 20c */ s32 mUnk_20c;
    /* 210 */ u16 mUnk_210;
    /* 212 */ u8 mUnk_212;
    /* 213 */ u8 mUnk_213;
    /* 214 */ u8 mUnk_214;
    /* 215 */ u8 mUnk_215;
    /* 216 */ u8 mUnk_216;
    /* 217 */ u8 mUnk_217;
    /* 218 */ u8 mUnk_218;
    /* 219 */ u8 mUnk_219;
    /* 21a */ u8 mUnk_21a;
    /* 21b */ u8 mUnk_21b;
    /* 21c */ Unk020fb90cH mUnk_21c[8];
    union {
        /* 2bc */ u8 mUnk_2bc;
        /* 2bc */ s32 mUnk_2bcB;
    };
    /* 2c0 */ u16 mUnk_2c0;
    /* 2c2 */ u16 mUnk_2c2;
    /* 2c4 */ u16 mUnk_2c4;
    /* 2c6 */ u16 mUnk_2c6;
    /* 2c8 */ u16 mUnk_2c8;
    /* 2ca */ u8 pad_2ca[0x2];
    /* 2cc */ Unk020fb90cE mUnk_2cc[8];
    /* 34c */ s16 mUnk_34c;
    /* 34e */ u16 mUnk_34e;
    /* 350 */ s32 mUnk_350[8];
    /* 370 */ Unk020fb90cK mUnk_370[32];
    /* 3f0 */ u8 mUnk_3f0;
    /* 3f1 */ u8 pad_3f1[0x3];
    /* 3f4 */ Unk020a8f84B mUnk_3f4;
    /* 414 */ u8 mUnk_414;
    /* 415 */ u8 mUnk_415;
    /* 416 */ u8 mUnk_416;
    /* 417 */ u8 mUnk_417;
    /* 418 */ s32 mUnk_418;
    /* 41c */ s32 mUnk_41c;
    /* 420 */ s32 mUnk_420;
    /* 424 */ s32 mUnk_424;
    /* 428 */ UnkStruct_020a7828 *mUnk_428;
    /* 42c */ s32 mUnk_42c;
    /* 430 */ s32 mUnk_430;
    /* 434 */ Unk020fb90cF mUnk_434;
    /* 43c */ Unk020fb90cF mUnk_43c;
    /* 444 */ Unk020fb90cF mUnk_444;
    /* 44c */ Unk020fb90cF mUnk_44c;
    /* 454 */ Unk020fb90cF mUnk_454;
    /* 45c */ u8 pad_45c[0xc];
    /* 468 */ MapFgmHandle mUnk_468;
    /* 488 */ u16 mUnk_488;
    /* 48a */ u16 mUnk_48a;
    /* 48c */ Unk020fb90cB mUnk_48c[6];
    /* 4d4 */ s32 mUnk_4d4;
    /* 4d8 */ Yakumono *mUnk_4d8;
    /* 4dc */ u8 mUnk_4dc;
    /* 4dd */ u8 mUnk_4dd;
    /* 4de */ u8 mUnk_4de;
    /* 4df */ u8 mUnk_4df;
    /* 4e0 */ s32 mUnk_4e0;
    /* 4e4 */ s32 mUnk_4e4;
    /* 4e8 */ s32 mUnk_4e8;
    /* 4ec */ s32 mUnk_4ec;
    /* 4f0 */ s32 mUnk_4f0;
    /* 4f4 */ Unk020fb90cG mUnk_4f4[2];
    /* 574 */ Vec3 mUnk_574;
    /* 580 */ s32 mUnk_580;
    /* 584 */ s32 mUnk_584;
    /* 588 */ s32 mUnk_588;
    /* 58c */ Unk020fb90cF mUnk_58c[8];
    /* 5cc */ s16 mUnk_5cc[8];
    /* 5dc */ Unk02003260C *mUnk_5dc;
    /* 5e0 */ u8 mUnk_5e0;
    /* 5e1 */ u8 pad_5e1;
    /* 5e2 */ s16 mUnk_5e2;
    /* 5e4 */ s32 mUnk_5e4;
    union {
        /* 5e8 */ void *mUnk_5e8;
        /* 5e8 */ Unk020f18ac *mUnk_5e8B;
    };
    /* 5ec */ s32 mUnk_5ec;
    /* 5f0 */ u8 mUnk_5f0;
    /* 5f1 */ u8 mUnk_5f1;
    /* 5f2 */ u8 mUnk_5f2;
    /* 5f3 */ u8 pad_5f3;
    /* 5f4 */ u16 mUnk_5f4;
    /* 5f6 */ u8 pad_5f6[0x2];
    union {
        /* 5f8 */ s32 mUnk_5f8;
        /* 5f8 */ Unk02003260G mUnk_5f8B;
    };
    /* 600 */ UnkStruct_020b7ac8 *mUnk_600;
    /* 604 */ s32 mUnk_604;
    /* 608 */ s32 mUnk_608;
    /* 60c */ u8 mUnk_60c;
    /* 60d */ u8 mUnk_60d;
    /* 60e */ u8 mUnk_60e;
    /* 60f */ u8 pad_60f;
    /* 610 */ s32 mUnk_610;
    /* 614 */ s32 mUnk_614;
    /* 618 */ u8 mUnk_618;
    /* 619 */ u8 mUnk_619;
    /* 61a */ u8 mUnk_61a;
    /* 61b */ u8 mUnk_61b;
    /* 61c */ u8 mUnk_61c;
    /* 61d */ u8 pad_61d;
    /* 61e */ u16 mUnk_61e;
    /* 620 */ Unk020af558A *mUnk_620;
    /* 624 */ s32 mUnk_624;
    /* 628 */ u16 mUnk_628;
    /* 62a */ u16 mUnk_62a;
    /* 62c */ s32 mUnk_62c;
    /* 630 */ Unk02003260A *mUnk_630;
    /* 634 */ s32 mUnk_634;
    /* 638 */ s32 mUnk_638;
    /* 63c */ s32 mUnk_63c;
    /* 640 */ s16 mUnk_640;
    /* 642 */ u8 mUnk_642;
    /* 643 */ u8 pad_643;
    /* 644 */ s32 mUnk_644;
    /* 648 */ s32 mUnk_648;
    /* 64c */ s32 mUnk_64c;
    /* 650 */ Unk020f18ac *mUnk_650;
    union {
        /* 654 */ Unk02014c24 *mUnk_654;
        /* 654 */ Unk0210b130A *mUnk_654B;
    };
    /* 658 */ u8 pad_658[0x4];
};

s32 func_ov002_02106fc8(ModeField *a, u8 b);
s32 func_ov002_020fb90c(Unk020fb90c *a);
s32 func_ov002_0210727c(ModeField *a, s32 b, Unk02003260C *c);
s32 func_ov002_021080ac(ModeField *a, s32 b, s32 c);
s32 func_ov002_020fb948(Unk020fb90c *a);
void func_ov002_020fb980(Unk020fb90c *a, s32 b);
s32 func_ov002_020fb99c(Unk020fb90c *a);
u8 func_ov002_020fb9d4(Unk020fb90c *a);
s32 func_ov002_020fb9f0(Unk020fb90c *a);
void func_ov002_020fbaa8(Unk020fb90c *a, s32 b);
void func_ov002_020fbaf8(Unk020fb90c *a, s32 b);
s32 func_ov002_020fbbac(Unk020fb90c *a);
s32 func_ov002_020fbbbc(Unk020fb90c *a, s32 b, s32 c);
void func_ov002_020fbbd4(Unk020fb90c *a, Unk020fb90cC *b);
s32 func_ov002_020fbc38(Unk020fb90c *a);
s32 func_ov002_020fbca0(Unk020fb90c *a);
s32 func_ov002_020fbdac(Unk020fb90c *a);
Unk02003260A *func_ov002_020fbf24(Unk020fb90c *a, s32 b, s32 c);
void func_ov002_020fc014(Unk020fb90c *a, s32 b, Unk02003260A *c, Unk02003260A *d, s32 f, s32 e);
s32 func_ov002_020fc164(Unk020fb90c *a, s32 b);
s32 func_ov002_020fc1e4(Unk020fb90c *a, s32 b);
s32 func_ov002_020fc264(Unk020fb90c *a, s32 *b, s32 c);
s32 func_ov002_020fc3a8(Unk020fb90c *a);
void func_ov002_020fc460(Unk020fb90c *a, u32 b);
s32 func_ov002_020fc544(Unk020fb90c *a, u32 b, s32 c);
s32 func_ov002_020fc5dc(Unk020fb90c *a, u32 b);
void func_ov002_020fc654(Unk020fb90c *a, s32 b);
s32 func_ov002_020fc6e4(Unk020fb90c *a, Unk02003260A *b);
s32 func_ov002_0210004c(Unk020fb90c *a);
void func_ov002_021000ac(Unk020fb90c *a);
void func_ov002_021000f0(Unk020fb90c *a);
s32 func_ov002_020fc6e8(Unk020fb90c *a, Unk02003260A *b);
void func_ov002_020fc738(Unk020fb90c *a, Unk02003260A *b);
s32 func_ov002_020fc784(Unk020fb90c *a, Unk02003260A *b);
void func_ov002_020fe204(MapSnatch *a);
void func_ov002_020fe244(MapSnatch *a);
void func_ov002_020ff76c(s32 a);
Vec3 func_ov002_020fe478(Vec3 *a);

struct Unk020fc814A {
    /* 00 */ s32 mUnk_00[4];
};

extern Unk020fc814A data_ov002_0210c4f0;
extern s32 data_ov002_0210caa4;

void func_ov002_020fc814(Unk020fb90c *a);

#include "main/code_02090d04.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"

struct Unk020fd920C {
    /* 00 */ s32 mUnk_00[3];
};

struct Unk020fd920B {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 pad_01[0x3];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 mUnk_14;
    /* 15 */ u8 mUnk_15;
    /* 16 */ u8 pad_16[0x2];
    /* 18 */ Vec3 mUnk_18;
    /* 24 */ Vec3 mUnk_24;
    /* 30 */ Vec3 mUnk_30;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
};

s32 func_ov002_020fd920(Unk020fb90c *a);
s32 func_ov002_020fd924(Unk020fb90c *a);
s32 func_ov002_020fd938(Unk020fb90c *a);
Vec3 func_ov002_020fd94c(Unk02003260C *a, Vec3 *b, Vec3 *c);
void func_ov002_020fdb6c(UnkStruct_020346f0 *a, Yakumono *b);
void func_ov002_020fdb80(Yakumono *a, Character *b);
s32 func_ov002_020fdb88(Yakumono *a);
void func_ov002_020fdb90(Yakumono *a, Character *b);
Vec3 func_ov002_020fdb98(UnkStruct_020346f0 *a, Yakumono *b);
Vec3 func_ov002_020fdbd0(Unk02040018E *a, Vec3 *b);
void func_ov002_020fdc80(void *a, Unk02003260A *b, Unk02003260A *c);
void func_ov002_020fdcb4(void *a, Unk02003260A *b, Unk02003260A *c);

class Unk020fdeb4B {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual void vfunc_5();
    virtual void vfunc_6();
    virtual s32 vfunc_7();
    virtual void vfunc_8();
    virtual void vfunc_9();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual s32 vfunc_21(s32 a);
    virtual void vfunc_22();
    virtual s32 vfunc_23();
    virtual s32 vfunc_24();
    virtual s32 vfunc_25();
    virtual void vfunc_26(s32 a);
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual s32 vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual s32 vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual s32 vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual s32 vfunc_80(Vec3 **a);
};

struct Unk020fdeb4F {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s16 mUnk_18;
    /* 1a */ u8 pad_1a[0x2];
    /* 1c */ u8 mUnk_1c;
};

extern const char data_ov002_0210ca94[];

void func_ov002_020ff090(Unk020fb90c *a);
void func_ov002_020ff76c(s32 a);

#include "main/code_0201a654.h"
#include "main/code_0201dba4.h"
#include "main/code_020701e4.h"
#include "main/code_020707e8.h"
#include "main/code_02019218.h"
#include "main/code_02019288.h"
#include "main/code_02016f20.h"
#include "main/code_020b20b0.h"

struct Unk02092d04E;
struct Unk020fb90c;

struct Unk020ff9c8K {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ u8 *mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
};

struct Unk020ffd24A {
    /* 00 */ s32 mUnk_00[3];
};

void func_ov002_020ff9c8(Unk020fb90c *a);
void func_ov002_020ffb50(Unk020fb90c *a, s32 b);
s32 func_ov002_020ffbe8(Unk020fb90c *a);
void func_ov002_020ffd24(Unk020fb90c *a, Unk02092d04E *b, u8 c);
void func_ov002_020ffe4c(Unk020fb90c *a, Vec3 *b, void *c, u8 d);
s32 func_ov002_020fff98(Unk020fb90c *a);
s32 func_ov002_020fffac(Unk020fb90c *a);
s32 func_ov002_0210004c(Unk020fb90c *a);
s32 func_ov002_02100084(Unk020fb90c *a);
s32 func_ov002_0210009c(Unk020fb90c *a);
void func_ov002_021000ac(Unk020fb90c *a);
void func_ov002_021000f0(Unk020fb90c *a);
void func_ov002_02100110(Unk020fb90c *a);

#include "ov002/code_02106d2c.h"
#include "ov002/code_02108254.h"

struct Unk02014c24;
class Unk02040018E;
struct Unk020fb90c;
class Unk0210b9d8C;
class UnkStruct_02007bc4;
class ModeField;

s32 func_ov002_021001a4(Unk020fb90c *a);
void func_ov002_020fc814(Unk020fb90c *a);
void func_ov002_02106eb0(ModeField *a);
s32 func_ov002_02108898(s32 a);
void func_ov002_021088dc(s32 a);
void func_ov002_02108b20(s32 a, Vec3 *b);
void func_ov002_02108b70(s32 a, Vec3 *b);
void func_ov002_02108bc0(s32 a);
void func_ov002_0210b854(ModeField *a, s32 b, s32 c);
s32 func_ov002_0210c0d4(ModeField *a);

extern u16 data_ov002_0210caa0;
extern s32 data_ov002_0210c8a4;
extern s32 data_ov002_0210c8a8;

struct Unk02003260A;
class MapMgr;
struct Unk02017a30;
struct Unk020194b0;
struct Unk0201a5c8;
struct Unk020519ccB;
class Unk020519ccF;
class Unk020519ccG;
class Unk020519ccH;
class Unk020519ccK;
struct Unk02063384;
struct Unk020f18ac;
struct Unk020f18b4;
struct MenuMgr;
struct Unk020f4fb4;
struct Unk020f4fbc;
struct Unk020fb90c;
class UnkStruct_020346f0;
class Map;
struct UnkStruct_020f1878;
class UnkStruct_020f18c8;

class ModeField;

struct Unk02105fa8C {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

struct Unk02105fa8D {
    /* 00 */ u8 pad_00[0x20];
    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u16 mUnk_22;
    /* 24 */ u8 pad_24[0x6];
    /* 2a */ u16 mUnk_2a;
    /* 2c */ u8 pad_2c[0x38];
};

struct Unk02105fa8B {
    /* 00 */ Unk02105fa8C *mUnk_00;
};

Unk020f4fb4 *func_ov002_02105fa8();
UnkStruct_020f18c8 *func_ov002_02105fb4();
s32 func_ov002_02105fc0(UnkStruct_020346f0 *a);
ModeField *func_ov002_02105fcc(Unk020fb90c *a);
Unk020519ccG *func_ov002_02105fd0(Map *a);
UnkStruct_020346f0 *func_ov002_02105fdc(UnkStruct_020346f0 *a);
ModeField *func_ov002_02105fe8(Unk020fb90c *a);
s32 func_ov002_02105fec(UnkStruct_020346f0 *a);
void func_ov002_02105ff8(Unk02003260A *a, s32 b);
ModeField *func_ov002_02106024(Unk020fb90c *a);
Unk020519ccK *func_ov002_02106028(Map *a);
ModeField *func_ov002_02106034(Unk020fb90c *a);
void func_ov002_02106038(Unk02003260A *a, u8 b);
MenuMgr *func_ov002_02106044();
MapMgr *func_ov002_02106050();
u8 func_ov002_0210605c(Map *a);
s32 func_ov002_02106068(Unk020f18b4 *a, s32 b);
s32 func_ov002_02106090(Unk020f18b4 *a);
s32 func_ov002_021060d0(Unk020f18b4 *a);
Unk020f18b4 *func_ov002_02106114();
Unk02003260A *func_ov002_02106120();
s32 func_ov002_0210612c(Unk02105fa8B *a, s32 b);
s16 func_ov002_02106134(Unk02063384 *a);
s8 func_ov002_02106140(Unk02063384 *a);
Unk0201a5c8 *func_ov002_0210614c();
Unk020f4fbc *func_ov002_02106158();
void func_ov002_02106164(Map *a, s32 b);
void func_ov002_02106180(Map *a, s32 b);
u8 func_ov002_0210619c(UnkStruct_020346f0 *a);
UnkStruct_020346f0 *func_ov002_021061a8(UnkStruct_020346f0 *a);
ModeField *func_ov002_021061b4(Unk020fb90c *a);
Unk020519ccF *func_ov002_021061b8(Map *a);
Unk020519ccH *func_ov002_021061c4(Map *a);
void func_ov002_021061d0(Unk02003260A *a, u8 b);
Unk02017a30 *func_ov002_021061dc(Unk02017a30 *a, s32 b);
Unk02017a30 *func_ov002_021061e8(Unk020f18ac *a);
u16 func_ov002_021061f4(Unk020f18ac *a, s32 b);
UnkStruct_020f1878 *func_ov002_02106204();
Unk020194b0 *func_ov002_02106210(Unk020f18ac *a, s32 b);
Unk020f18ac *func_ov002_02106230();
s32 func_ov002_0210623c(Unk020fb90c *a);
void func_ov002_02106240(Unk020fb90c *a);
void func_ov002_021063cc(Unk020fb90c *a);
s32 func_ov002_02106558(Unk020fb90c *a);
void func_ov002_0210655c(Unk020fb90c *a);
void func_ov002_02106564(Unk020fb90c *a);
void func_ov002_021065e0(Unk020fb90c *a, Unk020519ccB *b);
void func_ov002_02106748(Unk020fb90c *a, Unk020519ccB *b);
void func_ov002_021067f8(Unk020fb90c *a, Unk020519ccB *b);
s32 func_ov002_02106ca8(ModeField *a);
s32 func_ov002_02106cd8(ModeField *a, s32 b, s32 c);
s32 func_ov002_02106d04(Unk020fb90c *a, s32 b);
