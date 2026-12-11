#pragma once

#include "types.h"
#include "heap_list_common_head.h"
#include "code_020bc4f4.h"
#include "heap_frame_allocator.h"

#define HEAP_SIGNATURE_FRAME_HEAP 0x46524d48

#ifdef __cplusplus
extern "C" {
#endif

void *AllocFromTail_(NNSiFndFrmHeapHead *frmHeap, u32 size, int alignment);
void *AllocFromHead_(NNSiFndFrmHeapHead *frmHeap, u32 size, int alignment);
NNSiFndHeapHead *InitFrameHeap(void *startAddress, void *endAddress, u16 optFlag);

#ifdef __cplusplus
}
#endif
