#pragma once

#include "types.h"
#include "main/code_020b4fb0.h"

struct Unk02064694 {
    /* 0x00 */ u8 pad_00[8];
    /* 0x08 */ Unk020b4f84 mUnk_08;
};

u8 *FindDataEntryByName(Unk02064694 *file, const char *name);
