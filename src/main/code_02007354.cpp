#include "main/code_02007354.h"
#include "main/code_020071b0.h"

#pragma thumb off

void func_02007354(Unk02007354 *a) {
    if (a->mUnk_04 != 0) {
        a->mUnk_04->mUnk_08 = a->mUnk_08;
    }
    if (a->mUnk_08 != 0) {
        a->mUnk_08->mUnk_04 = a->mUnk_04;
    }
    if (data_020f1894 == a) {
        data_020f1894 = a->mUnk_04;
    }
    a->mUnk_04 = a->mUnk_08 = 0;
}
