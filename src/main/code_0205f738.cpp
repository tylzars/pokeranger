#include "main/code_0205f738.h"

#pragma thumb on

void func_0205f738(Unk0205f738 *a, int b, int c) {
    if (c == -1) {
        c = 0x78;
    }
    if (b) {
        a->mUnk_45 = 1;
        func_02061344(&a->mUnk_118, c);
    } else {
        a->mUnk_45 = 0;
        func_02061324(&a->mUnk_118, c);
    }
}
