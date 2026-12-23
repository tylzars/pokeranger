#pragma once

#include "types.h"
#include "code_020c6258.h"

typedef struct OSMutex OSMutex;
typedef struct OSThread OSThread;

#ifdef __cplusplus
extern "C" {
#endif

OSMutex *PopThreadMutex(OSThread *thread);
void DequeueItem(OSThread *thread, OSMutex *mutex);
void EnqueueTail(OSThread *thread, OSMutex *mutex);

#ifdef __cplusplus
}
#endif
