#include "code_020bc62c.h"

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
