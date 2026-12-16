#pragma once

#include "types.h"
#include "main/code_020b56d0.h"
#include "main/code_02007558.h"

struct Unk020b62ac {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ Unk020b56d0B *mUnk_04;
    /* 0x08 */ Unk020b56d0B *mUnk_08;
};

u32 func_020b62ac(Unk020b62ac *a, u32 b, u32 c);
