#include "main/code_020179d8.h"

s32 func_02017a04(Unk02017a30 *party) {
    u32 i;
    for (i = 0; i < party->mUnk_20; i++) {
        if (func_02017a5c(party, i)) {
            return i;
        }
    }
    return -1;
}

s32 func_020179d8(Unk02017a30 *party) {
    u32 i;
    for (i = 0; i < party->mUnk_20; i++) {
        if (func_02017a30(party, i)) {
            return i;
        }
    }
    return -1;
}
