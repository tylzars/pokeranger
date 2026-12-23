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
    /* 00 */ s32 mUnk_00;
    /* 04 */ u16 mUnk_04;
};

struct Unk02063534B {
    /* 00 */ u8 pad_00[0xc];
    /* 0c */ Unk02063534C *mUnk_0c;
};

void func_02063534(Unk02063384 *a);

void func_02062244(Unk02063384 *a);

#include "main/code_020b6508.h"

extern Unk020b6714 *data_020f5008;

void func_02062280(Unk02063384 *a, u16 b);

u8 func_0206239c(Unk02063384 *a, u16 b);

void func_020623e4(Unk02063384 *a, s32 b, s32 c);
void func_020625b0(Unk02063384 *a, u32 b, u32 c, s32 d);

void func_02062718(Unk02063384 *a, s32 b);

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
    /* 040 */ Unk02063534B *mUnk_040;
    /* 044 */ Unk02063534B *mUnk_044;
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
