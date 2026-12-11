#pragma once

#include "types.h"
#include "linked_list_ops.h"
#include "sound_player_control.h"
#include "code_020bc990.h"

// Called with the memory of a block, its size and the two values given to NNS_SndHeapAlloc when the heap frees it.
typedef void (*NNSSndHeapDisposeCallback)(void *mem, u32 size, void *data1, u32 data2);

#ifdef __cplusplus
extern "C" {
#endif

void NNS_SndPlayerStopSeqAll(u32 fadeSteps);
u32 NNS_SndPlayerStopSeq(NNSSndSeqPlayer **handle, u32 fadeSteps);
BOOL NNS_SndPlayerCreateHeap(int index, NNSSndHeap *heap, u32 size);

#ifdef __cplusplus
}
#endif
