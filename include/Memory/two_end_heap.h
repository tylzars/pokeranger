#pragma once

#include "types.h"
#include "Memory/two_end_heap_init.h"
#include "Memory/initialize_class_and_arena_heap.h"

void FreeTwoEndBlock(TwoEndHeap *heap, u32 *block);
u32 *AllocTwoEndBlock(TwoEndHeap *heap, u32 size, s32 fromLow, u32 alignment, u8 reuseFreed, u8 mark);
u32 WalkTwoEndHeap(TwoEndHeap *heap);
