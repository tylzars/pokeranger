#pragma once

#include "types.h"

struct Unk020646a0 {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ void *mData;
};

Unk020646a0 *DestroyDataFile(Unk020646a0 *node);
