#pragma once

#include "types.h"
#include "code_020c6258.h"

typedef struct OSMutex OSMutex;
typedef struct OSThread OSThread;

#ifdef __cplusplus
extern "C" {
#endif

OSMutex *PopThreadMutex(OSThread *a);
void DequeueItem(OSThread *a, OSMutex *b);
void EnqueueTail(OSThread *a, OSMutex *b);

#ifdef __cplusplus
}
#endif
