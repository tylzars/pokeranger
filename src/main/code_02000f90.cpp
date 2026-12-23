#include "main/code_02000f90.h"
#include "main/code_020b2148.h"
#include "main/code_020b2bfc.h"
#include "main/code_02000d88.h"
#include "main/code_02000dd8.h"
#include "main/code_020b23ec.h"
#include "main/code_020b494c.h"

#pragma thumb off

Unk020b0e6cB *data_020f1870;
HSN::Initialize *gInitialize;
s32 *data_020f186c;

inline HSN::ObjLinkM<HSN::HeapBase>::~ObjLinkM() {
    func_v8();
}

inline HSN::ObjLinkM<HSN::HeapBase>::Mgr::~Mgr() {}

void HSN::HeapExp::func_v15() {
    WalkTwoEndHeap(&mTwoEndHeap);
}

void HSN::HeapExp::func_v14(u32 *block) {
    FreeTwoEndBlock(&mTwoEndHeap, block);
}

u32 *HSN::HeapExp::func_v13(s32 size) {
    return AllocTwoEndBlock(&mTwoEndHeap, size, mAllocFromLow, mAlignment, mReuseFreed, mMarkBlocks);
}

s32 HSN::HeapExp::func_v12() {
    return GetTwoEndFreeSize(&mTwoEndHeap, mAlignment);
}

s32 HSN::HeapExp::func_v11() {
    return CountTwoEndBlocks(&mTwoEndHeap);
}

s32 HSN::HeapExp::func_v10() {
    return mSize;
}

s32 HSN::HeapExp::func_v9() {
    return mStart;
}

s32 HSN::HeapExp::IsAddressInUse(u32 address) {
    return IsInUsedBlock(&mTwoEndHeap, address);
}

s32 HSN::HeapExp::IsHeapEndBlock(u32 block) {
    return IsEndBlock(&mTwoEndHeap, block);
}

s32 HSN::HeapExp::HasBlockWithSpan(u32 span) {
    return HasBlockOfSpan(&mTwoEndHeap, span);
}

s32 HSN::HeapExp::HasFreedSpace() {
    return HasFreedBlock(&mTwoEndHeap);
}

void HSN::HeapBase::func_v15() {}

void HSN::HeapBase::func_v14(u32 *block) {}

u32 *HSN::HeapBase::func_v13(s32 size) {
    return 0;
}

s32 HSN::HeapBase::func_v12() {
    return 0;
}

s32 HSN::HeapBase::func_v11() {
    return 0;
}

s32 HSN::HeapBase::func_v10() {
    return -16;
}

s32 HSN::HeapBase::func_v9() {
    return 0;
}

static void DeleteHeapLinkMgr(HSN::ObjLinkM<HSN::HeapBase>::Mgr *mgr) {
    delete mgr;
}

static void DeleteHeapLink(HSN::ObjLinkM<HSN::HeapBase> *link) {
    delete link;
}

HSN::Initialize::~Initialize() {
    data_020f186c = 0;
    ClearExceptionHandlerPointer(&mUnk_1c);
    data_020f1870 = 0;
    gInitialize = 0;
}

void HSN::Initialize::func_02000fe0() {}
