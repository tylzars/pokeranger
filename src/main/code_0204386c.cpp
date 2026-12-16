#include "main/code_0204386c.h"
#include "main/code_02043818.h"
#include "main/code_0203fd6c.h"

#pragma thumb on

void func_02043890(UnkStruct_020346f0 *a) {
    func_02043818(a);
    a->mUnk_4a8 |= 0x40;
    func_0203fd6c(a, 0x15);
}

void func_0204386c(UnkStruct_020346f0 *a) {
    func_02043818(a);
    a->mUnk_4a8 |= 0x80;
    func_0203fd6c(a, 0x15);
}
