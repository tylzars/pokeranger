#include "main/code_020140ac.h"

#pragma thumb off

void func_020140ac(Unk02003260A *a, s32 b) {
    a->mUnk_3cc = b;
    if (a->mUnk_418 & 0x800) {
        a->mUnk_6a8 = b;
        a->mUnk_694 = 0;
    }
}
