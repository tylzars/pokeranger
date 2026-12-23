#include "main/code_0206572c.h"
#include "main/code_020651f8.h"

#pragma thumb off

HitArea *InitHitArea(HitArea *area) {
    InitCollisionShape((CollisionShape *) area);
    area->mOwner.mCharacter = NULL;
    area->mEffect = NULL;
    area->mPrev = NULL;
    area->mNext = NULL;
    area->mHitCallback = NULL;
    area->mFlags = 0;
    area->mTargetMask = 0;
    area->mStrength = 0;
    area->mKindBits = 0;
    area->mSerial = 0;
    return area;
}
