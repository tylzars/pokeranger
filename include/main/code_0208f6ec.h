#pragma once

#include "types.h"
#include "main/code_0208fc40.h"

class TouchShadowObj;

class Unk0208f6ecB : public TouchObj {
public:
    /* 6c */ s32 mUnk_6c;
    /* 70 */ Obj *mUnk_70;
    /* 74 */ u8 pad_74[0x4];
    /* 78 */ u8 mUnk_78;
    /* 79 */ u8 pad_79[2];
    /* 7b */ u8 mUnk_7b;
    /* 7c */ u8 mUnk_7c;
    /* 7d */ u8 pad_7d[3];
    /* 80 */ TouchShadowObj *mUnk_80;
};

struct Unk0208f6ec {
    /* 000 */ u8 pad_000[0xc24];
    /* c24 */ Unk0208f6ecB mUnk_0c24;
};

void func_0208f6ec(Unk0208f6ec *a, s32 b, s32 c, s32 d, signed char e);
