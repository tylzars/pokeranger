#pragma once

#include "types.h"
#include "code_020bc990.h"
#include "code_020bdd10.h"
#include "sound_archive_load.h"

#ifdef __cplusplus
extern "C" {
#endif

BOOL ArcSetup(NNSSndArc *arc, NNSSndHeap *heap, BOOL symbolLoadFlag);
void ArcInit(NNSSndArc *arc, const u8 *filePath, NNSSndHeap *heap, BOOL symbolLoadFlag);

#ifdef __cplusplus
}
#endif
