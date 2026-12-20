#include "main/code_0202ac08.h"
#include "main/code_020295fc.h"
#include "main/code_0201dba4.h"

#pragma thumb off

s32 func_0202ac44(u32 *a) {
    u32 m = *a;
    s32 i = 0;
    for (; i < 32; m >>= 1, i++) {
        if ((m & 1) == 0) {
            *a = *a | (1 << i);
            return i;
        }
    }
    return -1;
}

void func_0202ac2c(u32 *a, s32 b) {
    *a = *a & ~(1 << b);
}

Unk020f1984 *func_0202ac08(Unk020295fc *a) {
    if (a->mUnk_28 & 0x20) {
        return data_020f1984;
    }
    return data_020f197c;
}
