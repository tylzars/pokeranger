#include "main/code_020438b4.h"
#include "main/code_02043818.h"
#include "main/code_0203fd6c.h"
#include "main/code_0204487c.h"

#pragma thumb on

void func_020438e0(UnkStruct_020346f0 *a) {
    func_02043818(a);
    func_0203fd6c(a, 21);
}

void func_020438b4(UnkStruct_020346f0 *a, s32 b) {
    a->mUnk_6f4 = 1;
    a->mUnk_5f4 = func_0204487c(b);
    func_02043818(a);
    func_0203fd6c(a, 21);
}
