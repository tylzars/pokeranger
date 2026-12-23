#pragma once

#include "types.h"
#include "code_020cc1b8.h"
#include "file_and_archive_types.h"

#ifdef __cplusplus
extern "C" {
#endif

void FS_GetOverlayFileID(FSFileID *fileID, FSOverlayInfo *info);
void FS_ClearOverlayImage(FSOverlayInfo *info);
s32 FSi_GetOverlayBinarySize(FSOverlayInfo *info);

#ifdef __cplusplus
}
#endif
