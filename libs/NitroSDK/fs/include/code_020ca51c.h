#pragma once

#include "types.h"
#include "file_and_archive_types.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 OpenFileFastCommand(FSFile *file);
s32 OpenFileDirectCommand(FSFile *file);
s32 CloseFileCommand(FSFile *file);

#ifdef __cplusplus
}
#endif
