#include "main/code_020950cc.h"
#include "main/code_0209442c.h"
#include "main/code_02090d04.h"
#include "main/code_02091280.h"
#include "main/code_02040018.h"
#include "main/code_02059db8.h"

#pragma thumb off

s32 func_020950cc(Unk02040018E *a, s32 b) {
    if (b != -1 && a->mUnk_19e4 != 0) {
        return func_02058e4c(a->mUnk_19e4, b);
    }
    return 0;
}

Unk020935ecB *func_02095104(void *a, s32 b) {
    if (a != 0 && ((Unk02040018E *) a)->mUnk_19e4 != 0) {
        return (Unk020935ecB *) func_02058e9c(((Unk02040018E *) a)->mUnk_19e4, b);
    }
    return 0;
}
