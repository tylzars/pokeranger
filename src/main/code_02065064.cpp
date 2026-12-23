#include "main/code_02064f60.h"
#include "main/code_020651f8.h"
#include "main/code_02047210.h"
#include "main/code_0200568c.h"

#pragma thumb off

CollCommon::CollCommon(u8 b, Character *c) {
    mKindBits = b;
    mTargetMask = 0xff;
    mHitKind = 0;
    mFlags = (COLLISION_FLAG_ENABLED | COLLISION_FLAG_SOLID);
    InitCollisionShape(&mShape);
    mOwner = c;
    CollCommon *d = gCollisionListPointer->mHead;
    if (d) {
        d->mPrev = this;
        mNext = d;
    } else {
        mNext = NULL;
    }
    gCollisionListPointer->mHead = this;
}
