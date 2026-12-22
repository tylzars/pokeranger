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
    virtual ~InfoHpGaugePointObj();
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
