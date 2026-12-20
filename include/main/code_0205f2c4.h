#pragma once

#include "types.h"
#include "main/code_02061324.h"
#include "main/code_020b63a0.h"
#include "main/code_0200298c.h"

struct Unk0205ed84H;
class Unk020519ccC;
class UnkStruct_020519cc;

struct Unk0205f2c4J {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

struct Unk0205f2c4B {
    /* 00 */ UnkStruct_020519cc *mUnk_00;
    /* 04 */ Unk020b63a0 mUnk_04;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 pad_11[0x3];
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ Unk0200298c *mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk0205f2c4C {
    /* 00 */ UnkStruct_020519cc *mUnk_00;
    /* 04 */ Unk020b63a0 mUnk_04;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s32 mUnk_14;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u16 mUnk_1a;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk0205f2c4D {
    /* 00 */ UnkStruct_020519cc *mUnk_00;
    /* 04 */ Unk020b63a0 mUnk_04;
    /* 10 */ Unk020b63a0 mUnk_10;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 mUnk_1d;
    /* 1e */ u8 pad_1e[0x2];
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ u16 mUnk_34;
    /* 36 */ u8 pad_36[0x2];
};

struct Unk0205f2c4E : public Unk0205f2c4D {};

struct Unk0205f2c4I {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

struct Unk0205f2c4F {
    /* 00 */ UnkStruct_020519cc *mUnk_00;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 pad_05[0x3];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u16 mUnk_1c;
    /* 1e */ u16 mUnk_1e;
    /* 20 */ u16 mUnk_20;
    /* 22 */ u8 pad_22[0x2];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ Unk0205f2c4I mUnk_2c[10];
    /* a4 */ Unk020b63a0 mUnk_a4;
    /* b0 */ Unk020b63a0 mUnk_b0;
};

struct Unk0205f2c4G {
    /* 00 */ UnkStruct_020519cc *mUnk_00;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 pad_05[0x3];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ u16 mUnk_20;
    /* 22 */ u16 mUnk_22;
    /* 24 */ u16 mUnk_24;
    /* 26 */ u8 pad_26[0x2];
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ Unk020b63a0 mUnk_30;
};

struct Unk0205f2c4H;

struct Unk0205f2c4V {
    /* 00 */ void *mUnk_00;
    /* 04 */ void *mUnk_04;
    /* 08 */ void (*mUnk_08)(Unk0205f2c4H *);
    /* 0c */ void (*mUnk_0c)(Unk0205f2c4H *);
    /* 10 */ void (*mUnk_10)(Unk0205f2c4H *);
    /* 14 */ void (*mUnk_14)(Unk0205f2c4H *);
    /* 18 */ void (*mUnk_18)(Unk0205f2c4H *, s32);
};

struct Unk0205f2c4H {
    /* 00 */ Unk0205f2c4V *mUnk_00;
    /* 04 */ Unk020b63a0 mUnk_04;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 pad_11;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u8 pad_1a[0x2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ UnkStruct_020519cc *mUnk_34;
    /* 38 */ u8 mUnk_38;
    /* 39 */ u8 mUnk_39;
    /* 3a */ u16 mUnk_3a;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ u8 mUnk_44;
    /* 45 */ u8 mUnk_45;
    /* 46 */ u8 mUnk_46;
    /* 47 */ u8 mUnk_47;
    /* 48 */ u8 mUnk_48;
    /* 49 */ u8 mUnk_49;
    /* 4a */ u8 mUnk_4a;
    /* 4b */ u8 mUnk_4b;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ Vec3 mUnk_50;
    /* 5c */ u8 pad_5c[0x4];
};

struct Unk0205f778B;
struct Unk0205f778C;
struct Unk0205f778D;

extern Unk0205ed84H data_020e7b5c;
extern Unk0205f2c4V data_020e7bcc;
extern Unk0205f2c4V data_020e7bf0;

Unk0205ed84H *func_0205f2c4();
void func_0205f2cc(Unk020519ccC *a);
void func_0205f37c(Unk020519ccC *a);
void func_0205f42c(Unk020519ccC *a);
void func_0205f4e0(Unk020519ccC *a, Unk0205f2c4J *b);
