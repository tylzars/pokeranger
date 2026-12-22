#include "main/code_02017a30.h"

s32 func_02017a5c(Unk02017a30 *party, u32 index) {
    if (index < party->mUnk_20) {
        s32 isMatch = 0;
        if (party->mUnk_24[index].mUnk_00 == 1) {
            if (party->mUnk_24[index].mUnk_0e == 0xff00) {
                isMatch = 1;
            }
        }
        return isMatch;
    }
    return FALSE;
}

s32 func_02017a30(Unk02017a30 *party, u32 index) {
    if (index < party->mUnk_20) {
        s32 isMatch = 0;
        if (party->mUnk_24[index].mUnk_00 == 1) {
            if (party->mUnk_24[index].mUnk_0e == 0xff02) {
                isMatch = 1;
            }
        }
        return isMatch;
    }
    return FALSE;
}
