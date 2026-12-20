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
    /* 000 */ UnkStruct_0210b9d8 *mUnk_00;
    /* 004 */ s32 mUnk_04;
    /* 008 */ u8 pad_008[0x4];
    /* 00c */ u8 mUnk_0c;
    /* 00d */ u8 pad_00d[0x3];
    /* 010 */ u8 mUnk_10;
    /* 011 */ u8 pad_011[0xb];
    /* 01c */ Unk02003260C *mUnk_1c;
    /* 020 */ u8 pad_020[0x164];
    /* 184 */ u8 mUnk_184;
    /* 185 */ u8 pad_185[0x3];
    /* 188 */ s32 mUnk_188;
    /* 18c */ s32 mUnk_18c;
    /* 190 */ s32 mUnk_190;
    /* 194 */ s32 mUnk_194;
    /* 198 */ s32 mUnk_198;
    /* 19c */ u8 pad_19c[0x4c];
    /* 1e8 */ s32 mUnk_1e8;
    /* 1ec */ u8 pad_1ec[0x26];
    /* 212 */ u8 mUnk_212;
    /* 213 */ u8 mUnk_213;
    /* 214 */ u8 pad_214[0x1dc];
    /* 3f0 */ u8 mUnk_3f0;
    /* 3f1 */ u8 pad_3f1[0x3];
    /* 3f4 */ s32 mUnk_3f4;
    /* 3f8 */ s32 mUnk_3f8;
    /* 3fc */ u8 mUnk_3fc;
    /* 3fd */ u8 mUnk_3fd;
    /* 3fe */ u8 mUnk_3fe;
    /* 3ff */ u8 pad_3ff;
    /* 400 */ Unk020fb90cD mUnk_400;
    /* 40c */ u8 pad_40c[0xa];
    /* 416 */ u8 mUnk_416;
    /* 417 */ u8 pad_417;
    /* 418 */ s32 mUnk_418;
    /* 41c */ s32 mUnk_41c;
    /* 420 */ u8 pad_420[0x4];
    /* 424 */ s32 mUnk_424;
    /* 428 */ UnkStruct_020a7828 *mUnk_428;
    /* 42c */ u8 pad_42c[0x20];
    /* 44c */ Unk02003260G mUnk_44c;
    /* 454 */ Unk02003260G mUnk_454;
    /* 45c */ u8 pad_45c[0x2c];
    /* 488 */ u16 mUnk_488;
    /* 48a */ u8 pad_48a[0x2];
    /* 48c */ Unk020fb90cB mUnk_48c[6];
    /* 4d4 */ s32 mUnk_4d4;
    /* 4d8 */ u8 pad_4d8[0xb0];
    /* 588 */ s32 mUnk_588;
    /* 58c */ Unk02003260G mUnk_58c[8];
    /* 5cc */ s16 mUnk_5cc[8];
    /* 5dc */ u8 pad_5dc[0x28];
    /* 604 */ s32 mUnk_604;
    /* 608 */ u8 pad_608[0x4];
    /* 60c */ u8 mUnk_60c;
    /* 60d */ u8 mUnk_60d;
    /* 60e */ u8 mUnk_60e;
    /* 60f */ u8 pad_60f;
    /* 610 */ s32 mUnk_610;
    /* 614 */ s32 mUnk_614;
    /* 618 */ u8 pad_618[0x2c];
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
