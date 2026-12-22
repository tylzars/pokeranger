#include "main/code_02000ec0.h"
#include "main/code_02000dd8.h"

#pragma thumb on

inline HSN::ObjLinkM<HSN::HeapBase>::Mgr::~Mgr() {}

inline HSN::ObjLinkM<HSN::HeapBase>::~ObjLinkM() {
    func_v8();
}

inline HSN::HeapBase::~HeapBase() {}

inline HSN::HeapExpBase::~HeapExpBase() {}

inline HSN::HeapExp::~HeapExp() {}

static void func_02000f54_inline(HSN::HeapExp *a) {
    delete a;
}

static void func_02000f20_inline(HSN::HeapExpBase *a) {
    delete a;
}

static void func_02000ef0_inline(HSN::HeapExpBase *a) {
    a->~HeapExpBase();
}

static void func_02000ec4_inline(HSN::HeapBase *a) {
    delete a;
}

s32 func_02000ec0() {
    return 0;
}

#pragma thumb off
