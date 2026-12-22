#include "main/code_02044bd4.h"

void FillTrail(Unk02044bd4 *chain, Vec3 *point) {
    u32 i;
    for (i = 0; i < 32; i++) {
        chain->mTrailPoints[i] = *point;
    }
}

void PushTrailPoint(Unk02044bd4 *chain, Vec3 *point) {
    if (chain->mTrailHead < 31) {
        chain->mTrailHead++;
    } else {
        chain->mTrailHead = 0;
    }
    chain->mTrailPoints[chain->mTrailHead] = *point;
}

// Writes the point as the oldest entry of the ring.
void PushOldestTrailPoint(Unk02044bd4 *chain, Vec3 *point) {
    chain->mTrailPoints[chain->mTrailHead] = *point;
    if (chain->mTrailHead == 0) {
        chain->mTrailHead = 31;
    } else {
        chain->mTrailHead--;
    }
}

Vec3 *func_02044bf0(Unk02044bd4 *chain, u32 stepsBack) {
    s32 slot;
    if (chain->mTrailHead < stepsBack) {
        stepsBack &= 31;
    }
    slot = chain->mTrailHead - stepsBack;
    if (slot < 0) {
        slot += 32;
    }
    return &chain->mTrailPoints[slot];
}

Vec3 *func_02044bd4(Unk02044bd4 *chain) {
    u32 slot;
    if (chain->mTrailHead == 31) {
        slot = 0;
    } else {
        slot = chain->mTrailHead + 1;
    }
    return &chain->mTrailPoints[slot];
}
