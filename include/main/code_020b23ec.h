#pragma once

#include "types.h"
#include "main/code_020b2624.h"

BOOL IsInUsedBlock(TwoEndHeap *heap, u32 *address);
BOOL IsEndBlock(TwoEndHeap *heap, u32 *block);
BOOL HasBlockOfSpan(TwoEndHeap *heap, u32 span);
BOOL HasFreedBlock(TwoEndHeap *heap);
s32 GetTwoEndFreeSize(TwoEndHeap *heap, s32 alignment);
s32 CountTwoEndBlocks(TwoEndHeap *heap);
