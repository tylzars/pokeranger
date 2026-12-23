#pragma once

#include "types.h"
#include "Memory/two_end_heap.h"
#include "Memory/two_end_heap_queries.h"
#include "Memory/two_end_heap_init.h"
#include "Math/random_next.h"
#include "Memory/heap_base_class.h"
#include "Mode/game_main_loop.h"
#include "Memory/new_and_block_alloc.h"
#include <memory>

#pragma push
#pragma thumb off

s32 GetCommonDataWord();

namespace HSN {

class HeapExpBase : public HeapBase {
public:
    HeapExpBase(u32 *buffer, s32 size) : HeapBase(buffer, size) {
        mAlignment = 4;
        mReuseFreed = 0;
        mAllocFromLow = 1;
        mMarkBlocks = 0;
    }
    virtual BOOL HasFreedSpace() = 0;
    virtual BOOL HasBlockWithSpan(u32 span) = 0;
    virtual BOOL IsHeapEndBlock(u32 *block) = 0;
    virtual BOOL IsAddressInUse(u32 *address) = 0;

    /* 20 */ u8 mAlignment;
    /* 21 */ u8 mReuseFreed;
    /* 22 */ u8 mAllocFromLow;
    /* 23 */ u8 mMarkBlocks;
};

} // namespace HSN

class HeapMgr : public HeapMgrBase {
public:
    HeapMgr() {}
    ~HeapMgr() {}
    void FreeInOwningHeap(u32 address);
    HSN::HeapBase *FindContainingHeap(u32 address, u32 size, HSN::HeapBase *heap);

    /* 04 */ HSN::HeapBase mRootHeap;
};

namespace HSN {

class HeapExp : public HeapExpBase {
public:
    HeapExp(u32 *buffer, s32 size) : HeapExpBase(buffer, size) {
        InitTwoEndHeap(&mTwoEndHeap, buffer, size);
        mStart = (s32) buffer;
        mSize = size;
    }
    virtual BOOL HasFreedSpace() {
        return HasFreedBlock(&mTwoEndHeap);
    }
    virtual BOOL HasBlockWithSpan(u32 span) {
        return HasBlockOfSpan(&mTwoEndHeap, span);
    }
    virtual BOOL IsHeapEndBlock(u32 *block) {
        return IsEndBlock(&mTwoEndHeap, block);
    }
    virtual BOOL IsAddressInUse(u32 *address) {
        return IsInUsedBlock(&mTwoEndHeap, address);
    }
    virtual s32 GetStart() {
        return mStart;
    }
    virtual s32 GetSize() {
        return mSize;
    }
    virtual s32 CountBlocks() {
        return CountTwoEndBlocks(&mTwoEndHeap);
    }
    virtual s32 GetFreeSize() {
        return GetTwoEndFreeSize(&mTwoEndHeap, mAlignment);
    }
    virtual u32 *AllocBytes(s32 size) {
        return AllocTwoEndBlock(&mTwoEndHeap, size, mAllocFromLow, mAlignment, mReuseFreed, mMarkBlocks);
    }
    virtual void FreeBytes(u32 *block) {
        FreeTwoEndBlock(&mTwoEndHeap, block);
    }
    virtual void WalkBlocks() {
        WalkTwoEndHeap(&mTwoEndHeap);
    }

    /* 24 */ TwoEndHeap mTwoEndHeap;
    /* 2c */ s32 mStart;
    /* 30 */ s32 mSize;
};

class HeapExpBuf : private std::auto_ptr<u8>, public HeapExp {
public:
    HeapExpBuf(u32 size);
    virtual ~HeapExpBuf();
};

} // namespace HSN

#pragma pop
