#include "main/code_020b4fb0.h"
#include "main/code_020d580c.h"

#pragma thumb on
#pragma optimization_level 0

u8 *func_020b4fb0(Unk020b4f84 *a, const char *b, ...) {
    u32 i;
    if (a->mUnk_20 == 0) {
        return 0;
    }
    for (i = 0; i < a->mUnk_0c; i++) {
        if (func_020d580c((const char *) a->mUnk_28 + a->mUnk_34[i].mUnk_04, b) == 0) {
            return a->mUnk_24 + a->mUnk_34[i].mUnk_00;
        }
    }
    return 0;
}
