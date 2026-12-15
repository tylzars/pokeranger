#include "main/code_02061324.h"

void func_02061324(Unk02061324 *a, s32 b) {
    if (b == 0) {
        a->mUnk_24 = 0;
        a->mUnk_14 = a->mUnk_24;
    } else {
        a->mUnk_20 = a->mUnk_14;
        a->mUnk_24 = 0;
        a->mUnk_1c = 0;
        a->mUnk_1e = b;
    }
    a->mUnk_11 = 0;
}

void func_02061344(Unk02061324 *a, s32 b) {
    if (b == 0) {
        a->mUnk_24 = 0x1000;
        a->mUnk_14 = a->mUnk_24;
    } else {
        a->mUnk_20 = a->mUnk_14;
        a->mUnk_24 = 0x1000;
        a->mUnk_1c = 0;
        a->mUnk_1e = b;
    }
    a->mUnk_11 = 0;
}
