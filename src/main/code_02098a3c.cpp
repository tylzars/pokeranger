#include "main/code_02098a3c.h"
#include "main/code_02097f4c.h"
#include "main/code_02088c34.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"

#pragma thumb on

void func_02098a58(Unk020f4754 *a, s32 b) {
    s32 i;
    for (i = 0; i < 8; i++) {
        UnkStruct_0209a610 *c = a->mUnk_34[i];
        if (c != 0 && b == c->mUnk_4e) {
            c->mUnk_4d |= 0x40;
        }
    }
}

s32 func_02098a3c(Unk020f4754 *a, UnkStruct_0209a610 *b) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (a->mUnk_34[i] == b) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb off
