#include "main/code_02046e8c.h"
#include "main/code_02045bc0.h"

#pragma thumb off

TPTarget::TPTarget()
    : mNextTPTarget(NULL), mPrevTPTarget(0), mTouchFlags(8), mTouchShape(0), mTouchPriority(6), mScreenX(-1),
      mScreenY(-1), mTouchDepth(0) {
    *(s32 *) &mTouchExtentX = 0;
    mTouchExtentX = 0;
    mTouchExtentY = 0;
}
