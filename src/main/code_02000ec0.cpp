#include "main/code_02000ec0.h"
#include "main/code_02000dd8.h"

#pragma thumb on

inline UnkStruct_02000dc8::~UnkStruct_02000dc8() {}

inline UnkStruct_0200103c::~UnkStruct_0200103c() {
    func_v8();
}

inline UnkStruct_02000d88::~UnkStruct_02000d88() {}

inline UnkStruct_02000ef0::~UnkStruct_02000ef0() {}

inline UnkStruct_02000dd8::~UnkStruct_02000dd8() {}

static void func_02000f54_inline(UnkStruct_02000dd8 *a) {
    delete a;
}

static void func_02000f20_inline(UnkStruct_02000ef0 *a) {
    delete a;
}

static void func_02000ef0_inline(UnkStruct_02000ef0 *a) {
    a->~UnkStruct_02000ef0();
}

static void func_02000ec4_inline(UnkStruct_02000d88 *a) {
    delete a;
}

s32 func_02000ec0() {
    return 0;
}

#pragma thumb off
