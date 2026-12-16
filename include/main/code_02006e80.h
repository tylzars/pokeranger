#pragma once

#include "types.h"
#include "main/code_02007048.h"

inline void *operator new(unsigned long, void *p) {
    return p;
}

inline void *operator new[](unsigned long, void *p) {
    return p;
}

struct Unk02006e80 {
    /* 0x00 */ u32 mUnk_00[2];
    /* 0x08 */ Unk02007048 mUnk_08[1];
};

Unk02007048 *func_02006e80(Unk02006e80 *a);
