#include "main/code_02019218.h"

s32 func_02019250(Unk020194b0 *a, u32 b) {
    if (a->mUnk_635[b] != 1) {
        return FALSE;
    }
    if (func_0201a5c8(data_020f18b0, 0x31000000, b) == 1) {
        return TRUE;
    }
    return FALSE;
}

s32 func_02019218(Unk020194b0 *a, u32 b) {
    if (a->mUnk_635[b] != 2) {
        return FALSE;
    }
    if (func_0201a5c8(data_020f18b0, 0x31000000, b) == 1) {
        return TRUE;
    }
    return FALSE;
}
