#pragma once

#include "types.h"

class CollCommon;

struct Unk020649b8 {
    /* 00 */ CollCommon *mUnk_00;
};

void NopCollCommon();
s32 GetDefaultCollisionExtent();
void func_020649c4(Unk020649b8 *list);
