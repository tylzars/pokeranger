#pragma once

#include "types.h"

struct MenuMgr;

typedef struct Unk020701d0 {
    /* 00 */ u8 pad_00[0xa8];
    /* a8 */ void *mUnk_a8;
} Unk020701d0;

void func_020701d0(MenuMgr *p, s32 q, s32 r);
