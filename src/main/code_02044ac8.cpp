#include "main/code_02044ac8.h"
#include "main/code_02044af8.h"

#pragma thumb on

void func_02044ac8(Unk02044bd4 *a) {
    u32 i;
    for (i = 0; i < 3; i++) {
        Unk020f39bc *p = &data_020f39bc[i];
        if (p->mUnk_000 == a) {
            p->mUnk_000 = 0;
            break;
        }
    }
}
