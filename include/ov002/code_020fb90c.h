#pragma once

#include "types.h"
#include "main/code_0209b244.h"
#include "main/code_020a7828.h"
#include "main/code_0201f150.h"
#include "main/code_02092d04.h"

struct Unk02003260C;
struct Unk02014c24;
struct Unk0210b130A;
class Unk02040018E;
struct Unk020f18ac;
class UnkStruct_02049e1c;
class UnkStruct_020519cc;

struct Unk020af558A;
class UnkStruct_02053f40;
class UnkStruct_020fae10;
class UnkStruct_0210b9d8;

struct Unk020fb90cB {
    Unk020fb90cB() {
        mUnk_00.mUnk_00 = 0;
    }

    /* 00 */ Unk02003260G mUnk_00;
    /* 08 */ s32 mUnk_08;
};

struct Unk020fb90cD {
    /* 00 */ s32 mUnk_00[3];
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
    Unk020fb90c(s32 b, UnkStruct_0210b9d8 *c);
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
    s32 func_ov002_020fe284(s32 a, UnkStruct_02049e1c *b);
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
    s32 func_ov002_020fe81c(s32 a, const u8 *b, s32 c);
    s32 func_ov002_020fe880(s32 a, u8 b, u8 c);
    s32 func_ov002_020fe8b8(s32 a, UnkStruct_020346f0 *b, u8 c, u8 d);
    s32 func_ov002_020fe9e4(s32 a, const u8 *b, s32 c);
    s32 func_ov002_020feac0(s32 a, s32 b);
    s32 func_ov002_020febf0(u32 a);
    s32 func_ov002_020feca0(u32 a, s32 b);
    Unk02003260C *func_ov002_020fed34();
    s32 func_ov002_020ff694();
    void func_ov002_020ff7ec();
    void func_ov002_020ff938();
    void func_ov002_020ff9ac();

    /* 000 */ UnkStruct_0210b9d8 *mUnk_00;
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
        /* 01c */ UnkStruct_020519cc *mUnk_1cB;
        /* 01c */ UnkStruct_02049e1c *mUnk_1cC;
        /* 01c */ Unk02040018E *mUnk_1cD;
    };
    union {
        /* 020 */ s32 mUnk_20;
        /* 020 */ u8 *mUnk_20B;
        /* 020 */ UnkStruct_02053f40 *mUnk_20C;
    };
    /* 024 */ UnkStruct_020b7ac8 mUnk_24[4];
    /* 064 */ s32 mUnk_64;
    /* 068 */ s32 mUnk_68;
    /* 06c */ u8 mUnk_6c[0x10];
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
    /* 468 */ UnkStruct_020e71a0 mUnk_468;
    /* 488 */ u16 mUnk_488;
    /* 48a */ u16 mUnk_48a;
    /* 48c */ Unk020fb90cB mUnk_48c[6];
    /* 4d4 */ s32 mUnk_4d4;
    /* 4d8 */ Unk02092d04 *mUnk_4d8;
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

s32 func_ov002_02106fc8(UnkStruct_0210b9d8 *a, u8 b);
s32 func_ov002_020fb90c(Unk020fb90c *a);
s32 func_ov002_0210727c(UnkStruct_0210b9d8 *a, s32 b, Unk02003260C *c);
s32 func_ov002_021080ac(UnkStruct_0210b9d8 *a, s32 b, s32 c);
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
void func_ov002_020fe204(UnkStruct_02049e1c *a);
void func_ov002_020fe244(UnkStruct_02049e1c *a);
void func_ov002_020ff76c(s32 a);
Vec3 func_ov002_020fe478(Vec3 *a);
