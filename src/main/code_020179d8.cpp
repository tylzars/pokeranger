#include "main/code_020179d8.h"

s32 func_02017a04(Unk02017a30 *a) {
    u32 i;
    for (i = 0; i < a->mUnk_20; i++) {
        if (func_02017a5c(a, i)) {
            return i;
        }
    }
    return -1;
}

s32 func_020179d8(Unk02017a30 *a) {
    u32 i;
    for (i = 0; i < a->mUnk_20; i++) {
        if (func_02017a30(a, i)) {
            return i;
        }
    }
    return -1;
}
