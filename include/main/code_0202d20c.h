#pragma once

#include "types.h"
#include "main/code_02003260.h"
#include "main/code_02040018.h"
#include "main/code_020346f0.h"
#include "main/unk_types.h"

class Unk0202d20cB {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2(UnkStruct_020346f0 *a);
};

class Unk0202d20cC {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual void vfunc_5();
};

struct Unk0202d20cE {
    UnkStruct_02013910 mUnk_00[1];
};

Unk02003260A *func_0202d20c(Unk02003260A *p, Unk02040018S *b, Unk02040018E *c);

// Declared here until the code that defines them is added.
extern "C" {
void func_0202cd68(UnkStruct_020346f0 *a, s32 b);
void func_0203c3c8(UnkStruct_020346f0 *a);
}
