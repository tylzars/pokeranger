#include "main/code_02064634.h"

void func_02064634(Unk02064634A *a, Unk02064634B *b) {
    if (b != 0) {
        b->mUnk_04 = a->mUnk_00;
        if (a->mUnk_00 != 0) {
            a->mUnk_00->mUnk_00 = b;
        }
        a->mUnk_00 = b;
    }
}
