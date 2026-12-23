#include "main/code_02000dd8.h"
#include "main/code_02000f90.h"
#include "main/code_020b2690.h"
#include "main/code_020b0be8.h"
#include "main/code_020b494c.h"

#pragma thumb on

inline HSN::ObjLinkM<HSN::HeapBase>::Mgr::~Mgr() {}

inline HSN::ObjLinkM<HSN::HeapBase>::~ObjLinkM() {
    func_v8();
}

inline HSN::HeapBase::~HeapBase() {}

inline HSN::HeapExpBase::~HeapExpBase() {}

inline HSN::HeapExp::~HeapExp() {}

static void DeleteHeapExp(HSN::HeapExp *heap) {
    delete heap;
}

static void DeleteHeapExpBase(HSN::HeapExpBase *heap) {
    delete heap;
}

static void DestructHeapExpBase(HSN::HeapExpBase *heap) {
    heap->~HeapExpBase();
}

static void DeleteHeapBase(HSN::HeapBase *heap) {
    delete heap;
}

s32 func_02000ec0() {
    return 0;
}

#pragma thumb off

inline HSN::Initialize::~Initialize() {
    data_020f186c = 0;
    ClearExceptionHandlerPointer(&mUnk_1c);
    data_020f1870 = 0;
    gInitialize = 0;
}

inline HSN::InitializeStd::~InitializeStd() {}

inline UnkStruct_02000e10B::~UnkStruct_02000e10B() {
    gHeapMgr = 0;
}

static void DestructInitializeStd(HSN::InitializeStd *initialize) {
    initialize->~InitializeStd();
}

UnkStruct_02000e10::~UnkStruct_02000e10() {}

#pragma thumb on

static void DestructHeapExp(HSN::HeapExp *heap) {
    heap->~HeapExp();
}

#pragma thumb off
