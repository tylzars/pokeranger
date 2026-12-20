#pragma once

#include "types.h"
#include "swi_runtime_support_4.h"

typedef struct Unk020d9978C {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ void (*mUnk_08)(void *, s32);
} Unk020d9978C;

void func_020d9978(Unk020da588D *a, Unk020da588B *b, u8 *c);
