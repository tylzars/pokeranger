#pragma once

#include "types.h"

struct Unk02003260A;
struct PolygonEffect;
struct Unk02067cf4;
struct Unk020698d4_R;
struct Unk020f46b0;

struct Unk02066ea4B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c_0 : 4;
    /* 0c */ u8 mUnk_0c_4 : 4;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u8 pad_10[0x2];
    /* 12 */ u16 mUnk_12;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u8 pad_16[0x2];
    /* 18 */ s16 mUnk_18;
    /* 1a */ u8 pad_1a;
    /* 1b */ u8 mUnk_1b;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20[4];
};

struct Unk02066ea4C {
    /* 00 */ u16 mUnk_00;
};

struct Unk02066ea4E {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
};

struct Unk02066ea4D {
    /* 00 */ u8 pad_00[0x48];
    /* 48 */ u16 mUnk_48[4];
    /* 50 */ Unk02066ea4E mUnk_50[16];
};

extern const char *data_020e83ec[];
extern const char *data_020e8410[];

u32 func_02066ef0(Unk020f46b0 *a, s32 b);
void func_02066efc(Unk020f46b0 *a);
void func_02066f78(Unk020f46b0 *a, s32 b, u32 *c, u32 *d);
void func_02067118(Unk020f46b0 *a);
void func_02067164(Unk020f46b0 *a);
void func_020671b0(Unk020f46b0 *a);
void *func_020671e4(PolygonEffect *a);

void func_02067214(Unk02067cf4 *a, Unk020f46b0 *b, Vec3 *c, Vec3 *d, u8 e, s16 f, Unk02003260A *g, s32 h, u16 i, s32 j,
                   s32 k, s32 l, s32 m);

void func_02067418(Unk02067cf4 *a, Unk020f46b0 *b, Unk02003260A *c, s32 d);
void func_0206763c(Unk02067cf4 *a, Unk020f46b0 *b, Unk02003260A *c, s32 d);

extern s32 data_020e826c;
