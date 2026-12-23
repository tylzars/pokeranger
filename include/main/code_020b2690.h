#pragma once

#include "types.h"

class HeapView {
public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0c();
    virtual HeapView *GetNextHeap();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1c();
    virtual void vfunc_20();
    virtual u32 GetStart();
    virtual u32 GetSize();
    virtual void vfunc_2c();
    virtual void vfunc_30();
    virtual void *AllocBytes(u32 a);
    virtual void FreeBytes(u32 a);

    /* 0x04 */ u8 pad_04[0x14];
    /* 0x18 */ HeapView *mFirstChild;
    /* 0x1c */ u8 mUnk_1c[0x4];
    /* 0x20 */ u8 mAlignment;
    /* 0x21 */ u8 mReuseFreed;
    /* 0x22 */ u8 mAllocFromLow;
};

struct HeapMgr {
    /* 0x00 */ HeapView *mCurrentHeap;
    /* 0x04 */ HeapView mRootHeap;
};

void *AllocFromCurrentHeap(HeapMgr *mgr, u32 size);
HeapView *FindContainingHeap(void *mgr, u32 address, u32 size, HeapView *heap);
