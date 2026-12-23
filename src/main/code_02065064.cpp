#include "main/code_02064f60.h"
#include "main/code_020651f8.h"
#include "main/code_02047210.h"
#include "main/code_0200568c.h"

#pragma thumb off

CollCommon::CollCommon(u8 kindBits, Character *owner) {
    mKindBits = kindBits;
    mTargetMask = 0xff;
    mHitKind = HIT_KIND_NONE;
    mFlags = (COLLISION_FLAG_ENABLED | COLLISION_FLAG_SOLID);
    InitCollisionShape(&mShape);
    mOwner = owner;
    CollCommon *head = gCollisionListPointer->mHead;
    if (head) {
        head->mPrev = this;
        mNext = head;
    } else {
        mNext = NULL;
    }
    gCollisionListPointer->mHead = this;
}
