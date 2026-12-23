#include "main/code_02065244.h"
#include "main/code_020654c4.h"
#include "main/code_02065688.h"

#pragma thumb off

void RequestHitAreaRemoval(HitAreaList *list, HitArea *area) {
    area->mFlags = HIT_AREA_FLAG_REMOVAL_REQUESTED;
}

void SetHitAreaEnabled(HitAreaList *list, s32 areaId, BOOL enabled) {
    HitArea *area = FindHitArea(list, areaId);
    if (area == NULL) {
        return;
    }
    if (enabled != 0) {
        area->mFlags |= HIT_AREA_FLAG_ENABLED;
    } else {
        area->mFlags &= ~HIT_AREA_FLAG_ENABLED;
    }
}

// Also returns the areas flagged for removal to the free list.
void UpdateHitAreas(HitAreaPool *pool) {
    HitArea *area;
    HitArea *next;
    for (area = pool->mActiveList.mHead; area != NULL; area = area->mNext) {
        CollideHitAreaWithLater(area, pool);
    }

    HitAreaList *activeList;
    activeList = &pool->mActiveList;
    HitAreaList *freeList = &pool->mFreeList;
    HitArea *current = activeList->mHead;
    while (current != NULL) {
        next = current->mNext;
        if ((current->mFlags & HIT_AREA_FLAG_REMOVAL_REQUESTED) != 0) {
            RequestHitEffectFinish(current);
            UnlinkHitArea(current, &pool->mActiveList);
            LinkHitArea(current, &pool->mFreeList);
        }
        current = next;
    }
}
