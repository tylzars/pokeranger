#pragma once

#include "types.h"
#include "main/unk_types.h"

struct Unk02026558 {
    /* 0x0000 */ u8 pad_0000[0xe1f8];
    /* 0xe1f8 */ s32 mUnk_e1f8;
};

u32 func_02026558(Unk02026558 *a);
