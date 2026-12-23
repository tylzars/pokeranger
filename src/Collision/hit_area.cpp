#include "Collision/hit_area.h"
#include "Collision/hit_area_ctor.h"
#include "Collision/shape_init.h"
#include "Collision/hit_area_find.h"
#include "Collision/hit_area_effect_stop.h"
#include "Effect/active_effect_stop.h"
#include "Collision/hit_area_effect_finish.h"
#include "Effect/effect_control_dtor.h"
#include "Collision/hit_area_effect_frames.h"
#include "Collision/hit_area_effect_id.h"
#include "Collision/hit_area_owner_call.h"
#include "Collision/hit_area_effect_bonus.h"
#include "Collision/hit_area_pool.h"
#include "Collision/shape_refresh_and_pushing.h"
#include "Collision/hit_area_add.h"
#include "Graphics/line_scroll_and_shape_overlap.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Runtime/memory_clear.h"
#include "Character/character_handle_set.h"
#include "Collision/hit_area_remove_by_serial.h"

#pragma thumb off

HitArea::HitArea() {
    InitCollisionShape(this);
    mOwner.mCharacter = NULL;
    mEffect = NULL;
    mPrev = NULL;
    mNext = NULL;
    mHitCallback = NULL;
    mFlags = 0;
    mTargetMask = 0;
    mStrength = 0;
    mKindBits = 0;
    mSerial = 0;
}

void LinkHitArea(HitArea *area, HitAreaList *list) {
    if (list->mHead != NULL) {
        list->mHead->mPrev = area;
        area->mNext = list->mHead;
    } else {
        area->mNext = NULL;
    }
    area->mPrev = NULL;
    list->mHead = area;
}

void UnlinkHitArea(HitArea *area, HitAreaList *list) {
    if (area->mNext != NULL) {
        area->mNext->mPrev = area->mPrev;
    }
    if (area->mPrev != NULL) {
        area->mPrev->mNext = area->mNext;
    } else if (list->mHead == area) {
        list->mHead = area->mNext;
    }
}

void StopHitEffect(HitArea *area) {
    if (area->mEffect != NULL) {
        StopActiveEffect(area->mEffect);
        area->mEffect = NULL;
    }
}

void RequestHitEffectFinish(HitArea *area) {
    if (area->mEffect != NULL) {
        area->mEffect->mFinishRequested = EFFECT_FINISH_REQUESTED;
    }
}

u16 GetHitEffectAliveFrames(HitArea *area) {
    if (area->mEffect != NULL) {
        return area->mEffect->mAliveFrames;
    }
    return 0;
}

u16 GetHitEffectId(HitArea *area) {
    if (area->mEffect != NULL) {
        return area->mEffect->mEffectId;
    }
    return 0;
}

void CallOwnerOnHit(HitArea *area, Character *target) {
    Character *owner = area->mOwner.GetCharacter();
    if (owner != NULL) {
        owner->RunTowardHitSource(area, target);
    }
}

u32 GetHitEffectBonus(HitArea *area) {
    if (area->mEffect != NULL) {
        return area->mEffect->mHitBonus;
    }
    return 0;
}

BOOL IsHitEffectKept(HitArea *area) {
    if (area->mEffect != NULL) {
        return area->mEffect->mKeptOnHit;
    }
    return FALSE;
}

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

HitArea *FindHitArea(HitAreaList *list, s32 areaId) {
    HitArea *area = list->mHead;
    while (area != NULL) {
        if (area->mSerial == areaId) {
            return area;
        }
        area = area->mNext;
    }
    return NULL;
}

s32 gLastHitAreaId;

// Moves a free area into use and returns its new serial, or 0 when none is free.
s32 AddHitArea(HitAreaList *list, Character *owner, Vec3 *position, Vec3 *velocity, s32 extent, s32 scale,
               s32 strength) {
    HitArea *area = list[1].mHead;
    if (area != NULL) {
        UnlinkHitArea(area, &list[1]);
        LinkHitArea(area, list);
        SetCharacterHandle(&area->mOwner, owner);
        area->mEffect = NULL;
        area->mHitCallback = NULL;
        if (position != NULL) {
            area->mPos.x = position->x;
            area->mPos.y = position->y;
            area->mPos.z = position->z;
        } else {
            Vec3 zero;
            __clear(&zero, 12);
            area->mPos.x = zero.x;
            area->mPos.y = zero.y;
            area->mPos.z = zero.z;
        }
        if (velocity != NULL) {
            area->mVelocity.x = velocity->x;
            area->mVelocity.y = velocity->y;
            area->mVelocity.z = velocity->z;
        } else {
            Vec3 zero;
            __clear(&zero, 12);
            area->mVelocity.x = zero.x;
            area->mVelocity.y = zero.y;
            area->mVelocity.z = zero.z;
        }
        area->mStrength = strength;
        area->mExtent = extent;
        area->mScale = scale;
        area->mScaledExtent = MUL_FIXED12_ROUNDED(area->mScale, area->mExtent);
        area->mScaledHoleExtent = MUL_FIXED12_ROUNDED(area->mScale, area->mHoleExtent);
        area->mFlags = 0x11;
        gLastHitAreaId = gLastHitAreaId + 1;
        area->mSerial = gLastHitAreaId;
        return area->mSerial;
    }
    return 0;
}

BOOL RequestHitAreaRemovalBySerial(HitAreaList *list, s32 areaId) {
    HitArea *area = FindHitArea(list, areaId);
    if (area) {
        area->mFlags = HIT_AREA_FLAG_REMOVAL_REQUESTED;
        return TRUE;
    }
    return FALSE;
}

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

#pragma thumb on
