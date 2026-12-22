#include "main/code_020b641c.h"
#include "main/code_020b6494.h"
#include "main/code_020b5848.h"
#include "main/code_020b567c.h"
#include "main/code_02001184.h"

#pragma thumb off

void func_020b641c(Unk020b6494 *a) {
    if (a->mUnk_04 == 0) {
        return;
    }
    if (func_020b64b4(a->mUnk_04) == 0) {
        func_020b5848(data_020f5004, a->mUnk_04);
    }
    a->mUnk_04 = 0;
    a->mUnk_00 &= ~4;
}
