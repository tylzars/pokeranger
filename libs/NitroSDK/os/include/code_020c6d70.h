#pragma once

#include "types.h"
#include "code_020c6258.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 TryLockMutex(OSMutex *a);
void UnlockAllMutex(OSThread *a);
void UnlockMutex(OSMutex *a);
void LockMutex(OSMutex *a);

#ifdef __cplusplus
}
#endif
