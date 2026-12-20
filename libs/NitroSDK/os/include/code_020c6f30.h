#pragma once

#include "types.h"
#include "sound_archive_load.h"

// The mutex (0x14 bytes); this was a 12-byte view of its first three words.
typedef struct OSMutex Unk020c6f30;

#ifdef __cplusplus
extern "C" {
#endif

void func_020c6f30(Unk020c6f30 *a);

#ifdef __cplusplus
}
#endif
