#include "main/code_02000d88.h"

#pragma thumb off

inline UnkStruct_02000dc8::~UnkStruct_02000dc8() {}

inline UnkStruct_0200103c::~UnkStruct_0200103c() {
    func_v8();
}

inline UnkStruct_02000d88::~UnkStruct_02000d88() {}

static void func_02000d88_inline(UnkStruct_02000d88 *a) {
    a->~UnkStruct_02000d88();
}
