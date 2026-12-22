#pragma once

#include "types.h"
#include "main/code_020027b8.h"
#include "main/hsn.h"

class UnkStruct_020346f0;

void func_0202cd68(UnkStruct_020346f0 *a, s32 b);
void func_0202cbec(UnkStruct_020346f0 *a);
void func_0202cb30(UnkStruct_020346f0 *a, s32 b, s32 c);

struct Unk02003260A;
class Unk02040018E;
struct Unk02040018S;

class Unk0202d20cB {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2(UnkStruct_020346f0 *a);
};

struct Unk0202d20cE {
    MapFgmHandle mUnk_00[1];
};

class Pokemon;

extern HSN::ObjLink<Pokemon> *data_020f3994;
extern HSN::ObjLink<Pokemon> *data_020f3998;

extern s32 data_020f3990;
