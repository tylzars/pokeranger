#include "main/code_020b63d0.h"
#include "main/code_020b6494.h"
#include "main/code_020b567c.h"
#include "main/code_02001184.h"

#pragma thumb off

void func_020b63d0(Unk020b6494 *a) {
    if (a->mUnk_08 == 0) {
        return;
    }
    if (func_020b64b4(a->mUnk_08) == 0) {
        func_020b567c(data_020f5004, a->mUnk_08);
    }
    a->mUnk_08 = 0;
    a->mUnk_00 &= ~8;
}
