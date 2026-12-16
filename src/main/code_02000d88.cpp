#include "main/code_02000d88.h"

#pragma thumb off

inline UnkStruct_02000dc8::~UnkStruct_02000dc8() {}

inline UnkStruct_0200103c::~UnkStruct_0200103c() {
    func_020010b8();
}

// non-matching: size: the D0 copy this definition emits is 0x48 bytes (ARM) where the function at its address is 0x2c
// bytes (Thumb)
UnkStruct_02000d88::~UnkStruct_02000d88() {}
