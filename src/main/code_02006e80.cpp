#include "main/code_02006e80.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_02002274.h"
#include "main/code_020b62ac.h"

BillboardPool *gBillboardPool;

#pragma thumb off

inline Billboard::Billboard() {
    ConstructTextureVram(&mTexture);
    InitPaletteBlend(&mPaletteBlend);
    InitAnimPlayer(&mAnim);
    InitBillboard(this);
}

Billboard *AllocBillboard(BillboardPool *pool) {
    s32 i = 0;
    s32 slot;
    u32 bits;
    Billboard *billboard;
    while (i < 2) {
        if (pool->mUsedMask[i] != -1) {
            break;
        }
        i++;
    }
    slot = i * 32;
    bits = pool->mUsedMask[i];
    while ((bits & 1) != 0) {
        bits >>= 1;
        slot++;
    }
    pool->mUsedMask[slot >> 5] |= 1 << (slot % 32);
    billboard = new (&pool->mBillboards[slot]) Billboard;
    return billboard;
}
