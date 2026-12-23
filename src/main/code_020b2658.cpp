#include "main/code_020b2658.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"

#pragma thumb off

void FreeInOwningHeap(void *mgr, u32 address) {
    if (address == 0) {
        return;
    }
    HSN::HeapBase *heap = FindContainingHeap(mgr, address, 0, &gHeapMgr->mRootHeap);
    heap->FreeBytes((u32 *) address);
}
