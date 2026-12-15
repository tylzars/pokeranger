#include "main/code_020415d8.h"

s32 func_020415d8(UnkStruct_020346f0 *a) {
    if (a->mUnk_4cc != 0) {
        if (a->mUnk_3f8 == 3) {
            if (a->mUnk_3f4 == 0) {
                return 0;
            }
            return 3;
        }
        if (a->mUnk_3f8 == 4) {
            if (a->mUnk_3f4 == 0) {
                return 1;
            }
            return 2;
        }
        return a->mUnk_3f4;
    }
    return a->mUnk_3f4;
}
