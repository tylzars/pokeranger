#include "main/code_02046e8c.h"
#include "main/code_02045bc0.h"

#pragma thumb off

TPTarget::TPTarget()
    : mNextTPTarget(NULL), mPrevTPTarget(0), mTouchFlags(TOUCH_TARGET_FLAG_KEY_AHEAD), mTouchShape(TOUCH_SHAPE_ROUND),
      mTouchPriority(6), mScreenX(-1), mScreenY(-1), mTouchDepth(0) {
    mTouchExtent = 0;
    mTouchExtentX = 0;
    mTouchExtentY = 0;
}
