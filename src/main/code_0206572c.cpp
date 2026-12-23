#include "main/code_0206572c.h"
#include "main/code_020651f8.h"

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
