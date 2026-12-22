#include "main/code_020b2690.h"

#pragma thumb off

UnkStruct_020b2690 *FindContainingHeap(void *mgr, u32 address, u32 size, UnkStruct_020b2690 *heap) {
    if (heap->vfunc_24() <= address) {
        u32 start = heap->vfunc_24();
        u32 length = heap->vfunc_28();
        if (address + size <= start + length) {
            UnkStruct_020b2690 *child = heap->mUnk_18;
            if (child != NULL) {
                do {
                    UnkStruct_020b2690 *found = FindContainingHeap(mgr, address, size, child);
                    if (found != NULL) {
                        return found;
                    }
                    child = child->vfunc_10();
                } while (child != NULL);
            }
            return heap;
        }
    }
    return NULL;
}

void *AllocFromCurrentHeap(HeapMgr *mgr, u32 size) {
    UnkStruct_020b2690 *heap = mgr->mUnk_00;
    return heap->vfunc_34(size);
}
