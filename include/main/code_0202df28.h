#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020346f0.h"
#include "main/code_020655e0.h"
#include "main/code_0206549c.h"
#include "main/code_02003260.h"
#include "main/code_0200889c.h"

class Unk0202e094B {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual Vec3 *vfunc_4();

    /* 04 */ u8 mUnk_04;
};

void func_0202e094(UnkStruct_020346f0 *a, Unk0202e094B *b);
s32 func_0202dfa0(UnkStruct_020346f0 *a);
void func_0202df94(UnkStruct_020346f0 *a, Unk0206549c *b);
void func_0202df28(UnkStruct_020346f0 *a, Unk020655e0 *b, UnkStruct_020346f0 *c);
