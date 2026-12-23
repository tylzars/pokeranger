#pragma once

#include "types.h"
#include "sound_archive_load.h"

#ifdef __cplusplus
extern "C" {
#endif

void CreateThread(OSThread *thread, void (*proc)(void *), void *arg, void *stackTop, u32 stackSize, u32 priority);

#ifdef __cplusplus
}
#endif
