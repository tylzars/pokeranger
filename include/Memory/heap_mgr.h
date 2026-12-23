#pragma once

#include "types.h"
#include "Memory/heap_base.h"

#pragma push
#pragma thumb off

class HeapMgr;

namespace HSN {
class HeapExpBase;
}

extern HeapMgr *gHeapMgr;

class HeapMgrBase {
public:
    HeapMgrBase() {
        gHeapMgr = (HeapMgr *) this;
        mCurrentHeap = NULL;
    }
    ~HeapMgrBase() {
        gHeapMgr = 0;
    }

    /* 00 */ HSN::HeapExpBase *mCurrentHeap;
};

class HeapMgr : public HeapMgrBase {
public:
    HeapMgr() {}
    ~HeapMgr() {}
    void FreeInOwningHeap(u32 address);
    HSN::HeapBase *FindContainingHeap(u32 address, u32 size, HSN::HeapBase *heap);

    /* 04 */ HSN::HeapBase mRootHeap;
};

#pragma pop

void *AllocFromCurrentHeap(HeapMgr *mgr, u32 size);
