#include "main/code_020b2690.h"

#pragma thumb off

HeapView *FindContainingHeap(void *mgr, u32 address, u32 size, HeapView *heap) {
    if (heap->GetStart() <= address) {
        u32 start = heap->GetStart();
        u32 length = heap->GetSize();
        if (address + size <= start + length) {
            HeapView *child = heap->mFirstChild;
            if (child != NULL) {
                do {
                    HeapView *found = FindContainingHeap(mgr, address, size, child);
                    if (found != NULL) {
                        return found;
                    }
                    child = child->GetNextHeap();
                } while (child != NULL);
            }
            return heap;
        }
    }
    return NULL;
}

void *AllocFromCurrentHeap(HeapMgr *mgr, u32 size) {
    HeapView *heap = mgr->mCurrentHeap;
    return heap->AllocBytes(size);
}
