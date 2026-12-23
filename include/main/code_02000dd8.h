#pragma once

#include "types.h"
#include "main/code_020b2624.h"
#include "main/code_02000d88.h"
#include "main/code_02000b88.h"
#include "main/code_020b20e8.h"
#include <memory>

s32 func_02000ec0();

namespace HSN {

class HeapExpBase : public HeapBase {
public:
    HeapExpBase(u32 *a, s32 b);
    virtual ~HeapExpBase();

    /* 20 */ u8 mAlignment;
    /* 21 */ u8 mReuseFreed;
    /* 22 */ u8 mAllocFromLow;
    /* 23 */ u8 mMarkBlocks;
};

inline HeapExpBase::HeapExpBase(u32 *buffer, s32 size) : HeapBase(buffer, size) {
    mAlignment = 4;
    mReuseFreed = 0;
    mAllocFromLow = 1;
    mMarkBlocks = 0;
}

} // namespace HSN

class UnkStruct_02000e10 : public UnkStruct_02000e10B {
public:
    UnkStruct_02000e10();
    ~UnkStruct_02000e10();

    /* 04 */ HSN::HeapBase mRootHeap;
};

namespace HSN {

class HeapExp : public HeapExpBase {
public:
    HeapExp(u32 *a, s32 b);
    virtual ~HeapExp();
    virtual s32 func_v9();
    virtual s32 func_v10();
    virtual s32 func_v11();
    virtual s32 func_v12();
    virtual u32 *func_v13(s32 a);
    virtual void func_v14(u32 *a);
    virtual void func_v15();
    virtual s32 HasFreedSpace();
    virtual s32 HasBlockWithSpan(u32 a);
    virtual s32 IsHeapEndBlock(u32 a);
    virtual s32 IsAddressInUse(u32 a);

    /* 24 */ TwoEndHeap mTwoEndHeap;
    /* 2c */ s32 mStart;
    /* 30 */ s32 mSize;
};

inline HeapExp::HeapExp(u32 *buffer, s32 size) : HeapExpBase(buffer, size) {
    InitTwoEndHeap(&mTwoEndHeap, buffer, size);
    mStart = (s32) buffer;
    mSize = size;
}

class HeapExpBuf : private std::auto_ptr<u8>, public HeapExp {
public:
    HeapExpBuf(u32 a);
    virtual ~HeapExpBuf();
};

} // namespace HSN
