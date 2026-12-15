#include "main/code_0202a3f0.h"

#pragma thumb off

int func_0202a428(Unk0202a3f0 *a, Unk0202a3f0 *b) {
    for (; b != 0; b = b->mUnk_44) {
        if (b != a && b->mUnk_20 == a->mUnk_20) {
            break;
        }
    }
    if (b == 0) {
        return 0;
    }
    return 1;
}

int func_0202a3f0(Unk0202a3f0 *a, Unk0202a3f0 *b) {
    for (; b != 0; b = b->mUnk_44) {
        if (b != a && b->mUnk_24 == a->mUnk_24) {
            break;
        }
    }
    if (b == 0) {
        return 0;
    }
    return 1;
}
