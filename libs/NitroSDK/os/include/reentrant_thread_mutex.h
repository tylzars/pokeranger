#pragma once

#include "types.h"
#include "thread_creation_and_scheduling.h"
#include "thread_and_mutex_types.h"

typedef struct OSMutex OSMutex;
typedef struct OSThread OSThread;

#ifdef __cplusplus
extern "C" {
#endif

OSMutex *PopThreadMutex(OSThread *thread);
void DequeueItem(OSThread *thread, OSMutex *mutex);
void EnqueueTail(OSThread *thread, OSMutex *mutex);
s32 TryLockMutex(OSMutex *mutex);
void UnlockAllMutex(OSThread *thread);
void UnlockMutex(OSMutex *mutex);
void LockMutex(OSMutex *mutex);
void InitMutex(OSMutex *mutex);

#ifdef __cplusplus
}
#endif
