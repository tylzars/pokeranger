#pragma once

#include "types.h"

struct Unk02003260A;
struct Unk02003260C;
struct Unk020fb90c;
class UnkStruct_02007bc4;
class UnkStruct_020346f0;
class UnkStruct_0210b9d8;

s32 func_ov002_02108820(s32 a);
s32 func_ov002_02108898(s32 a);
void func_ov002_021088dc(s32 a);
UnkStruct_02007bc4 *func_ov002_0210893c(Unk02003260C *a);
void func_ov002_02108994(s32 a, Vec3 b, u8 c, u8 d);
void func_ov002_021089dc(s32 a, Unk02003260A *b);
s32 func_ov002_02108aac(s32 a);
void func_ov002_02108adc(s32 a);
void func_ov002_02108b20(s32 a, Vec3 *b);
void func_ov002_02108b70(s32 a, Vec3 *b);
void func_ov002_02108bc0(s32 a);
void func_ov002_02108cb0(s32 a, u8 b);
void func_ov002_02108cdc(s32 a, Vec3 *b);
void func_ov002_02108d70(s32 a, Unk02003260A *b);
void func_ov002_02108e14(Unk020fb90c *a, s32 b);
void func_ov002_02108e3c(Unk020fb90c *a, u32 b);

class Unk02108820B {
public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual Unk02003260A *vfunc_0c();
};

s32 func_ov002_02108fe0(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c);
s32 func_ov002_021090c4(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c);

struct Unk02108820C {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

s32 func_ov002_02109194(UnkStruct_0210b9d8 *a, s32 b, Unk02108820C *c, Unk02108820B *d);
s32 func_ov002_02109f14(UnkStruct_0210b9d8 *a, s32 b, Unk02108820C *c, Unk02108820B *d);
s32 func_ov002_021092a0(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c);
s32 func_ov002_02109314(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c);
s32 func_ov002_02109318(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c);
s32 func_ov002_0210931c(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c);
s32 func_ov002_021093d4(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c);
s32 func_ov002_02109408(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c);
s32 func_ov002_0210940c(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c);
s32 func_ov002_021094b8(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c);
s32 func_ov002_021094d4(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c);
s32 func_ov002_0210955c(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c);
s32 func_ov002_02109684(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c);
s32 func_ov002_021098f0(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c);
