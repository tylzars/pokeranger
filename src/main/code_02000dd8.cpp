#include "main/code_02000dd8.h"

#pragma thumb on

inline HSN::ObjLinkM<HSN::HeapBase>::Mgr::~Mgr() {}

inline HSN::ObjLinkM<HSN::HeapBase>::~ObjLinkM() {
    func_v8();
}

inline HSN::HeapBase::~HeapBase() {}

inline HSN::HeapExpBase::~HeapExpBase() {}

inline HSN::HeapExp::~HeapExp() {}

static void func_02000dd8_inline(HSN::HeapExp *a) {
    a->~HeapExp();
}

#pragma thumb off
