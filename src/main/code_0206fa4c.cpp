#include "main/code_0206fa4c.h"

#pragma thumb on

void func_0206fa4c(Unk0206fa4c *p, s32 q) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (q == p[i].mUnk_00) {
            return;
        }
        if (p[i].mUnk_00 == 0) {
            p[i].mUnk_00 = q;
            p[i].mUnk_02 = 6;
            return;
        }
    }
}
