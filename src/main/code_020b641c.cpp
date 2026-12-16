#include "main/code_020b641c.h"
#include "main/code_020b5848.h"
#include "main/unk_types.h"

#pragma thumb off

void func_020b641c(Unk020b63d0 *a) {
    if (a->mUnk_04 == 0) {
        return;
    }
    if (func_020b64b4(a->mUnk_04) == 0) {
        func_020b5848((Unk020b5848 *) data_020f5004, (Unk020b5848B *) a->mUnk_04);
    }
    a->mUnk_04 = 0;
    a->mUnk_00 &= ~4;
}
