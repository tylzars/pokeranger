#pragma once

#include "types.h"
#include "ov002/unk_types.h"
#include "main/code_02003260.h"
#include "main/code_020a604c.h"
#include "main/code_02049e1c.h"
#include "main/code_0209b244.h"
#include "main/code_020aef18.h"
#include "main/code_020a7828.h"
#include "main/code_0201f150.h"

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

struct Unk020fb90cJ {
    Unk020fb90cJ() {
        func_0201f4d4((UnkStruct_0201f3d0 *) this);
    }

    /* 00 */ s16 mUnk_00;
};

struct Unk020fb90c {
    Unk020fb90c(s32 b, UnkStruct_0210b9d8 *c);
    ~Unk020fb90c();

    void func_ov002_020fb8f4();
    s32 func_ov002_020fb128();
    void func_ov002_020fb14c();
    void func_ov002_020fb350();
    void func_ov002_020fb74c();
    BOOL func_ov002_020fb780();
    BOOL func_ov002_020fb82c();
    void func_ov002_020fb854(BOOL a);
    void func_ov002_020fb898(s32 a, Unk02003260A *b, u8 c);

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
    };
    union {
        /* 020 */ s32 mUnk_20;
        /* 020 */ u8 *mUnk_20B;
    };
    /* 024 */ UnkStruct_020b7ac8 mUnk_24[4];
    /* 064 */ s32 mUnk_64;
    /* 068 */ s32 mUnk_68;
    /* 06c */ u8 pad_06c[0x1c];
    /* 088 */ s32 mUnk_88;
    /* 08c */ u8 pad_08c[0x10];
    /* 09c */ Unk0210b9d8C *mUnk_9c;
    /* 0a0 */ u8 pad_0a0[0x4];
    /* 0a4 */ s32 mUnk_a4;
    /* 0a8 */ u8 pad_0a8[0x2];
    /* 0aa */ u8 mUnk_aa;
    /* 0ab */ u8 pad_0ab;
    /* 0ac */ s32 mUnk_ac;
    /* 0b0 */ s32 mUnk_b0;
    /* 0b4 */ u8 pad_0b4[0x4];
    /* 0b8 */ s32 mUnk_b8;
    /* 0bc */ u8 pad_0bc[0x4];
    /* 0c0 */ s32 mUnk_c0;
    /* 0c4 */ u8 pad_0c4[0xc0];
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
    /* 1d4 */ u8 pad_1d4[0x4];
    union {
        /* 1d8 */ Unk02003260C *mUnk_1d8;
        /* 1d8 */ UnkStruct_0204774c *mUnk_1d8B;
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
    /* 2bc */ u8 mUnk_2bc;
    /* 2bd */ u8 pad_2bd[0x3];
    /* 2c0 */ u16 mUnk_2c0;
    /* 2c2 */ u16 mUnk_2c2;
    /* 2c4 */ u16 mUnk_2c4;
    /* 2c6 */ u16 mUnk_2c6;
    /* 2c8 */ u16 mUnk_2c8;
    /* 2ca */ u8 pad_2ca[0x2];
    /* 2cc */ Unk020fb90cE mUnk_2cc[8];
    /* 34c */ s16 mUnk_34c;
    /* 34e */ u8 pad_34e[0x22];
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
    /* 430 */ u8 pad_430[0x4];
    /* 434 */ s32 mUnk_434;
    /* 438 */ u8 pad_438[0x4];
    /* 43c */ s32 mUnk_43c;
    /* 440 */ u8 pad_440[0x4];
    /* 444 */ s32 mUnk_444;
    /* 448 */ u8 pad_448[0x4];
    /* 44c */ Unk020fb90cF mUnk_44c;
    /* 454 */ Unk020fb90cF mUnk_454;
    /* 45c */ u8 pad_45c[0xc];
    /* 468 */ UnkStruct_020e71a0 mUnk_468;
    /* 488 */ u16 mUnk_488;
    /* 48a */ u16 mUnk_48a;
    /* 48c */ Unk020fb90cB mUnk_48c[6];
    /* 4d4 */ s32 mUnk_4d4;
    /* 4d8 */ u8 pad_4d8[0x4];
    /* 4dc */ u8 mUnk_4dc;
    /* 4dd */ u8 pad_4dd[0x3];
    /* 4e0 */ u8 pad_4e0[0x10];
    /* 4f0 */ s32 mUnk_4f0;
    /* 4f4 */ Unk020fb90cG mUnk_4f4[2];
    /* 574 */ u8 pad_574[0xc];
    /* 580 */ s32 mUnk_580;
    /* 584 */ s32 mUnk_584;
    /* 588 */ s32 mUnk_588;
    /* 58c */ Unk020fb90cF mUnk_58c[8];
    /* 5cc */ s16 mUnk_5cc[8];
    /* 5dc */ Unk02003260C *mUnk_5dc;
    /* 5e0 */ u8 mUnk_5e0;
    /* 5e1 */ u8 pad_5e1[0x3];
    /* 5e4 */ s32 mUnk_5e4;
    /* 5e8 */ void *mUnk_5e8;
    /* 5ec */ s32 mUnk_5ec;
    /* 5f0 */ u8 mUnk_5f0;
    /* 5f1 */ u8 mUnk_5f1;
    /* 5f2 */ u8 mUnk_5f2;
    /* 5f3 */ u8 pad_5f3[0x5];
    /* 5f8 */ s32 mUnk_5f8;
    /* 5fc */ u8 pad_5fc[0x4];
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
    /* 61d */ u8 pad_61d[0x3];
    /* 620 */ Unk020af558A *mUnk_620;
    /* 624 */ u8 pad_624[0x4];
    /* 628 */ u16 mUnk_628;
    /* 62a */ u16 mUnk_62a;
    /* 62c */ s32 mUnk_62c;
    /* 630 */ u8 pad_630[0x4];
    /* 634 */ s32 mUnk_634;
    /* 638 */ s32 mUnk_638;
    /* 63c */ s32 mUnk_63c;
    /* 640 */ s16 mUnk_640;
    /* 642 */ u8 mUnk_642;
    /* 643 */ u8 pad_643;
    /* 644 */ s32 mUnk_644;
    /* 648 */ s32 mUnk_648;
};

void func_ov002_02108e14(Unk020fb90c *a, s32 b);
s32 func_ov002_02106fc8(UnkStruct_0210b9d8 *a, u8 b);
void func_ov002_020febf0(Unk020fb90c *a, s32 b);
void func_ov002_02108994(u8 a, Vec3 b, s32 c, s32 d);
s32 func_ov002_0210a7d4(UnkStruct_02007bc4 *a);
void func_ov002_02108d70(u8 a, Unk02003260A *b);

s32 func_ov002_020fb90c(Unk020fb90c *a);
s32 func_ov002_020fe738(Unk020fb90c *a);
s32 func_ov002_020fe4a4(Unk020fb90c *a, s32 b);
Unk02003260C *func_ov002_020fed34(Unk020fb90c *a);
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
s32 func_ov002_020fc6e4();
s32 func_ov002_020fc6e8(Unk020fb90c *a, Unk02003260A *b);
void func_ov002_020fc738(Unk020fb90c *a, Unk02003260A *b);
s32 func_ov002_020fc784(Unk020fb90c *a, Unk02003260A *b);
