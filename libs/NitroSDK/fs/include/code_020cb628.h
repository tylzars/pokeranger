#pragma once

#include "types.h"
#include "sound_archive_load.h"

#ifdef __cplusplus
extern "C" {
#endif

FSFile *func_020cb628(FSArchive *arc);
s32 func_020cb820(FSArchive *arc, void *dst, u32 src, u32 len);
s32 func_020cb844(FSArchive *arc, const void *src, u32 dst, u32 len);
s32 func_020cb870(FSArchive *arc, void *dst, u32 src, u32 len);

#ifdef __cplusplus
}
#endif
