#include "main/code_02000d88.h"

#pragma thumb off

inline HSN::ObjLinkM<HSN::HeapBase>::Mgr::~Mgr() {}

inline HSN::ObjLinkM<HSN::HeapBase>::~ObjLinkM() {
    func_v8();
}

inline HSN::HeapBase::~HeapBase() {}

static void func_02000d88_inline(HSN::HeapBase *a) {
    a->~HeapBase();
}
