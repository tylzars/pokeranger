#include "main/code_02044af8.h"

void *func_02044af8(u32 a) {
    u32 i;
    for (i = 0; i < 3; i++) {
        Unk020f39bc *p = &data_020f39bc[i];
        if (p->mUnk_000 == 0) {
            p->mUnk_000 = p->mUnk_004;
            return p->mUnk_004;
        }
    }
    return 0;
}
