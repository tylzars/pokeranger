#include "main/code_02002e6c.h"

void func_02002e6c(void *a, Unk02003260A *b) {
    if (b != 0) {
        if (b->mUnk_464 != 0) {
            b->mUnk_464->~Control();
        }
        b->mUnk_464 = 0;
    }
}
