#include "main/code_02065784.h"

#pragma thumb on

// Starts a shake pattern unless a higher one is running; 0 stops, 5 to 8 repeat.
void func_02065784(Unk02065784 *shake, s32 patternId) {
    if (patternId > 8) {
        return;
    }
    if (patternId == 0) {
        shake->mUnk_28 = 0;
        shake->mUnk_2e = 0;
        shake->mUnk_30 = 0;
        shake->mUnk_2c = 0;
        return;
    }
    if (shake->mUnk_28 != 0 && shake->mUnk_28 > patternId) {
        return;
    }
    if ((u32) (patternId - 5) <= 3) {
        shake->mUnk_01 = 1;
    } else {
        shake->mUnk_01 = 0;
    }
    shake->mUnk_28 = patternId;
    shake->mUnk_2e = 0;
    shake->mUnk_30 = 0;
    shake->mUnk_2c = 0;
}
