#pragma once

#include "types.h"
#include "frame_heap_create_allocate_and_free.h"
#include "linked_list_add_remove_and_walk.h"

// Mask of the option flags in NNSiFndHeapHead.mAttribute; bit 0 makes the heap clear the memory it hands out.
#define HEAP_OPTION_FLAG_MASK 0xff

#define HEAP_SIGNATURE_EXP_HEAP 0x45585048

#ifdef __cplusplus
extern "C" {
#endif

void NNSi_FndFinalizeHeap(NNSiFndHeapHead *heap);
void NNSi_FndInitHeapHead(NNSiFndHeapHead *heap, u32 signature, void *heapStart, void *heapEnd, u16 optFlag);
NNSFndList *FindListContainHeap(NNSiFndHeapHead *heap);
NNSiFndHeapHead *FindContainHeap(NNSFndList *list, const void *memBlock);

#ifdef __cplusplus
}
#endif
