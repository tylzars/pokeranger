#pragma once

#include "types.h"
#include "Sprite/billboard_anim_restart.h"

inline void *operator new(unsigned long, void *place) {
    return place;
}

inline void *operator new[](unsigned long, void *place) {
    return place;
}

struct BillboardPool {
    BillboardPool();
    ~BillboardPool();

    /* 0x00 */ u32 mUsedMask[2];
    /* 0x08 */ Billboard mBillboards[32];
};

Billboard *AllocBillboard(BillboardPool *pool);
