#include "main/code_020415d8.h"

s32 UnkStruct_020346f0::func_020415d8() {
    if (mUnk_4cc != 0) {
        if (mUnk_3f8 == 3) {
            if (mUnk_3f4 == 0) {
                return 0;
            }
            return 3;
        }
        if (mUnk_3f8 == 4) {
            if (mUnk_3f4 == 0) {
                return 1;
            }
            return 2;
        }
        return mUnk_3f4;
    }
    return mUnk_3f4;
}
