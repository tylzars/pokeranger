#pragma once

#include "types.h"
#include "sound_archive_load.h"

typedef struct OSMutex OSMutex;

#ifdef __cplusplus
extern "C" {
#endif

void InitMutex(OSMutex *a);

#ifdef __cplusplus
}
#endif
