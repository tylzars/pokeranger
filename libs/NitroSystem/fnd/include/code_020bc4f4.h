#pragma once

#include "types.h"
#include "heap_frame_allocator.h"

// The frame heap head sits right after the common head.
#define FRAME_HEAP_HEAD(heap) ((NNSiFndFrmHeapHead *) ((heap) + 1))

#ifdef __cplusplus
extern "C" {
#endif

BOOL NNS_FndRecordStateForFrmHeap(NNSFndHeapHandle heap, u32 tagName);
void NNS_FndFreeToFrmHeap(NNSFndHeapHandle heap, int mode);
void *NNS_FndAllocFromFrmHeapEx(NNSFndHeapHandle heap, u32 size, int alignment);

#ifdef __cplusplus
}
#endif
