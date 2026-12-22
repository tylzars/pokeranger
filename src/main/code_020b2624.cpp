#include "main/code_020b2624.h"

#pragma thumb off

TwoEndHeap *InitTwoEndHeap(TwoEndHeap *heap, u32 *buffer, s32 size) {
    heap->mLowEnd = buffer + 1;
    heap->mHighEnd = (u32 *) ((u8 *) buffer + size - 4);
    *heap->mLowEnd = (u32) buffer;
    *buffer = 0;
    *heap->mHighEnd = *buffer;
    return heap;
}
