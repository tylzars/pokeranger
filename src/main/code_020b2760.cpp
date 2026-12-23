#include "main/code_020b2760.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"

#pragma thumb off

HSN::HeapBase::HeapBase(u32 *buffer, s32 size) {
    HSN::HeapBase *parent = gHeapMgr->FindContainingHeap((u32) buffer, size, &gHeapMgr->mRootHeap);
    AddToList(&parent->mChildHeaps);
}
