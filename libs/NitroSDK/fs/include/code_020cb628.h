#pragma once

#include "types.h"
#include "file_and_archive_types.h"

#ifdef __cplusplus
extern "C" {
#endif

FSFile *NextCommand(FSArchive *arc);
s32 FSi_ReadMemoryCore(FSArchive *arc, void *dst, u32 src, u32 len);
s32 WriteMemCallback(FSArchive *arc, const void *src, u32 dst, u32 len);
s32 ReadMemCallback(FSArchive *arc, void *dst, u32 src, u32 len);

#ifdef __cplusplus
}
#endif
