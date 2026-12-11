#pragma once

#include "types.h"
#include "heap_frame_allocator.h"
#include "linked_list_ops.h"
#include "code_020bc990.h"

// One section of a sound heap: the blocks allocated since the previous state was saved.
typedef struct NNSSndHeapSection {
    /* 00 */ NNSFndList mBlockList;
    /* 0c */ NNSFndLink mLink;
} NNSSndHeapSection;

#ifdef __cplusplus
extern "C" {
#endif

void EraseSync(void);
BOOL NewSection(NNSSndHeap *heap);
BOOL InitHeap(NNSSndHeap *heap, void *handle);

#ifdef __cplusplus
}
#endif
