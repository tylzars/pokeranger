#include "main/code_0208cc4c.h"

#pragma thumb on

s32 func_0208cc4c(void *p, s32 q) {
    s32 i;
    for (i = 0; i < 18; i++) {
        if (q == data_020ea2ec[i].mUnk_00) {
            return data_020ea2f0[i].mUnk_00;
        }
    }
    return -1;
}
