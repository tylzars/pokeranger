#pragma once

#include "types.h"
#include "code_020c7530.h"

#ifdef __cplusplus
extern "C" {
#endif

Unk020c7530N *DLInsert(Unk020c7530N *a, Unk020c7530N *b);
void *OS_AllocFromHeap(s32 id, s32 heap, s32 size);
void OS_FreeToHeap(s32 id, s32 heap, void *ptr);
s32 OS_SetCurrentHeap(s32 id, s32 heap);
void *OS_InitAlloc(s32 id, void *arenaStart, void *arenaEnd, s32 maxHeaps);
s32 OS_CreateHeap(s32 id, void *start, u8 *end);

#ifdef __cplusplus
}
#endif
