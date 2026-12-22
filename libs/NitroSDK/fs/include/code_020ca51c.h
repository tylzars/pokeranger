#pragma once

#include "types.h"
#include "sound_archive_load.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 OpenFileFastCommand(FSFile *a);
s32 OpenFileDirectCommand(FSFile *a);
s32 CloseFileCommand(FSFile *a);

#ifdef __cplusplus
}
#endif
