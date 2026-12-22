#pragma once

#include "types.h"
#include "sound_archive_load.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 ReadDummyCallback(FSArchive *arc, void *dst, u32 src, u32 len);

#ifdef __cplusplus
}
#endif
