#pragma once

#include "types.h"
#include "main/code_02003260.h"

struct Unk02002e6cA {
    virtual void vfunc_00();
};

struct Unk02002e6cB {
    /* 0x000 */ u8 pad_000[0x418];
    /* 0x418 */ u32 mUnk_418;
    /* 0x41c */ u8 pad_41c[0x48];
    /* 0x464 */ Unk02002e6cA *mUnk_464;
};

void func_02002e6c(void *a, Unk02003260A *b);
