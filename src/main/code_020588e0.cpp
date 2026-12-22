#include "main/code_020588e0.h"
#include "main/code_020027b8.h"

#pragma thumb on

s32 func_02058914(MapFgmHandle *a) {
    return a->mUnk_1c;
}

Unk020519ccU *func_02058908() {
    return data_020f44d4;
}

s32 func_020588e0(MapFgmHandle *a) {
    if (a->mUnk_10 == 0 && data_020f44d4 != 0) {
        func_02058870(func_02058908(), (Unk02058848B *) a);
        return 1;
    }
    return 0;
}
