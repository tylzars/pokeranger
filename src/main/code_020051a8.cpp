#include "main/code_020051a8.h"
#include "code_020c1b28.h"
#include "main/code_0206549c.h"

#pragma thumb on

s32 func_02005208(UnkStruct_02007bc4 *a) {
    return a->mUnk_3fc;
}

s32 func_020051fc(UnkStruct_02007bc4 *a) {
    return a->mUnk_400;
}

s32 func_020051a8(UnkStruct_02007bc4 *a) {
    s32 b = a->mUnk_3fc;
    s32 c = a->mUnk_400;
    s32 i;
    if (b != 0 && c != 0) {
        for (i = 0; i < 10 && (b < 0 ? -b : b) < 0x1000 && (c < 0 ? -c : c) < 0x1000; i++) {
            b <<= 1;
            c <<= 1;
        }
    }
    return func_020c1b28(-b, c);
}
