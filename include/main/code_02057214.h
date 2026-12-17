#pragma once

#include "types.h"
#include "main/code_02003260.h"
#include "main/code_02058450.h"
#include "main/code_02048acc.h"

struct Unk02057214B {
    /* 00 */ u8 pad_00[0x3c];
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
};

// Declared here until the code that defines them is added.
s32 func_01ffc280(Unk02058450E *a, Vec3 *b, s32 c);

s32 func_02057214(Unk02058450E *a, Vec3 *b);
u8 func_02057304(Unk02058450E *a, s32 b);
Vec3 func_02057314(Unk02058450E *a, Vec3 *b, s32 c);
u8 func_02057610(Unk02058450E *a, s32 b);
s32 func_02057620(Unk02058450E *a, s32 b);
s32 func_02057630(Unk02058450E *a, s32 b);
Vec3 func_02057640(Unk02057214B *a);
s32 func_02057684(Unk02058450E *a);
s32 func_0205768c(void *a, Vec3 *b, Vec3 *c, Vec3 *d);
s32 func_02057738(void *a, Vec3 *b, Vec3 *c, Vec3 *d);
s32 func_0205777c(void *a, Vec3 *b, Vec3 *c, Vec3 *d);
s32 func_02057b54(Unk02058450E *a, Vec3 *b, s32 c, s32 d);
s32 func_02057b8c(Vec3 *a);
s32 func_02057c68(Vec3 *a);
s32 func_02057d9c(Vec3 *a, s32 b);
s32 func_02057db0(Vec3 *a);
s32 func_02057dcc(Vec3 *a);
u16 *func_02057f00(Vec3 *a);
