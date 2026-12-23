#pragma once

#include "types.h"
#include "main/code_02001afc.h"

#pragma push
#pragma thumb off

class HeapMgr;

namespace HSN {
class HeapExpBase;
}

struct InitializeParams {
    /* 00 */ s32 mExtraHeapCount;
    /* 04 */ s32 mGxDmaNo;
    /* 08 */ s32 mFsDmaNo;
    /* 0c */ u8 mLoadsFileTable;
};

extern "C" s32 GetAllocSize(s32 arenaId, u32 *ptr);

void main();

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

#pragma pop
