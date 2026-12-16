#include "main/code_02029d60.h"
#include "main/code_0202a360.h"
#include "main/code_02095d20.h"
#include "main/code_020961bc.h"

#pragma thumb off

void func_02029de4(Unk020295fc *a) {
    if (a->mUnk_20 == 0) {
        return;
    }
    if ((a->mUnk_28 & 0x10) != 0) {
        if (func_0202a3a8(a) == 0) {
            if (a->mUnk_20 != 0) {
                func_02095d20((Unk02095d20 *) a->mUnk_20);
            }
        }
        a->mUnk_20 = 0;
        if (a->mUnk_20 == 0) {
            if (a->mUnk_24 == 0) {
                a->mUnk_28 &= ~0x10;
            }
        }
    } else {
        if (a->mUnk_20 != 0) {
            func_02095d20((Unk02095d20 *) a->mUnk_20);
        }
        a->mUnk_20 = 0;
    }
}

void func_02029d60(Unk020295fc *a) {
    if (a->mUnk_24 == 0) {
        return;
    }
    if ((a->mUnk_28 & 0x10) != 0) {
        if (func_0202a360(a) == 0) {
            if (a->mUnk_24 != 0) {
                func_020961bc((Unk020961bc *) a->mUnk_24);
            }
        }
        a->mUnk_24 = 0;
        if (a->mUnk_20 == 0) {
            if (a->mUnk_24 == 0) {
                a->mUnk_28 &= ~0x10;
            }
        }
    } else {
        if (a->mUnk_24 != 0) {
            func_020961bc((Unk020961bc *) a->mUnk_24);
        }
        a->mUnk_24 = 0;
    }
}
