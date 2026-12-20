#include "main/code_020b7ac8.h"
#include "main/code_020b7ca4.h"
#include "main/code_020b7cb8.h"
#include "main/code_02001184.h"

#pragma thumb on

// non-matching: size: the second movs r0, #0 before the mvns at +0xc is missing, r0 from the store at +0xa is
// reused; the pool word at +0x20 sits 4 bytes earlier; 4 bytes smaller
UnkStruct_020b7ac8::UnkStruct_020b7ac8() : mUnk_04(0), mUnk_08(-1) {
    func_020b7cb8((s32) data_020f500c, &mUnk_0c);
}

UnkStruct_020b7ac8::~UnkStruct_020b7ac8() {
    func_020b7ca4((s32) data_020f500c, &mUnk_0c);
}
