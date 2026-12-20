#pragma once

#include "types.h"
#include "code_020c7d94.h"
#include "main/code_02048acc.h"
#include "main/code_0200a0d8.h"

class Unk02040018E;
struct Unk020700dc;

class UnkStruct_02049e1c;

inline Unk02048accH::Unk02048accH() {
    u32 t = OS_GetTick() | 1;
    mUnk_00 = t;
    mUnk_04 = t;
}

inline Unk02048accA::Unk02048accA() {
    s32 i;
    for (i = 0; i < 2; i++) {
        mUnk_00[i] = 0;
    }
    data_020f1888 = mUnk_00;
}

inline Unk02048accA::~Unk02048accA() {
    data_020f1888 = 0;
}

struct Unk02048fd0A {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
    /* 0x08 */ u32 mUnk_08;
};

extern Unk02048fd0A data_020dd990[];
extern u8 data_020e6e78[];
extern u8 data_020e6e84[];
extern u8 data_020e6e90[];
extern u8 data_020e6e9c[];
extern u8 data_020e6eac[];
extern u8 data_020e6ebc[];
extern u8 data_020e6ecc[];
extern u8 data_020e6ed4[];
extern u8 data_020e6ee0[];

void func_02047c6c(void *a, s32 b, Unk02040018E *c, s32 d);
void func_02047ce8(void *a, s32 b, s32 c, Unk02040018E *d);
void func_02048ca8(UnkStruct_02049e1c *a);
void func_02048d0c(UnkStruct_02049e1c *a);
void func_02048e28(UnkStruct_02049e1c *a);
void func_02048fa8(UnkStruct_02049e1c *a);
int func_02049090(UnkStruct_02049e1c *a);
int func_020490d8(UnkStruct_02049e1c *a);
int func_020490f4(UnkStruct_02049e1c *a);
s32 func_020510f8(Unk02003260C *a);

class Unk020f4724B {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual s32 vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual s32 vfunc_5();
    virtual s32 vfunc_6();
    virtual s32 vfunc_7();
    virtual void vfunc_8(Unk020700dc *a);
    virtual s32 vfunc_9(s32 a, s32 b);
    virtual void vfunc_10(s32 a);
    virtual void vfunc_11(s32 a);
    virtual void vfunc_12(s32 a);
    virtual void vfunc_13(s32 a);
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16(s32 a);
    virtual void vfunc_17(s32 a, s32 b);
    virtual s32 vfunc_18();
    virtual s32 vfunc_19();
    virtual void vfunc_20(s32 a, s32 b);
    virtual void vfunc_21(s32 a, s32 b);
    virtual void vfunc_22();
};
