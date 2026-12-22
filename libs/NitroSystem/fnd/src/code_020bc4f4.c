#include "code_020bc4f4.h"
#include "code_020bc62c.h"

void *AllocFromHead_(NNSiFndFrmHeapHead *frmHeap, u32 size, int alignment);
void *AllocFromTail_(NNSiFndFrmHeapHead *frmHeap, u32 size, int alignment);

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
