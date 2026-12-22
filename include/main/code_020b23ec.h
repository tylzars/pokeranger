#pragma once

#include "types.h"
#include "main/code_020b2624.h"

s32 IsInUsedBlock(TwoEndHeap *heap, u32 address);
s32 IsEndBlock(TwoEndHeap *heap, u32 block);
s32 HasBlockOfSpan(TwoEndHeap *heap, u32 span);
s32 HasFreedBlock(TwoEndHeap *heap);
s32 GetTwoEndFreeSize(TwoEndHeap *heap, s32 alignment);
s32 CountTwoEndBlocks(TwoEndHeap *heap);
