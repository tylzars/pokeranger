#include "main/code_02000dd8.h"

#pragma thumb on

// non-matching: size: the D1 copy this definition emits is 0xc bytes (Thumb) where the function at its address is 0x10
// bytes (ARM); the D0 copy is 0x14 bytes where it is 0x20
inline UnkStruct_02000dc8::~UnkStruct_02000dc8() {}

inline UnkStruct_0200103c::~UnkStruct_0200103c() {
    func_020010b8();
}

inline UnkStruct_02000d88::~UnkStruct_02000d88() {}

inline UnkStruct_02000ef0::~UnkStruct_02000ef0() {}

UnkStruct_02000dd8::~UnkStruct_02000dd8() {}

#pragma thumb off
