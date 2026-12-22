#pragma once

#include "types.h"
#include "code_020cc1b8.h"
#include "code_020cbf14.h"
#include "code_020c6950.h"
#include "sound_archive_load.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 LoadOverlayInfo(FSOverlayInfo *a, u32 b, u32 c);
u32 LoadOverlayInfoCore(FSOverlayInfo *a, u32 b, u32 c, FSArchive *d, u32 e, u32 f, u32 g, u32 h);

#ifdef __cplusplus
}
#endif
