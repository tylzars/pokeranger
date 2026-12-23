#pragma once

#include "types.h"
#include "file_archive_access_2.h"
#include "code_020c931c.h"
#include "sound_archive_load.h"
#include "code_020bc990.h"
#include "code_020bd298.h"
#include "code_020bdd10.h"

#ifdef __cplusplus
extern "C" {
#endif

void SeqDisposeCallback(void *mem, u32 size, void *data1, u32 data2);
void DisposeCallback(void *mem, NNSSndArc *arc, u32 fileId);
SNDWaveArc *LoadWaveArcTable(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);

#ifdef __cplusplus
}
#endif
