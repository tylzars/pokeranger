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
    if ((area->mTargetMask & HIT_AREA_TARGET_HIT_AREA) == 0) {
        return;
    }
    if (area->mHitCallback == NULL) {
        return;
    }
    for (other = area->mNext; other != NULL; other = other->mNext) {
        if ((other->mFlags & HIT_AREA_FLAG_ENABLED) == 0) {
            continue;
        }
        if ((other->mTargetMask & HIT_AREA_TARGET_HIT_AREA) == 0) {
            continue;
        }
        if (DoShapesOverlap(other, area) == FALSE) {
            continue;
        }
        if (other->mHitCallback != NULL) {
            other->mHitCallback(other, area);
        }
        if ((area->mFlags & HIT_AREA_FLAG_ENABLED) != 0) {
            area->mHitCallback(area, other);
        }
    }
}

HitAreaPool::HitAreaPool() {
    s32 i;
    gLastHitAreaId = 0;
    for (i = 0; i < HIT_AREA_COUNT; i++) {
        LinkHitArea(&mAreas[i], &mFreeList);
    }
}
