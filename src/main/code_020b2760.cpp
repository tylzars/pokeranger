#include "main/code_020b2760.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"

#pragma thumb off

HSN::HeapBase::HeapBase(u32 *buffer, s32 size) {
    HeapView *parent = FindContainingHeap(gHeapMgr, (u32) buffer, size, &gHeapMgr->mRootHeap);
    func_v5((Mgr *) ((u8 *) parent + 16));
}
