#pragma once

#include "types.h"
#include "ov002/unk_types.h"
#include "main/code_02003260.h"
#include "main/code_020a604c.h"

struct Unk020fb90cB {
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

struct Unk020fb90c {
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
    /* 008 */ u8 pad_008[0x4];
    /* 00c */ u8 mUnk_0c;
    /* 00d */ u8 pad_00d[0x3];
    /* 010 */ u8 mUnk_10;
    /* 011 */ u8 pad_011[0xb];
    union {
        /* 01c */ Unk02003260C *mUnk_1c;
        /* 01c */ UnkStruct_020519cc *mUnk_1cB;
    };
    /* 020 */ s32 mUnk_20;
    /* 024 */ u8 pad_024[0x78];
    /* 09c */ Unk0210b9d8C *mUnk_9c;
    /* 0a0 */ u8 pad_0a0[0xe4];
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
    /* 1d4 */ u8 pad_1d4[0x14];
    /* 1e8 */ UnkStruct_020fae10 *mUnk_1e8;
    /* 1ec */ u8 pad_1ec[0x26];
    /* 212 */ u8 mUnk_212;
    /* 213 */ u8 mUnk_213;
    /* 214 */ u8 pad_214[0xa8];
    /* 2bc */ u8 mUnk_2bc;
    /* 2bd */ u8 pad_2bd[0x133];
    /* 3f0 */ u8 mUnk_3f0;
    /* 3f1 */ u8 pad_3f1[0x3];
    /* 3f4 */ Unk020a8f84B mUnk_3f4;
    /* 414 */ u8 mUnk_414;
    /* 415 */ u8 mUnk_415;
    /* 416 */ u8 mUnk_416;
    /* 417 */ u8 mUnk_417;
    /* 418 */ s32 mUnk_418;
    /* 41c */ s32 mUnk_41c;
    /* 420 */ u8 pad_420[0x4];
    /* 424 */ s32 mUnk_424;
    /* 428 */ UnkStruct_020a7828 *mUnk_428;
    /* 42c */ s32 mUnk_42c;
    /* 430 */ u8 pad_430[0x1c];
    /* 44c */ Unk02003260G mUnk_44c;
    /* 454 */ Unk02003260G mUnk_454;
    /* 45c */ u8 pad_45c[0x2c];
    /* 488 */ u16 mUnk_488;
    /* 48a */ u8 pad_48a[0x2];
    /* 48c */ Unk020fb90cB mUnk_48c[6];
    /* 4d4 */ s32 mUnk_4d4;
    /* 4d8 */ u8 pad_4d8[0x4];
    /* 4dc */ u8 mUnk_4dc;
    /* 4dd */ u8 pad_4dd[0xab];
    /* 588 */ s32 mUnk_588;
    /* 58c */ Unk02003260G mUnk_58c[8];
    /* 5cc */ s16 mUnk_5cc[8];
    /* 5dc */ Unk02003260C *mUnk_5dc;
    /* 5e0 */ u8 mUnk_5e0;
    /* 5e1 */ u8 pad_5e1[0xb];
    /* 5ec */ s32 mUnk_5ec;
    /* 5f0 */ u8 mUnk_5f0;
    /* 5f1 */ u8 pad_5f1[0x13];
    /* 604 */ s32 mUnk_604;
    /* 608 */ u8 pad_608[0x4];
    /* 60c */ u8 mUnk_60c;
    /* 60d */ u8 mUnk_60d;
    /* 60e */ u8 mUnk_60e;
    /* 60f */ u8 pad_60f;
    /* 610 */ s32 mUnk_610;
    /* 614 */ s32 mUnk_614;
    /* 618 */ u8 pad_618[0x2];
    /* 61a */ u8 mUnk_61a;
    /* 61b */ u8 mUnk_61b;
    /* 61c */ u8 mUnk_61c;
    /* 61d */ u8 pad_61d[0xf];
    /* 62c */ s32 mUnk_62c;
    /* 630 */ u8 pad_630[0x4];
    /* 634 */ s32 mUnk_634;
    /* 638 */ s32 mUnk_638;
    /* 63c */ s32 mUnk_63c;
    /* 640 */ u8 pad_640[0x2];
    /* 642 */ u8 mUnk_642;
    /* 643 */ u8 pad_643;
    /* 644 */ s32 mUnk_644;
    /* 648 */ s32 mUnk_648;
};

s32 func_ov002_0210009c(Unk020fb90c *a);
void func_ov002_02108e14(Unk020fb90c *a, s32 b);
s32 func_ov002_0210623c(Unk020fb90c *a);
s32 func_ov002_02106fc8(UnkStruct_0210b9d8 *a, u8 b);
s32 func_ov002_020fff98(Unk020fb90c *a);
void func_ov002_020febf0(Unk020fb90c *a, s32 b);
void func_ov002_02108994(u8 a, Vec3 b, s32 c, s32 d);
s32 func_ov002_0210a7d4(UnkStruct_02007bc4 *a);
void func_ov002_02108d70(u8 a, Unk02003260A *b);

s32 func_ov002_020fb90c(Unk020fb90c *a);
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
