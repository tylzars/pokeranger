#pragma once

#include "types.h"
#include "Runtime/hsn_templates.h"

#pragma push
#pragma thumb off

namespace HSN {

class HeapBase : public ObjLinkM<HeapBase> {
public:
    HeapBase() {}
    HeapBase(u32 *buffer, s32 size);
    virtual s32 GetStart() {
        return 0;
    }
    virtual s32 GetSize() {
        return -16;
    }
    virtual s32 CountBlocks() {
        return 0;
    }
    virtual s32 GetFreeSize() {
        return 0;
    }
    virtual u32 *AllocBytes(s32 size) {
        return NULL;
    }
    virtual void FreeBytes(u32 *block) {}
    virtual void WalkBlocks() {}

    /* 10 */ Mgr mChildHeaps;
};

} // namespace HSN

#pragma pop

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
