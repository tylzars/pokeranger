#pragma once

#include "types.h"
#include "main/code_02007330.h"

u32 *InitPolygonAttr(u32 *attr);

struct Unk02007340B {
    Unk02007340B() {
        InitPolygonAttr(mUnk_00);
    }

    /* 00 */ u32 mUnk_00[7];
};
