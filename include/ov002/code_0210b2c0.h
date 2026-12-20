#pragma once

#include "types.h"
#include "ov002/unk_types.h"
#include "ov002/code_020fb90c.h"
#include "main/code_02003260.h"
#include "main/code_02007bc4.h"
#include "ov002/code_020ff9c8.h"
#include "ov002/code_02105fa8.h"

extern s32 data_ov002_0210c520;
extern s32 data_ov002_0210c524;
extern s32 data_ov002_0210c528;
extern s32 data_ov002_0210caa8;

class Unk0210b404B {
public:
    virtual void func_v0();
    virtual void func_v1();
    virtual void func_v2();
    virtual void func_v3();
    virtual s32 func_v4();
};

struct Unk0210b870B {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
};

void func_ov002_0210b2c0();
s32 func_ov002_0210b2fc(UnkStruct_0210b9d8 *a, s32 b);
void func_ov002_0210b31c(UnkStruct_0210b9d8 *a, s32 b);
void func_ov002_0210b338(UnkStruct_0210b9d8 *a, s32 b, s32 c, Unk02003260A *d, u8 e);
s32 func_ov002_0210b364(void *a, s32 b, s32 c, Unk02003260A *d);
s32 func_ov002_0210b37c(UnkStruct_0210b9d8 *a, Unk020fb90cC *b);
s32 func_ov002_0210b3a0(UnkStruct_0210b9d8 *a, Unk02092d04E *b);
s32 func_ov002_0210b3c8(UnkStruct_0210b9d8 *a, s32 b, Vec3 *c, Unk0210b404B *d);
s32 func_ov002_0210b404(UnkStruct_0210b9d8 *a, s32 b, Vec3 *c, Unk0210b404B *d);
void func_ov002_0210b4c0(UnkStruct_0210b9d8 *a);
void func_ov002_0210b4f8(UnkStruct_0210b9d8 *a);
void func_ov002_0210b530(UnkStruct_0210b9d8 *a);
void func_ov002_0210b55c(UnkStruct_0210b9d8 *a, Unk02014c24 *b);
void func_ov002_0210b598(UnkStruct_0210b9d8 *a);
void func_ov002_0210b5e0(UnkStruct_0210b9d8 *a);
void func_ov002_0210b6a0(UnkStruct_0210b9d8 *a, s32 b, s32 c);
void func_ov002_0210b6f4(UnkStruct_0210b9d8 *a, s32 b, s32 c);
void func_ov002_0210b710(UnkStruct_0210b9d8 *a);
void func_ov002_0210b7a8(UnkStruct_0210b9d8 *a, s32 b);
void func_ov002_0210b854(UnkStruct_0210b9d8 *a, s32 b, s32 c);
void func_ov002_0210b870(UnkStruct_0210b9d8 *a, s32 b, s32 c);
void func_ov002_0210b8cc(UnkStruct_0210b9d8 *a, Unk02014c24 *b);
void func_ov002_0210c0a4();
s32 func_ov002_0210c0d4(UnkStruct_0210b9d8 *a);
void func_ov002_0210c0f4(UnkStruct_0210b9d8 *a);
s32 func_ov002_0210c2a8(UnkStruct_0210b9d8 *a, s32 b, s32 c, s32 d, s32 e);
