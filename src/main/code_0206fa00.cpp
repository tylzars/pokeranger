#include "main/code_0206fa00.h"
#include "main/code_0206f9dc.h"

#pragma thumb on

void func_0206fa00(Unk0206fa4c *a) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (a[i].mUnk_00 != 0) {
            if (a[i].mUnk_02 != 0) {
                a[i].mUnk_02 = a[i].mUnk_02 - 1;
            } else {
                func_0206f9dc(a, a[i].mUnk_00);
                break;
            }
        }
    }
    for (; i < 2; i++) {
        a[i].mUnk_00 = a[i + 1].mUnk_00;
        a[i].mUnk_02 = a[i + 1].mUnk_02;
    }
    a[2].mUnk_00 = 0;
}
