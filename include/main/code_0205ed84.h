#pragma once

#include "types.h"
#include "main/code_020519cc.h"

struct Unk0205ed84B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

struct Unk0205ed84C {
    /* 00 */ Unk0205ed84B *mUnk_00;
    /* 04 */ Unk0205ed84C *mUnk_04;
    /* 08 */ Unk0205ed84C *mUnk_08;
};

struct Unk0205ed84G {
    /* 00 */ Unk0205ed84B *mUnk_00;
};

struct Unk0205ed84H {
    /* 00 */ Unk0205ed84C **mUnk_00;
    /* 04 */ UnkStruct_020519cc *mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
};

struct Unk0205ed84 {
    /* 00 */ Unk0205ed84H *mUnk_00;
    /* 04 */ Unk0205ed84C *mUnk_04;
    /* 08 */ Unk0205ed84B *mUnk_08;
    /* 0c */ UnkStruct_020519cc *mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ u32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ Vec3 mUnk_38;
};

// Declared here until the code that defines them is added.
void func_020b187c(Vec3 *a, Unk0205ed84B *b, s32 c);
void func_020b1b08(Vec3 *a, Unk0205ed84B *b, s32 c);
void func_020b1dd8(Vec3 *a, Unk0205ed84B *b, s32 c);

void func_0205ed84(Unk0205ed84 *a, s32 b);
Unk0205ed84C *func_0205eda8(Unk0205ed84 *a);
Vec3 *func_0205ee28(Unk0205ed84 *a);
void func_0205ee84(Unk0205ed84 *a, s32 b);
void func_0205ef9c(Unk0205ed84 *a, Vec3 *b);
Unk0205ed84 *func_0205efb0(Unk0205ed84 *a, UnkStruct_020519cc *b);
void func_0205f058(Unk0205ed84G *a, s32 b, s32 c, Vec3 *d);
void func_0205f118(Unk0205ed84G *a, s32 b, Unk0205ed84B *c);
void func_0205f170(Unk0205ed84H *a, UnkStruct_020519cc *b);
void func_0205f1f0(Unk0205ed84C *a, s32 b, s32 c, s32 d, s32 e);
void func_0205f26c(Unk0205ed84B *a, s32 b, s32 c, s32 d, s32 e);
