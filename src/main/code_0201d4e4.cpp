#include "main/code_0201d4e4.h"

#pragma thumb off

void func_0201d4f8(Unk0201d38c *a) {
    s32 i;
    data_020f18c4 = a;
    for (i = 0; i < 32; i++) {
        a[i].mUnk_00 = 0;
        a[i].mUnk_04 = 0;
    }
}

Unk0201d38c *func_0201d4e4(Unk0201d38c *a) {
    data_020f18c4 = 0;
    return a;
}
