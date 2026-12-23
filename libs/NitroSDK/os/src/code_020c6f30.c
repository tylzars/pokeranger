#include "code_020c6f30.h"

void InitMutex(OSMutex *mutex) {
    mutex->mQueue = 0;
    mutex->mHolder = 0;
    mutex->mLockCount = 0;
}
