#pragma once

#include "types.h"
#include "code_020cc1b8.h"
#include "code_020cbf14.h"
#include "code_020c6950.h"
#include "file_and_archive_types.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 LoadOverlayInfo(FSOverlayInfo *info, u32 selector, u32 index);
u32 LoadOverlayInfoCore(FSOverlayInfo *info, u32 selector, u32 index, FSArchive *arc, u32 ovt9Offset, u32 ovt9Length,
                        u32 ovt7Offset, u32 ovt7Length);

#ifdef __cplusplus
}
#endif
