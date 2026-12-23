#include "main/code_02065244.h"
#include "main/code_020654c4.h"
#include "main/code_02065688.h"

#pragma thumb off

void RequestHitAreaRemoval(HitAreaList *list, HitArea *area) {
    area->mFlags = 4;
}

void SetHitAreaEnabled(HitAreaList *list, s32 areaId, s32 enabled) {
    HitArea *area = FindHitArea(list, areaId);
    if (area == NULL) {
        return;
    }
    if (enabled != 0) {
        area->mFlags |= 1;
    } else {
        area->mFlags &= ~1;
    }
}

// Also returns the areas flagged for removal to the free list.
void UpdateHitAreas(HitAreaPool *pool) {
    HitArea *area;
    HitArea *next;
    for (area = (&pool->mActiveList)->mHead; area != NULL; area = area->mNext) {
        CollideHitAreaWithLater(area, pool);
    }

    HitAreaList *activeList;
    activeList = &pool->mActiveList;
    HitAreaList *freeList = &pool->mFreeList;
    HitArea *current = activeList->mHead;
    while (current != NULL) {
        next = current->mNext;
        if ((current->mFlags & 4) != 0) {
            RequestHitEffectFinish((Unk020655e0 *) current);
            UnlinkHitArea(current, &pool->mActiveList);
            LinkHitArea(current, &pool->mFreeList);
        }
        current = next;
    }
}
