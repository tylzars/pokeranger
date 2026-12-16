#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_0201b174.h"
#include "main/code_0201c184.h"
#include "main/code_02003260.h"
#include "main/code_02040018.h"

struct Unk0201b854A {
    /* 0x0000 */ u8 pad_0000[0x1544];
    /* 0x1544 */ u32 mUnk_1544[32];
    /* 0x15c4 */ u32 mUnk_15c4[32];
};

struct Unk0201b854D {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u16 mUnk_06;
    /* 0x08 */ u8 pad_08[0x20];
    /* 0x28 */ Unk0201c184 mUnk_28;
    /* 0x34 */ Unk0201c184 mUnk_34;
    /* 0x40 */ Unk0201c184 mUnk_40;
    /* 0x4c */ Unk0201c184 mUnk_4c;
};

struct Unk0201b854E {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ Unk0201b854D *mUnk_18;
    /* 0x1c */ u8 pad_1c[0xc];
    /* 0x28 */ u16 mUnk_28;
};

struct Unk0201b854G {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 mUnk_18;
};

extern u8 data_020e5310[];
extern u8 data_020e532c[];
extern u8 data_020e533c[];

// Declared here until the code that defines them is added.
s32 func_02057d9c(Vec3 *a, s32 b);
s32 func_0201bf74(Unk02003260A *a, Unk0201b854D *b, Vec3 *c, Vec3 *d);

void func_0201b854(Unk0201b174 *a);
void func_0201b8c0(Unk0201b174 *a);
Unk0201b174 *func_0201b900(Unk0201b174 *a);
Unk0201b174 *func_0201b944(Unk0201b174 *a);
void func_0201ba6c(Unk0201b174 *a, Unk0201b854A *b);
void func_0201baa4(Unk0201b174 *a);
Vec3 func_0201bac8(Unk02040018E *a);
s32 func_0201bc7c(Unk02003260A *a, s32 b, Unk02040018E *c, Vec3 *d);
s32 func_0201bd74(Unk02003260A *a, s32 b, Unk02040018E *c, Vec3 *d, Vec3 *e, s32 f);
BOOL func_0201bf2c(void *a, Unk0201b854D *b);
