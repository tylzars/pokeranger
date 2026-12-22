#include "main/code_02043054.h"
#include "main/code_02042474.h"
#include "main/code_0203fd6c.h"

#pragma thumb on

void UnkStruct_020346f0::func_02043054(s32 b) {
    func_02042474();
    if (b > 10) {
        SetState(57);
    } else {
        SetState(58);
    }
}

#pragma thumb off
