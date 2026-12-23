#pragma once

#include "types.h"
#include "sound_archive_load.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 OpenFileFastCommand(FSFile *file);
s32 OpenFileDirectCommand(FSFile *file);
s32 CloseFileCommand(FSFile *file);

#ifdef __cplusplus
}
#endif
