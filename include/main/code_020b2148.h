#pragma once

#include "types.h"
#include "main/code_020b2624.h"
#include "main/code_02000f90.h"

void FreeTwoEndBlock(TwoEndHeap *heap, u32 *block);
u32 *AllocTwoEndBlock(TwoEndHeap *heap, u32 size, s32 fromLow, u32 alignment, u8 reuseFreed, u8 mark);
u32 WalkTwoEndHeap(TwoEndHeap *heap);
