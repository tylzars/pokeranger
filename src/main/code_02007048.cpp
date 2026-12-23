#include "main/code_02007048.h"

#pragma thumb off

void RestartBillboardAnim(Billboard *billboard) {
    billboard->mUnk_2a0.Rewind();
    billboard->mUnk_58 = billboard->mUnk_5c = billboard->mUnk_60 = 0;
    billboard->mUnk_64 = billboard->mUnk_68 = billboard->mUnk_6c = 0;
}

void ResetBillboardAnim(Billboard *billboard) {
    billboard->mUnk_2a0.ResetToDefaults();
    billboard->mUnk_58 = billboard->mUnk_5c = billboard->mUnk_60 = 0;
    billboard->mUnk_64 = billboard->mUnk_68 = billboard->mUnk_6c = 0;
}
