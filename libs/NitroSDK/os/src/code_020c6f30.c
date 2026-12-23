#include "code_020c6f30.h"

void InitMutex(OSMutex *a) {
    a->mQueue = 0;
    a->mHolder = 0;
    a->mLockCount = 0;
}
