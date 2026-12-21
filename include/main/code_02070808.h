#pragma once

#include "types.h"

struct MenuMgr;
class Unk020f4724B;

// Declared here until the code that defines them is added.
Unk020f4724B *func_0208ab64(Unk020f4724B *a, s32 *b);

Unk020f4724B *func_0208b514(Unk020f4724B *a, s32 *b);
Unk020f4724B *func_0207eb30(Unk020f4724B *a, s32 *b);
Unk020f4724B *func_02080748(Unk020f4724B *a, s32 *b);
Unk020f4724B *func_0207fc68(Unk020f4724B *a, s32 *b);
void func_02070808(MenuMgr *a, s32 b);
void func_02070814(MenuMgr *a, s32 b);
void func_02070820(MenuMgr *a, s32 b);
void func_0207082c(MenuMgr *a, s32 b);
void func_02070838(MenuMgr *a);
void func_0207085c(MenuMgr *a);
void func_02070878(MenuMgr *a, s32 b);
void func_02070884(MenuMgr *a, s32 b);
void func_0207089c(MenuMgr *a, s32 b, s32 c);
int func_020708b0(MenuMgr *a);
int func_020708cc(MenuMgr *a, s32 b, s32 c);
int func_020708f0(MenuMgr *a);
int func_02070920(MenuMgr *a);
void func_02070950(MenuMgr *a);
int func_02070968(MenuMgr *a);
void func_020709c4(MenuMgr *a, s32 b);
void func_020709e4(MenuMgr *a, s32 b, s32 c, s32 d, u8 e);
void func_02070a8c(MenuMgr *a, s32 b, s32 c, s32 d, u8 e);
void func_02070aac(MenuMgr *a, s32 b, s32 c, s32 d, u8 e);
void func_02070bfc(MenuMgr *a);
void func_02070c4c(MenuMgr *a, s32 b);
void func_02070c74(MenuMgr *a, s32 b);
void func_02070c90(MenuMgr *a, s32 b, s32 *c);
void func_02070fc4(MenuMgr *a, s32 b);

struct Unk020737c8D {
    /* 00 */ u32 mUnk_00;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ u8 pad_0c[0x13];
    /* 1f */ u8 mUnk_1f;
    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 pad_21[0x1];
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 pad_23[0x1];
};

class Unk020737c8C {
public:
    virtual void vfunc_0();
    virtual void vfunc_1(s32 a);
    virtual void vfunc_2(s32 a);
};
