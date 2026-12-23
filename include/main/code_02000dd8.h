#pragma once

#include "types.h"
#include "main/code_020b2148.h"
#include "main/code_020b23ec.h"
#include "main/code_020b2624.h"
#include "main/code_020b2bfc.h"
#include "main/code_02000d88.h"
#include "main/code_02000b88.h"
#include "main/code_020b20e8.h"
#include <memory>

#pragma push
#pragma thumb off

s32 func_02000ec0();

namespace HSN {

class HeapExpBase : public HeapBase {
public:
    HeapExpBase(u32 *buffer, s32 size) : HeapBase(buffer, size) {
        mAlignment = 4;
        mReuseFreed = 0;
        mAllocFromLow = 1;
        mMarkBlocks = 0;
    }
    virtual s32 HasFreedSpace() = 0;
    virtual s32 HasBlockWithSpan(u32 span) = 0;
    virtual s32 IsHeapEndBlock(u32 block) = 0;
    virtual s32 IsAddressInUse(u32 address) = 0;

    /* 20 */ u8 mAlignment;
    /* 21 */ u8 mReuseFreed;
    /* 22 */ u8 mAllocFromLow;
    /* 23 */ u8 mMarkBlocks;
};

} // namespace HSN

class UnkStruct_02000e10 : public UnkStruct_02000e10B {
public:
    UnkStruct_02000e10() {}
    ~UnkStruct_02000e10() {}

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
    virtual s32 HasFreedSpace() {
        return HasFreedBlock(&mTwoEndHeap);
    }
    virtual s32 HasBlockWithSpan(u32 span) {
        return HasBlockOfSpan(&mTwoEndHeap, span);
    }
    virtual s32 IsHeapEndBlock(u32 block) {
        return IsEndBlock(&mTwoEndHeap, block);
    }
    virtual s32 IsAddressInUse(u32 address) {
        return IsInUsedBlock(&mTwoEndHeap, address);
    }
    virtual s32 func_v9() {
        return mStart;
    }
    virtual s32 func_v10() {
        return mSize;
    }
    virtual s32 func_v11() {
        return CountTwoEndBlocks(&mTwoEndHeap);
    }
    virtual s32 func_v12() {
        return GetTwoEndFreeSize(&mTwoEndHeap, mAlignment);
    }
    virtual u32 *func_v13(s32 size) {
        return AllocTwoEndBlock(&mTwoEndHeap, size, mAllocFromLow, mAlignment, mReuseFreed, mMarkBlocks);
    }
    virtual void func_v14(u32 *block) {
        FreeTwoEndBlock(&mTwoEndHeap, block);
    }
    virtual void func_v15() {
        WalkTwoEndHeap(&mTwoEndHeap);
    }

    /* 24 */ TwoEndHeap mTwoEndHeap;
    /* 2c */ s32 mStart;
    /* 30 */ s32 mSize;
};

class HeapExpBuf : private std::auto_ptr<u8>, public HeapExp {
public:
    HeapExpBuf(u32 a);
    virtual ~HeapExpBuf();
};

} // namespace HSN

#pragma pop
