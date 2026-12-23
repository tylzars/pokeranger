#pragma once

#include "types.h"
#include "main/code_02064694.h"

struct Unk02064420 {
    /* 0x00 */ Unk02064694 *mFile;
};

u8 *FindDataFileRefEntry(Unk02064420 *ref, const char *name);
