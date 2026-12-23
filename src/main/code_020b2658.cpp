#include "main/code_020b2658.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"

#pragma thumb off

void FreeInOwningHeap(void *mgr, u32 address) {
    if (address == 0) {
        return;
    }
    HeapView *heap = FindContainingHeap(mgr, address, 0, &data_020f1864->mRootHeap);
    heap->FreeBytes(address);
}
