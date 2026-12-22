#pragma once

#include "types.h"

struct PolygonEffect;

typedef struct Unk02067cf4 {
    /* 00 */ struct PolygonEffect *mUnk_00;
    /* 04 */ s32 mUnk_04;
} Unk02067cf4;

void func_02067cf4(Unk02067cf4 *ref, PolygonEffect *effect);
