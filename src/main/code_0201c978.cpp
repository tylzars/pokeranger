#include "main/code_0201c978.h"
#include "main/code_020b54bc.h"

#pragma thumb on

void func_0201c978(Unk0201c9c4 *a, Unk020b5214B **b) {
    if (b != 0) {
        if (*b != 0) {
            func_020b54bc((Unk020b54bc *) *b);
            func_020b5354(&a->mUnk_ab0, *b, 1, 1);
        }
        *b = 0;
    }
}
