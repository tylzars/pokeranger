#include "main/code_02046d9c.h"
#include "main/code_02046518.h"

#pragma thumb off

void func_02046d9c(Unk02045a44B *a, int b) {
    if ((a->mUnk_0c & 1) > 0) {
        if (b == 0) {
            func_02045a44(data_020f44b4, a);
        }
    } else if (b != 0) {
        func_02045a78(data_020f44b4, a);
    }
    if (b != 0) {
        a->mUnk_0c |= 1;
    } else {
        a->mUnk_0c &= ~1;
    }
}
