#pragma once

#include "types.h"

struct Unk02003260A;
class Unk02003260F;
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
struct Unk020f4724;
struct Unk020f4fb4;
struct Unk020f4fbc;
struct Unk020fb90c;
class UnkStruct_020346f0;
class UnkStruct_020519cc;
struct UnkStruct_020f1878;
class UnkStruct_020f18c8;

class UnkStruct_0210b9d8;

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
UnkStruct_0210b9d8 *func_ov002_02105fcc(Unk020fb90c *a);
Unk020519ccG *func_ov002_02105fd0(UnkStruct_020519cc *a);
UnkStruct_020346f0 *func_ov002_02105fdc(UnkStruct_020346f0 *a);
UnkStruct_0210b9d8 *func_ov002_02105fe8(Unk020fb90c *a);
s32 func_ov002_02105fec(UnkStruct_020346f0 *a);
void func_ov002_02105ff8(Unk02003260A *a, s32 b);
UnkStruct_0210b9d8 *func_ov002_02106024(Unk020fb90c *a);
Unk020519ccK *func_ov002_02106028(UnkStruct_020519cc *a);
UnkStruct_0210b9d8 *func_ov002_02106034(Unk020fb90c *a);
void func_ov002_02106038(Unk02003260A *a, u8 b);
Unk020f4724 *func_ov002_02106044();
Unk02003260F *func_ov002_02106050();
u8 func_ov002_0210605c(UnkStruct_020519cc *a);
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
void func_ov002_02106164(UnkStruct_020519cc *a, s32 b);
void func_ov002_02106180(UnkStruct_020519cc *a, s32 b);
u8 func_ov002_0210619c(UnkStruct_020346f0 *a);
UnkStruct_020346f0 *func_ov002_021061a8(UnkStruct_020346f0 *a);
UnkStruct_0210b9d8 *func_ov002_021061b4(Unk020fb90c *a);
Unk020519ccF *func_ov002_021061b8(UnkStruct_020519cc *a);
Unk020519ccH *func_ov002_021061c4(UnkStruct_020519cc *a);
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
s32 func_ov002_02106ca8(UnkStruct_0210b9d8 *a);
s32 func_ov002_02106cd8(UnkStruct_0210b9d8 *a, s32 b, s32 c);
s32 func_ov002_02106d04(Unk020fb90c *a, s32 b);
