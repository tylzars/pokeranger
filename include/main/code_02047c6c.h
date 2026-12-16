#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02003260.h"
#include "main/code_02017a30.h"
#include "main/code_02040018.h"
#include "code_020c7d94.h"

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

// Declared here until the code that defines them is added.
void func_02053a64(u8 *a, s32 b, s32 c);
void func_02053c00(u8 *a);
void func_02053f3c(void *a);
void func_02053f40(void *a);
void func_02067a38(Unk02048accG *a);
void func_02067ae0(Unk02048accG *a);
void func_0206f544(Unk02048accF *a);
void func_0206f56c(Unk02048accF *a);
void func_0206fa70(Unk02048accE *a);
void func_0206fa7c(Unk02048accE *a);
void func_0206f108(Unk02048accD *a);
void func_0206f130(Unk02048accD *a);
void func_02056690(Unk02048accD *a);
void func_020566ac(Unk02048accD *a);
void func_02053fc0(Unk02048accC *a);
void func_02053fd4(Unk02048accC *a);
void func_02090914(Unk02048accB *a);
void func_02090974(Unk02048accB *a);
s32 func_020510f8(Unk02003260C *a);
