#include "main/code_020b2690.h"

#pragma thumb off

HSN::HeapBase *FindContainingHeap(void *mgr, u32 address, u32 size, HSN::HeapBase *heap) {
    if (heap->GetStart() <= address) {
        u32 start = heap->GetStart();
        u32 length = heap->GetSize();
        if (address + size <= start + length) {
            HSN::HeapBase *child = static_cast<HSN::HeapBase *>(heap->mChildHeaps.mHead);
            if (child != NULL) {
                do {
                    HSN::HeapBase *found = FindContainingHeap(mgr, address, size, child);
                    if (found != NULL) {
                        return found;
                    }
                    child = static_cast<HSN::HeapBase *>(child->GetNextLink());
                } while (child != NULL);
            }
            return heap;
        }
    }
    return NULL;
}

void *AllocFromCurrentHeap(HeapMgr *mgr, u32 size) {
    HSN::HeapExpBase *heap = mgr->mCurrentHeap;
    return heap->AllocBytes(size);
}
