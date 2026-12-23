#include "main/code_02019218.h"

s32 func_02019250(PlayerRecord *a, u32 b) {
    if (a->mUnk_635[b] != 1) {
        return FALSE;
    }
    if (GetStatEntry(gPlayStats, 0x31000000, b) == 1) {
        return TRUE;
    }
    return FALSE;
}

s32 func_02019218(PlayerRecord *a, u32 b) {
    if (a->mUnk_635[b] != 2) {
        return FALSE;
    }
    if (GetStatEntry(gPlayStats, 0x31000000, b) == 1) {
        return TRUE;
    }
    return FALSE;
}
