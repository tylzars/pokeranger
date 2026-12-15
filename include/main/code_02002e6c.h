#pragma once

#include "types.h"

struct Unk02002e6cA {
    virtual void vfunc_00();
};

struct Unk02002e6cB {
    /* 0x000 */ u8 pad_000[0x464];
    /* 0x464 */ Unk02002e6cA *mUnk_464;
};

void func_02002e6c(void *a, Unk02002e6cB *b);
