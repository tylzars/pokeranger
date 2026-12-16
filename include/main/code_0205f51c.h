#pragma once

#include "types.h"

class Unk0205f51cV {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual void vfunc_5(int a);

    /* 04 */ u8 mUnk_04[0x34];
};

struct Unk0205f51cC {
    /* 00 */ u8 pad_00[0xd];
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11[0x4];
    /* 15 */ u8 mUnk_15;
    /* 16 */ u8 mUnk_16;
};

struct Unk0205f51cB {
    /* 0000 */ u8 pad_0000[0x1a68];
    /* 1a68 */ Unk0205f51cC *mUnk_1a68;
};

struct Unk0205f51c {
    /* 000 */ u8 pad_000[0x4c];
    /* 04c */ Unk0205f51cB *mUnk_04c;
    /* 050 */ u8 pad_050[0x1f4];
    /* 244 */ Unk0205f51cV mUnk_244;
    /* 27c */ u8 mUnk_27c;
    /* 27d */ u8 pad_27d[0x11];
    /* 28e */ u8 mUnk_28e;
    /* 28f */ u8 mUnk_28f;
    /* 290 */ s32 mUnk_290;
    /* 294 */ s32 mUnk_294;
    /* 298 */ s32 mUnk_298;
    /* 29c */ s32 mUnk_29c;
    /* 2a0 */ u8 pad_2a0[4];
    /* 2a4 */ Unk0205f51cV mUnk_2a4;
    /* 2dc */ u8 mUnk_2dc;
    /* 2dd */ u8 mUnk_2dd;
    /* 2de */ u8 pad_2de[0x10];
    /* 2ee */ u8 mUnk_2ee;
    /* 2ef */ u8 mUnk_2ef;
    /* 2f0 */ s32 mUnk_2f0;
    /* 2f4 */ s32 mUnk_2f4;
    /* 2f8 */ s32 mUnk_2f8;
    /* 2fc */ s32 mUnk_2fc;
    /* 300 */ u8 pad_300[4];
    /* 304 */ Unk0205f51cV mUnk_304;
    /* 33c */ u8 mUnk_33c;
    /* 33d */ u8 pad_33d[0x11];
    /* 34e */ u8 mUnk_34e;
    /* 34f */ u8 mUnk_34f;
    /* 350 */ s32 mUnk_350;
    /* 354 */ s32 mUnk_354;
    /* 358 */ s32 mUnk_358;
    /* 35c */ s32 mUnk_35c;
    /* 360 */ u8 pad_360[4];
    /* 364 */ Unk0205f51cV mUnk_364;
    /* 39c */ u8 mUnk_39c;
    /* 39d */ u8 pad_39d[0x11];
    /* 3ae */ u8 mUnk_3ae;
    /* 3af */ u8 mUnk_3af;
    /* 3b0 */ s32 mUnk_3b0;
    /* 3b4 */ s32 mUnk_3b4;
    /* 3b8 */ s32 mUnk_3b8;
    /* 3bc */ s32 mUnk_3bc;
};

void func_0205f51c(Unk0205f51c *a, Vec3 *b);
void func_0205f588(Unk0205f51c *a, Vec3 *b);
void func_0205f5f4(Unk0205f51c *a, Vec3 *b);
void func_0205f68c(Unk0205f51c *a, Vec3 *b);
