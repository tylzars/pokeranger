#include "main/code_020138ec.h"
#include "main/code_02002760.h"
#include "main/code_02014158.h"

#pragma thumb off

inline UnkStruct_02002760::~UnkStruct_02002760() {
    mUnk_04 = 0;
}

// non-matching: size: the D0 copy this definition emits is 0x34 bytes (ARM) where the function at its address is 0x20
// bytes (Thumb); the D1 copy matches
UnkStruct_020138ec::~UnkStruct_020138ec() {}
