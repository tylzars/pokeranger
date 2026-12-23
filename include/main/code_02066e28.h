#pragma once

#include "types.h"
#include "main/code_02007354.h"
#include "main/code_02003260G.h"
#include "main/code_0206a318.h"

struct Unk020f46b0;

void func_02066e70(Unk020f46b0 *a);

struct PolygonEffect : public ZSort {
    PolygonEffect();
    virtual ~PolygonEffect() {}
    virtual Vec3 *vfunc_08();
    virtual void vfunc_0c();

    /* 030 */ s32 mId;
    /* 034 */ u8 mPresent;
    /* 035 */ u8 mKind;
    /* 036 */ u8 mDepthLayer;
    /* 037 */ u8 pad_037;
    /* 038 */ u16 mLifeTimer;
    /* 03a */ u8 pad_03a[2];
    /* 03c */ u32 mUnk_3c;
    /* 040 */ s32 mUnk_40;
    /* 044 */ s32 mUnk_44;
    union {
        /* 048 */ s32 mUnk_48;
        /* 048 */ u16 mUnk_48_h[2];
    };
    /* 04c */ s32 mUnk_4c;
    /* 050 */ Vec3 mUnk_50;
    /* 05c */ Vec3 mUnk_5c;
    /* 068 */ Vec3 mUnk_68;
    /* 074 */ Vec3 mUnk_74;
    /* 080 */ Vec3 mUnk_80;
    /* 08c */ Vec3 mUnk_8c;
    /* 098 */ u8 pad_098[0x18];
    /* 0b0 */ u8 mUnk_b0;
    /* 0b1 */ u8 pad_0b1[3];
    /* 0b4 */ s32 mUnk_b4[4];
    /* 0c4 */ u8 pad_0c4[0x6c];
    /* 130 */ Unk0206a318C mUnk_130;
    /* 138 */ Unk02003260G mUnk_138;
};

PolygonEffect *func_02066ea4(PolygonEffect *p, s32 q);

struct Unk02003260A;
struct PolygonEffect;
struct PolygonEffectRef;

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

u32 func_02066ef0(Unk020f46b0 *a, s32 b);
void func_02066efc(Unk020f46b0 *a);
void func_02066f78(Unk020f46b0 *a, s32 b, u32 *c, u32 *d);
void func_02067118(Unk020f46b0 *a);
void func_02067164(Unk020f46b0 *a);
void func_020671b0(Unk020f46b0 *a);

void func_02067214(PolygonEffectRef *a, Unk020f46b0 *b, Vec3 *c, Vec3 *d, u8 e, s16 f, Unk02003260A *g, s32 h, u16 i,
                   s32 j, s32 k, s32 l, s32 m);

void func_02067418(PolygonEffectRef *a, Unk020f46b0 *b, Unk02003260A *c, s32 d);
void func_0206763c(PolygonEffectRef *a, Unk020f46b0 *b, Unk02003260A *c, s32 d);

extern s32 data_020e826c;
