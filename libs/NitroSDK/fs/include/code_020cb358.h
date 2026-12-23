#pragma once

#include "types.h"
#include "file_and_archive_types.h"

#ifdef __cplusplus
extern "C" {
#endif

void InitArchive(FSArchive *arc);
u32 SendArchiveCommand(FSFile *file, u32 command);

#ifdef __cplusplus
}
#endif
