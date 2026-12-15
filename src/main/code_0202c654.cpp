#include "main/code_0202c654.h"

#pragma thumb off

s32 func_0202c654(Unk0202c654 *a) {
    s32 *p = &a->mUnk_18;
    a->mUnk_18++;
    if (a->mUnk_1c > a->mUnk_20) {
        if (a->mUnk_18 & 1) {
            (*p)++;
        }
    } else {
        if ((a->mUnk_18 & 1) == 0) {
            (*p)++;
        }
    }
    if (a->mUnk_18 & 1) {
        a->mUnk_1c++;
    } else {
        a->mUnk_20++;
    }
    return a->mUnk_18;
}
