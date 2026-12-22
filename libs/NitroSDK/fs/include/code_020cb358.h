#pragma once

#include "types.h"
#include "sound_archive_load.h"

#ifdef __cplusplus
extern "C" {
#endif

void InitArchive(FSArchive *arc);
u32 SendArchiveCommand(FSFile *file, u32 command);

#ifdef __cplusplus
}
#endif
