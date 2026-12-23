#pragma once

#include "types.h"
#include "code_020c6258.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 TryLockMutex(OSMutex *mutex);
void UnlockAllMutex(OSThread *thread);
void UnlockMutex(OSMutex *mutex);
void LockMutex(OSMutex *mutex);

#ifdef __cplusplus
}
#endif
