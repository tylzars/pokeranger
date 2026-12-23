#pragma once

#include "types.h"
#include "code_020bdd10.h"
#include "sound_archive_load.h"

#ifdef __cplusplus
extern "C" {
#endif

void ArcSetFileAddress(u32 fileId, void *address);

#ifdef __cplusplus
}
#endif
extern NNSSndArc *sCurrent;
