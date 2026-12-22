#pragma once

#include "types.h"
#include "main/code_020295fc.h"
#include "main/code_02029e68.h"
#include "main/code_02029ee4.h"
#include "main/code_0202a140.h"

struct Unk02063384;

struct InfoHpGaugeObj : public Obj {
    InfoHpGaugeObj(u16 a) : Obj(a) {}
    InfoHpGaugeObj(InfoHpGaugeObj &a) : Obj(a) {}
    virtual ~InfoHpGaugeObj();
};

struct InfoHpGaugePointObj : public InfoHpGaugeObj {
    InfoHpGaugePointObj(u16 a);
    InfoHpGaugePointObj(InfoHpGaugePointObj &a);
    virtual ~InfoHpGaugePointObj() {}
    virtual void vfunc_08();
    /* 4c */ s32 mUnk_4c;
    /* 50 */ u8 mUnk_50;
    /* 51 */ u8 mUnk_51;
    /* 52 */ u8 mUnk_52;
};

void func_02063924(InfoHpGaugePointObj *a, int b, int c);
void func_020639a0(InfoHpGaugePointObj *a, int b, int c);

struct Unk02063534C {
    /* 00 */ u8 pad_00[4];
    /* 04 */ u16 mUnk_04;
};

struct Unk02063534B {
    /* 00 */ u8 pad_00[0xc];
    /* 0c */ Unk02063534C *mUnk_0c;
};

void func_02063534(Unk02063384 *a);

struct Unk02062244C {
    /* 0x00 */ s32 mUnk_00;
};

struct Unk02062244B {
    /* 0x00 */ u8 pad_00[0xc];
    /* 0x0c */ Unk02062244C *mUnk_0c;
};

struct Unk02062244 {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ Unk02062244B *mUnk_40;
    /* 0x44 */ Unk02062244B *mUnk_44;
    /* 0x48 */ u8 pad_48[0x10];
    /* 0x58 */ Obj *mUnk_58;
    /* 0x5c */ Obj *mUnk_5c;
    /* 0x60 */ Obj *mUnk_60;
    /* 0x64 */ Obj *mUnk_64;
    /* 0x68 */ Obj *mUnk_68;
    /* 0x6c */ Obj *mUnk_6c;
    /* 0x70 */ Obj *mUnk_70;
    /* 0x74 */ InfoHpGaugePointObj *mUnk_74[15];
    /* 0xb0 */ Obj *mUnk_b0[15];
    /* 0xec */ Obj *mUnk_ec[5];
    /* 0x100 */ u16 mUnk_100;
    /* 0x102 */ u8 pad_102[0x2];
    /* 0x104 */ s16 mUnk_104;
    /* 0x106 */ s16 mUnk_106;
    /* 0x108 */ u8 mUnk_108;
    /* 0x109 */ u8 pad_109[0x1];
    /* 0x10a */ signed char mUnk_10a;
    /* 0x10b */ u8 pad_10b[0x1];
    /* 0x10c */ signed char mUnk_10c;
    /* 0x10d */ u8 pad_10d[0x3];
    /* 0x110 */ s16 mUnk_110;
    /* 0x112 */ u8 pad_112[0x39];
    /* 0x14b */ u8 mUnk_14b;
    /* 0x14c */ u8 pad_14c[0x3];
    /* 0x14f */ u8 mUnk_14f;
};

void func_02062244(Unk02062244 *a);

#include "main/code_020b6508.h"

extern Unk020b6714 *data_020f5008;

void func_02062280(Unk02062244 *a, u16 b);

u8 func_0206239c(Unk02062244 *a, u16 b);

void func_020623e4(Unk02062244 *a, s32 b, s32 c);
void func_020625b0(Unk02062244 *a, u32 b, u32 c, s32 d);

void func_02062718(Unk02062244 *a, s32 b);

#include "main/code_020b2624.h"
#include "main/code_020aee8c.h"
#include "main/code_020b7ac8.h"

struct Unk02063384 {
    Unk02063384();
    ~Unk02063384();
    s16 func_ov002_02106134();
    s8 func_ov002_02106140();

    /* 000 */ HSN::HeapExpBuf mUnk_000;

    /* 038 */ s32 mUnk_038;
    /* 03c */ s32 mUnk_03c;
    /* 040 */ s32 mUnk_040;
    /* 044 */ s32 mUnk_044;
    /* 048 */ void *mUnk_048;
    /* 04c */ void *mUnk_04c;
    /* 050 */ void *mUnk_050;
    /* 054 */ void *mUnk_054;
    /* 058 */ InfoHpGaugeObj *mUnk_058;
    /* 05c */ InfoHpGaugeObj *mUnk_05c;
    /* 060 */ Obj *mUnk_060[2];
    /* 068 */ Obj *mUnk_068[2];
    /* 070 */ InfoHpGaugeObj *mUnk_070;
    /* 074 */ InfoHpGaugePointObj *mUnk_074[15];
    /* 0b0 */ InfoHpGaugeObj *mUnk_0b0[15];
    /* 0ec */ InfoHpGaugeObj *mUnk_0ec[5];
    /* 100 */ s16 mUnk_100;
    /* 102 */ s16 mUnk_102;
    /* 104 */ s16 mUnk_104;
    /* 106 */ s16 mUnk_106;
    /* 108 */ u8 mUnk_108;
    /* 109 */ u8 mUnk_109;
    /* 10a */ s8 mUnk_10a;
    /* 10b */ s8 mUnk_10b;
    /* 10c */ s8 mUnk_10c;
    /* 10d */ s8 mUnk_10d;
    /* 10e */ s16 mUnk_10e;
    /* 110 */ s16 mUnk_110;
    /* 112 */ u8 mUnk_112[5];
    /* 117 */ u8 pad_117[1];
    /* 118 */ s16 mUnk_118;
    /* 11a */ u16 mUnk_11a;
    /* 11c */ s16 mUnk_11c;
    /* 11e */ s16 mUnk_11e;
    /* 120 */ s32 mUnk_120;
    /* 124 */ s32 mUnk_124;
    /* 128 */ s32 mUnk_128;
    /* 12c */ s32 mUnk_12c;
    /* 130 */ u16 mUnk_130;
    /* 132 */ u8 pad_132[2];
    /* 134 */ UnkStruct_020b7ac8 mUnk_134;
    /* 144 */ s32 mUnk_144;
    /* 148 */ u8 mUnk_148;
    /* 149 */ u8 mUnk_149;
    /* 14a */ u8 mUnk_14a;
    /* 14b */ u8 mUnk_14b;
    /* 14c */ u8 mUnk_14c;
    /* 14d */ u8 mUnk_14d;
    /* 14e */ u8 mUnk_14e;
    /* 14f */ u8 mUnk_14f;
};

void func_02063384(Unk02063384 *a);

void func_02062218(Unk02063384 *a, s32 b);

s32 func_02062700(Unk02063384 *a);

void func_020627e0(Unk02063384 *a, s32 b);
void func_020628b8(Unk02063384 *a, s32 b);
void func_020628f8(Unk02063384 *a, u32 b);
void func_02062908(Unk02063384 *a, u32 b);
void func_0206291c(Unk02063384 *a, u32 b);
void func_0206292c(Unk02063384 *a);
void func_02062940(Unk02063384 *a, s32 b);

void func_02062958(Unk02063384 *a, s32 b);

void func_02062970(Unk02063384 *a, s32 b, s32 c);
void func_020629d0(Unk02063384 *a);
s32 func_02062d28(Unk02063384 *a, s32 b, s32 c);
void func_02062d74(Unk02063384 *a, s32 *b, s32 *c);
void func_02062d9c(Unk02063384 *a);

void func_02062ea0(Unk02063384 *a);

void func_02063218(Unk02063384 *a);
void func_0206323c(Unk02063384 *a, Vec3 *b);

void func_02063260(Unk02063384 *a);
