#include "main/code_02065b34.h"
#include "main/code_0201dba4.h"
#include "main/code_0206672c.h"

#pragma thumb off

void func_02065bc8(Unk020f458c *a, u32 b) {
    u32 i = 0;
    s32 z = 0;
    s32 y = 0;
    for (; i < 8; i++, b >>= 1) {
        if ((b & 1) != 0) {
            if (func_0206672c(i) == 1) {
                func_02066744(i, z);
                data_020f4590[i].mUnk_10 = y;
            }
        }
    }
}

void func_02065b6c(s32 a, u32 b, s32 c) {
    u32 i = 0;
    s32 z = 0;
    for (; i < 8; i++, b >>= 1) {
        if ((b & 1) != 0) {
            if (c == func_0206672c(i)) {
                func_02066744(i, z);
                func_02066540(i);
            }
        }
    }
}

s32 func_02065b34(Unk020f458c *a, s32 b, u32 c) {
    if (func_0206675c(b) == 0) {
        return 1;
    }
    return a->mUnk_00[b] <= c;
}
