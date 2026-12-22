#pragma once

#include "types.h"

typedef struct Unk020d93dc {
    /* 00 */ void *mUnk_00;
    /* 04 */ u8 mUnk_04[4];
    /* 08 */ void (*mUnk_08)(void *a, s32 b);
} Unk020d93dc;

extern "C" void __end__catch(Unk020d93dc *p);
