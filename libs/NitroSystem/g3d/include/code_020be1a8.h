#pragma once

#include "types.h"
#include "code_020bc990.h"
#include "code_020bdd10.h"

#ifdef __cplusplus
extern "C" {
#endif

BOOL ArcSetup(Unk020f5a6c *arc, NNSSndHeap *heap, BOOL symbolLoadFlag);
void ArcInit(Unk020f5a6c *arc, const u8 *filePath, NNSSndHeap *heap, BOOL symbolLoadFlag);

#ifdef __cplusplus
}
#endif
