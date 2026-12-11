#pragma once

#include "heap_frame_allocator.h"

#ifdef __cplusplus
extern "C" {
#endif

void FreeTail(NNSiFndHeapHead *heap);
void FreeHead(NNSiFndHeapHead *heap);

#ifdef __cplusplus
}
#endif
