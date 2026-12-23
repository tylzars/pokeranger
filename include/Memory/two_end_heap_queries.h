#pragma once

#include "types.h"
#include "Memory/two_end_heap_init.h"

BOOL IsInUsedBlock(TwoEndHeap *heap, u32 *address);
BOOL IsEndBlock(TwoEndHeap *heap, u32 *block);
BOOL HasBlockOfSpan(TwoEndHeap *heap, u32 span);
BOOL HasFreedBlock(TwoEndHeap *heap);
s32 GetTwoEndFreeSize(TwoEndHeap *heap, s32 alignment);
s32 CountTwoEndBlocks(TwoEndHeap *heap);
