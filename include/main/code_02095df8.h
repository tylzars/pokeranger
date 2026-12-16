#pragma once

#include "types.h"
#include "main/code_02095d48.h"
#include "main/code_02095ff4.h"
#include "main/code_020b5214.h"

class Unk02095df8 {
public:
    virtual s32 func_v0();

    /* 0x04 */ Unk02095d48B *mUnk_04;
    /* 0x08 */ Unk02095d48B *mUnk_08;
    /* 0x0c */ Unk020b5214 mUnk_0c;
    /* 0x1c */ Unk020b5214 mUnk_1c;
    /* 0x2c */ Unk020b5214 mUnk_2c;
};

void func_02095df8(Unk02095df8 *a, Unk02095d48B *b);
Unk02095ff4B *func_02095e3c(Unk02095df8 *a, signed char *b, s32 c, u32 d);
