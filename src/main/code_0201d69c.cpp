#include "main/code_0201d69c.h"

#pragma thumb off

BgHandle::BgHandle() {
    mIsRegistered = FALSE;
    mIsSetUp = FALSE;
    mBg = -1;
    mPriority = 0x1000;
}
