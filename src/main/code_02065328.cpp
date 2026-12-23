#include "main/code_02065328.h"
#include "main/code_020346f0.h"
#include "main/code_020d93b4.h"
#include "main/code_02007818.h"

#pragma thumb off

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
