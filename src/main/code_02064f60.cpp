#include "main/code_02064f60.h"
#include "main/code_02047210.h"
#include "main/code_0200568c.h"

#pragma thumb off

CollCommon::~CollCommon() {
    if (gCollisionListPointer->mHead == this) {
        gCollisionListPointer->mHead = mNext;
    } else {
        if (mPrev != NULL) {
            mPrev->mNext = mNext;
        }
        if (mNext != NULL) {
            mNext->mPrev = mPrev;
        }
    }
}
