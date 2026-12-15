#include "main/code_02058848.h"

int func_02058848(Unk02058848A *a, Unk02058848B *b) {
    if (b->mUnk_14 != 0) {
        b->mUnk_14->mUnk_18 = b->mUnk_18;
    }
    if (b->mUnk_18 != 0) {
        b->mUnk_18->mUnk_14 = b->mUnk_14;
    }
    if (a->mUnk_00 == b) {
        a->mUnk_00 = b->mUnk_18;
    }
    b->mUnk_18 = 0;
    b->mUnk_14 = 0;
    b->mUnk_10 = 0;
    return 0;
}
