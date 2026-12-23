#include "frame_heap_create_allocate_and_free.h"
#include "common_heap_header_and_child_lists.h"

void FillWords(u32 data, void *destp, u32 size);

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
            FillWords(zero, (void *) oldHead, clearSize);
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
            FillWords(zero, start, clearSize);
        }
    }
    frmHeap->mTailAllocator = start;
    return start;
}

void FreeHead(NNSiFndHeapHead *heap) {
    NNSiFndFrmHeapHead *frmHeap;

    frmHeap = FRM_HEAP_BODY(heap);
    frmHeap->mHeadAllocator = heap->mHeapStart;
    frmHeap->mState = 0;
}

// Frees everything taken from the back of the heap, also in the recorded states.
void FreeTail(NNSiFndHeapHead *heap) {
    NNSiFndFrmHeapState *state;
    NNSiFndFrmHeapHead *frmHeap;

    frmHeap = FRM_HEAP_BODY(heap);
    state = frmHeap->mState;
    if (state != 0) {
        do {
            state->mTailAllocator = heap->mHeapEnd;
            state = state->mPrevState;
        } while (state != 0);
    }
    frmHeap->mTailAllocator = heap->mHeapEnd;
}

// Sets up a frame heap in the memory of size bytes at startAddress, or returns NULL when it is too small.
NNSFndHeapHandle NNS_FndCreateFrmHeapEx(void *startAddress, u32 size, u16 optFlag) {
    void *bufferEnd;

    bufferEnd = (void *) ((size + (u32) startAddress) & ~3);
    startAddress = (void *) (((u32) startAddress + 3) & ~3);
    if (startAddress > bufferEnd || (u32) bufferEnd - (u32) startAddress < 0x30) {
        return 0;
    }
    return InitFrameHeap(startAddress, bufferEnd, optFlag);
}

void DestroyFrmHeap(NNSiFndHeapHead *heap) {
    NNSi_FndFinalizeHeap(heap);
}

// Allocates size bytes, rounded up to a multiple of 4 and at least 4, from the front of the heap, or from the back when
// alignment is negative.
void *NNS_FndAllocFromFrmHeapEx(NNSFndHeapHandle heap, u32 size, int alignment) {
    NNSiFndFrmHeapHead *frmHeap;

    frmHeap = FRAME_HEAP_HEAD(heap);
    if (size == 0) {
        size = 1;
    }
    size = (size + 3) & ~3;
    if (alignment >= 0) {
        return AllocFromHead_(frmHeap, size, alignment);
    }
    return AllocFromTail_(frmHeap, size, -alignment);
}

// Frees the front of the heap for bit 0 of mode and the back for bit 1.
void NNS_FndFreeToFrmHeap(NNSFndHeapHandle heap, int mode) {
    if (mode & 1) {
        FreeHead(heap);
    }
    if (mode & 2) {
        FreeTail(heap);
    }
}

// Records both allocation positions under tagName in a 16-byte entry taken from the front; returns 0 when there is no
// room for it.
BOOL NNS_FndRecordStateForFrmHeap(NNSFndHeapHandle heap, u32 tagName) {
    u8 *oldHead;
    NNSiFndFrmHeapState *state;
    NNSiFndFrmHeapHead *frmHeap;

    frmHeap = FRAME_HEAP_HEAD(heap);
    oldHead = frmHeap->mHeadAllocator;
    state = AllocFromHead_(frmHeap, 0x10, 4);
    if (state == 0) {
        return FALSE;
    }
    state->mTagName = tagName;
    state->mHeadAllocator = oldHead;
    state->mTailAllocator = frmHeap->mTailAllocator;
    state->mPrevState = frmHeap->mState;
    frmHeap->mState = state;
    return TRUE;
}

BOOL NNS_FndFreeByStateToFrmHeap(NNSFndHeapHandle heap, u32 tagName) {
    NNSiFndFrmHeapState *state;
    NNSiFndFrmHeapHead *frmHeap;

    frmHeap = FRM_HEAP_BODY(heap);
    state = frmHeap->mState;
    if (tagName != 0 && state != 0) {
        do {
            if (state->mTagName == tagName) {
                break;
            }
            state = state->mPrevState;
        } while (state != 0);
    }
    if (state == 0) {
        return FALSE;
    }
    frmHeap->mHeadAllocator = state->mHeadAllocator;
    frmHeap->mTailAllocator = state->mTailAllocator;
    frmHeap->mState = state->mPrevState;
    return TRUE;
}
