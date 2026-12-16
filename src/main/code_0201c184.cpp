#include "main/code_0201c184.h"

#pragma thumb on

BOOL func_0201c184(void *a, Unk0201c184 *b) {
    if (b->mUnk_00 == 0) {
        return TRUE;
    }
    if (b->mUnk_04 == 0) {
        if (b->mUnk_08 == func_0201c21c(a, b->mUnk_00)) {
            return TRUE;
        }
        return 0;
    }
    if (b->mUnk_04 == 1) {
        if (b->mUnk_08 != func_0201c21c(a, b->mUnk_00)) {
            return TRUE;
        }
        return 0;
    }
    if (b->mUnk_04 == 2) {
        if (func_0201c21c(a, b->mUnk_00) < b->mUnk_08) {
            return TRUE;
        }
        return 0;
    }
    if (b->mUnk_04 == 3) {
        if (func_0201c21c(a, b->mUnk_00) > b->mUnk_08) {
            return TRUE;
        }
        return 0;
    }
    if (b->mUnk_04 == 4) {
        if (func_0201c21c(a, b->mUnk_00) <= b->mUnk_08) {
            return TRUE;
        }
        return 0;
    }
    if (b->mUnk_04 == 5) {
        if (func_0201c21c(a, b->mUnk_00) >= b->mUnk_08) {
            return TRUE;
        }
        return 0;
    }
    return 0;
}
