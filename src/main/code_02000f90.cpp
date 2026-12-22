#include "main/code_02000f90.h"
#include "main/code_020b2148.h"
#include "main/code_020b2bfc.h"
#include "main/code_02000d88.h"
#include "main/code_02000dd8.h"
#include "main/code_02000e10.h"
#include "main/code_020b23ec.h"
#include "main/code_020b494c.h"

#pragma thumb off

Unk020b0e6cB *data_020f1870;
HSN::Initialize *data_020f1868;
s32 *data_020f186c;

inline HSN::ObjLinkM<HSN::HeapBase>::~ObjLinkM() {
    func_v8();
}

inline HSN::ObjLinkM<HSN::HeapBase>::Mgr::~Mgr() {}

void HSN::HeapExp::func_v15() {
    WalkTwoEndHeap(&mUnk_24);
}

void HSN::HeapExp::func_v14(u32 *a) {
    FreeTwoEndBlock(&mUnk_24, a);
}

u32 *HSN::HeapExp::func_v13(s32 a) {
    return AllocTwoEndBlock(&mUnk_24, a, mUnk_22, mUnk_20, mUnk_21, mUnk_23);
}

s32 HSN::HeapExp::func_v12() {
    return GetTwoEndFreeSize(&mUnk_24, mUnk_20);
}

s32 HSN::HeapExp::func_v11() {
    return CountTwoEndBlocks(&mUnk_24);
}

s32 HSN::HeapExp::func_v10() {
    return mUnk_30;
}

s32 HSN::HeapExp::func_v9() {
    return mUnk_2c;
}

s32 HSN::HeapExp::func_v19(u32 a) {
    return IsInUsedBlock(&mUnk_24, a);
}

s32 HSN::HeapExp::func_v18(u32 a) {
    return IsEndBlock(&mUnk_24, a);
}

s32 HSN::HeapExp::func_v17(u32 a) {
    return HasBlockOfSpan(&mUnk_24, a);
}

s32 HSN::HeapExp::func_v16() {
    return HasFreedBlock(&mUnk_24);
}

void HSN::HeapBase::func_v15() {}

void HSN::HeapBase::func_v14(u32 *a) {}

u32 *HSN::HeapBase::func_v13(s32 a) {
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

static void func_0200106c_inline(HSN::ObjLinkM<HSN::HeapBase>::Mgr *a) {
    delete a;
}

static void func_0200103c_inline(HSN::ObjLinkM<HSN::HeapBase> *a) {
    delete a;
}

HSN::Initialize::~Initialize() {
    data_020f186c = 0;
    func_020b4974(&mUnk_1c);
    data_020f1870 = 0;
    data_020f1868 = 0;
}

void HSN::Initialize::func_02000fe0() {}
