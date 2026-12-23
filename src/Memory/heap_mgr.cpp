#include "Memory/heap_mgr.h"
#include "Mode/game_main_loop.h"
#include "Memory/heap_exp.h"

#pragma thumb off

HSN::HeapBase::HeapBase(u32 *buffer, s32 size) {
    HSN::HeapBase *parent = gHeapMgr->FindContainingHeap((u32) buffer, size, &gHeapMgr->mRootHeap);
    AddToList(&parent->mChildHeaps);
}

HSN::HeapBase *HeapMgr::FindContainingHeap(u32 address, u32 size, HSN::HeapBase *heap) {
    if (heap->GetStart() <= address) {
        u32 start = heap->GetStart();
        u32 length = heap->GetSize();
        if (address + size <= start + length) {
            HSN::HeapBase *child = static_cast<HSN::HeapBase *>(heap->mChildHeaps.mHead);
            if (child != NULL) {
                do {
                    HSN::HeapBase *found = FindContainingHeap(address, size, child);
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

void HeapMgr::FreeInOwningHeap(u32 address) {
    if (address == 0) {
        return;
    }
    HSN::HeapBase *heap = FindContainingHeap(address, 0, &gHeapMgr->mRootHeap);
    heap->FreeBytes((u32 *) address);
}

#pragma thumb on
