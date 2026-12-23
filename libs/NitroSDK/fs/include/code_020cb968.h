#pragma once

#include "types.h"
#include "file_and_archive_types.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 ReadFile(FSFile *file, void *buffer, s32 length);

#ifdef __cplusplus
}
#endif
