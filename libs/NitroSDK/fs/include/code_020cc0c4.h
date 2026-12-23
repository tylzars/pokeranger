#pragma once

#include "types.h"
#include "file_and_archive_types.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 FSi_RomArchiveProc(FSFile *file, u32 command);

#ifdef __cplusplus
}
#endif
