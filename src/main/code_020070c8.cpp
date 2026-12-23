#include "main/code_020070c8.h"
#include "main/code_0200710c.h"

#pragma thumb off

void SetBillboardDataAndRestart(Billboard *billboard, Unk02007048B *data) {
    SetBillboardData(billboard, data);
    billboard->mUnk_2a0.ResetPlayback();
    billboard->mUnk_60 = 0;
    billboard->mUnk_5c = billboard->mUnk_60;
    billboard->mUnk_58 = billboard->mUnk_5c;
    billboard->mUnk_6c = 0;
    billboard->mUnk_68 = billboard->mUnk_6c;
    billboard->mUnk_64 = billboard->mUnk_68;
}
