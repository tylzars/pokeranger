#include "main/code_02000ec0.h"
#include "main/code_02000dd8.h"

#pragma thumb on

// non-matching: size: the D1 copy this definition emits is 0xc bytes (Thumb) where the function at its address is 0x10
// bytes (ARM); the D0 copy is 0x14 bytes where it is 0x20
inline UnkStruct_02000dc8::~UnkStruct_02000dc8() {}

inline UnkStruct_0200103c::~UnkStruct_0200103c() {
    func_020010b8();
}

// non-matching: size, call: the D0 copy is 0x1c bytes instead of 0x3c; it calls the UnkStruct_02000ef0 destructor with
// bl instead of storing the three vtables, the pointer at +0x10 and the base vtable inline
UnkStruct_02000dd8::~UnkStruct_02000dd8() {}

// non-matching: size, call: the D1 copy is 0x14 bytes instead of 0x30 and the D0 copy 0x1c instead of 0x34; both call
// the UnkStruct_02000d88 destructor with bl instead of storing the vtables and calling the virtual at offset 32 inline
UnkStruct_02000ef0::~UnkStruct_02000ef0() {}

UnkStruct_02000d88::~UnkStruct_02000d88() {}

s32 func_02000ec0() {
    return 0;
}

#pragma thumb off
