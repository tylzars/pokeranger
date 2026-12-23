#include "main/code_020654c4.h"
#include "main/code_0206572c.h"
#include "main/code_02064a28.h"
#include "main/code_02065328.h"
#include "itcm/code_01ffe930.h"

#pragma thumb off

HitArea *GetNextHitArea(HitArea *area) {
    return area->mNext;
}

void CollideHitAreaWithLater(HitArea *area, HitAreaPool *pool) {
    HitArea *other;
    if ((area->mTargetMask & 0x40) == 0) {
        return;
    }
    if (area->mHitCallback == NULL) {
        return;
    }
    for (other = area->mNext; other != NULL; other = other->mNext) {
        if ((other->mFlags & 1) == 0) {
            continue;
        }
        if ((other->mTargetMask & 0x40) == 0) {
            continue;
        }
        if (DoShapesOverlap(other, area) == 0) {
            continue;
        }
        if (other->mHitCallback != NULL) {
            other->mHitCallback(other, area);
        }
        if ((area->mFlags & 1) != 0) {
            area->mHitCallback(area, other);
        }
    }
}

HitAreaPool::HitAreaPool() {
    s32 i;
    HitArea *p;
    mActiveList.mHead = NULL;
    mFreeList.mHead = NULL;
    p = &mAreas[0];
    do {
        InitHitArea(p);
        p++;
    } while (p != &mAreas[HIT_AREA_COUNT]);
    gLastHitAreaId = 0;
    for (i = 0; i < HIT_AREA_COUNT; i++) {
        LinkHitArea(&mAreas[i], &mFreeList);
    }
}
