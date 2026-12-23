#pragma once

#include "types.h"
#include "main/code_02007048.h"

inline void *operator new(unsigned long, void *p) {
    return p;
}

inline void *operator new[](unsigned long, void *p) {
    return p;
}

struct BillboardPool {
    BillboardPool();
    ~BillboardPool();

    /* 0x00 */ u32 mUnk_00[2];
    /* 0x08 */ Billboard mUnk_08[32];
};

Billboard *AllocBillboard(BillboardPool *pool);
