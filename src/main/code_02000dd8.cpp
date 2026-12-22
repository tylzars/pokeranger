#include "main/code_02000dd8.h"
#include "main/code_02000f90.h"
#include "main/code_02000ec0.h"
#include "main/code_02000e10.h"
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

inline HSN::Initialize::~Initialize() {
    data_020f186c = 0;
    func_020b4974(&mUnk_1c);
    data_020f1870 = 0;
    data_020f1868 = 0;
}

inline HSN::InitializeStd::~InitializeStd() {}

inline UnkStruct_02000e10B::~UnkStruct_02000e10B() {
    data_020f1864 = 0;
}

static void func_02000e64_inline(HSN::InitializeStd *a) {
    a->~InitializeStd();
}

UnkStruct_02000e10::~UnkStruct_02000e10() {}

#pragma thumb on

static void func_02000dd8_inline(HSN::HeapExp *a) {
    a->~HeapExp();
}

#pragma thumb off
