#pragma once

#include "types.h"
#include "thread_and_mutex_types.h"

typedef struct OSMutex OSMutex;

#ifdef __cplusplus
extern "C" {
#endif

void InitMutex(OSMutex *mutex);

#ifdef __cplusplus
}
#endif
