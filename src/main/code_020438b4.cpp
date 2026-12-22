#include "main/code_020438b4.h"
#include "main/code_02043818.h"
#include "main/code_0203fd6c.h"
#include "main/code_0204487c.h"

#pragma thumb on

void UnkStruct_020346f0::func_020438e0() {
    func_02043818();
    func_0203fd6c(21);
}

void UnkStruct_020346f0::func_020438b4(s32 b) {
    mUnk_6f4 = 1;
    mUnk_5f4 = func_0204487c(b);
    func_02043818();
    func_0203fd6c(21);
}
