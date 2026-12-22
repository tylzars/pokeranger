#pragma once

#include "types.h"
#include "code_020c7530.h"

#ifdef __cplusplus
extern "C" {
#endif

Unk020c7530N *DLInsert(Unk020c7530N *a, Unk020c7530N *b);
void *OS_AllocFromHeap(OSArenaId id, OSHeapHandle heap, u32 size);
void OS_FreeToHeap(OSArenaId id, OSHeapHandle heap, void *ptr);
OSHeapHandle OS_SetCurrentHeap(OSArenaId id, OSHeapHandle heap);
void *OS_InitAlloc(OSArenaId id, void *arenaStart, void *arenaEnd, s32 maxHeaps);
OSHeapHandle OS_CreateHeap(OSArenaId id, void *start, void *end);

#ifdef __cplusplus
}
#endif
