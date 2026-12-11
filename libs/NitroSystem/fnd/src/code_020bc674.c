#include "code_020bc674.h"

void NNSi_FndInitHeapHead(NNSiFndHeapHead *heap, u32 signature, void *heapStart, void *heapEnd, u16 optFlag);
void func_020c87c4(u32 data, void *destp, u32 size);

// Sets up a frame heap over startAddress to endAddress with nothing allocated.
NNSiFndHeapHead *InitFrameHeap(void *startAddress, void *endAddress, u16 optFlag) {
    NNSiFndHeapHead *heap;
    NNSiFndFrmHeapHead *frmHeap;

    heap = startAddress;
    frmHeap = FRAME_HEAP_HEAD(heap);
    NNSi_FndInitHeapHead(heap, HEAP_SIGNATURE_FRAME_HEAP, frmHeap + 1, endAddress, optFlag);
    frmHeap->mHeadAllocator = heap->mHeapStart;
    frmHeap->mTailAllocator = heap->mHeapEnd;
    frmHeap->mState = 0;
    return heap;
}

// Takes size bytes from the front of the free memory, aligned to alignment, and returns them or NULL.
void *AllocFromHead_(NNSiFndFrmHeapHead *frmHeap, u32 size, int alignment) {
    u32 mask;
    u32 start;
    u32 end;
    u32 oldHead;
    u32 clearSize;

    oldHead = (u32) frmHeap->mHeadAllocator;
    mask = alignment - 1;
    start = (mask + oldHead) & ~mask;
    end = size + start;
    if (end > (u32) frmHeap->mTailAllocator) {
        return 0;
    }
    clearSize = end - oldHead;
    {
        volatile u32 zero;

        if ((u16) (((NNSiFndHeapHead *) frmHeap - 1)->mAttribute & HEAP_OPTION_FLAG_MASK) & 1) {
            zero = 0;
            func_020c87c4(zero, (void *) oldHead, clearSize);
        }
    }
    frmHeap->mHeadAllocator = (u8 *) end;
    return (void *) start;
}

// Takes size bytes from the end of the free memory, aligned to alignment, and returns them or NULL.
void *AllocFromTail_(NNSiFndFrmHeapHead *frmHeap, u32 size, int alignment) {
    u32 mask;
    u8 *oldTail;
    u8 *start;
    u32 clearSize;

    oldTail = frmHeap->mTailAllocator;
    mask = alignment - 1;
    start = (u8 *) (((u32) oldTail - size) & ~mask);
    if (start < frmHeap->mHeadAllocator) {
        return 0;
    }
    clearSize = oldTail - start;
    {
        volatile u32 zero;

        if ((u16) (((NNSiFndHeapHead *) frmHeap - 1)->mAttribute & HEAP_OPTION_FLAG_MASK) & 1) {
            zero = 0;
            func_020c87c4(zero, start, clearSize);
        }
    }
    frmHeap->mTailAllocator = start;
    return start;
}
