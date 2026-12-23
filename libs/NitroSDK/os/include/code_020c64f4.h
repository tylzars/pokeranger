#pragma once

#include "types.h"
#include "sound_archive_load.h"

#ifdef __cplusplus
extern "C" {
#endif

void CreateThread(OSThread *a, void (*b)(void *), void *c, void *top, u32 e, u32 f);

#ifdef __cplusplus
}
#endif
