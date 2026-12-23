#include "main/code_02065328.h"
#include "main/code_020346f0.h"
#include "main/code_020d93b4.h"
#include "main/code_02007818.h"

#pragma thumb off

s32 gLastHitAreaId;

s32 AddHitArea(HitAreaList *list, void *owner, Vec3 *position, Vec3 *velocity, s32 extent, s32 scale, s32 strength) {
    HitArea *area = list[1].mHead;
    if (area != NULL) {
        UnlinkHitArea(area, &list[1]);
        LinkHitArea(area, list);
        SetCharacterHandle(&area->mOwner, (Unk02003260A *) owner);
        area->mEffect = NULL;
        area->mHitCallback = NULL;
        if (position != NULL) {
            area->mPosX = position->x;
            area->mPosY = position->y;
            area->mPosZ = position->z;
        } else {
            Vec3 zero;
            __clear(&zero, 12);
            area->mPosX = zero.x;
            area->mPosY = zero.y;
            area->mPosZ = zero.z;
        }
        if (velocity != NULL) {
            area->mVelocityX = velocity->x;
            area->mVelocityY = velocity->y;
            area->mVelocityZ = velocity->z;
        } else {
            Vec3 zero;
            __clear(&zero, 12);
            area->mVelocityX = zero.x;
            area->mVelocityY = zero.y;
            area->mVelocityZ = zero.z;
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
