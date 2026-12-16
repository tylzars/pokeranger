#include "main/code_020452a0.h"
#include "main/code_020452c4.h"
#include "main/code_02044cc0.h"

#pragma thumb on

void func_020452a0(Unk02044bd4 *a) {
    s32 f = (a->mUnk_65 & 1) != 0;
    if (f) {
        func_020452c4(a);
        func_02044cc0(a);
    }
}
