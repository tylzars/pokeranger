#include "Memory/heap_base.h"
#include "Memory/heap_find_and_current_alloc.h"
#include "Mode/game_main_loop.h"

#pragma thumb off

HSN::HeapBase::HeapBase(u32 *buffer, s32 size) {
    HSN::HeapBase *parent = gHeapMgr->FindContainingHeap((u32) buffer, size, &gHeapMgr->mRootHeap);
    AddToList(&parent->mChildHeaps);
}
