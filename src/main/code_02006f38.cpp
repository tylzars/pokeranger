#include "main/code_02006f38.h"
#include "main/code_02007010.h"

#pragma thumb off

void InitBillboard(Billboard *billboard) {
    billboard->mUnk_87 = 0;
    billboard->mUnk_48 = 0;
    billboard->mUnk_30 = NULL;
    billboard->mUnk_34 = NULL;
    billboard->mUnk_38 = NULL;
    billboard->mUnk_4c.z = 0;
    billboard->mUnk_4c.y = billboard->mUnk_4c.z;
    billboard->mUnk_4c.x = billboard->mUnk_4c.y;
    billboard->mUnk_80 = 0;
    billboard->mUnk_7e = 0;
    billboard->mUnk_7c = billboard->mUnk_7e;
    billboard->mUnk_84 = 4;
    billboard->mUnk_86 = 0xff;
    billboard->mUnk_82 = 0;
    billboard->mUnk_70.z = 0x1000;
    billboard->mUnk_70.y = billboard->mUnk_70.z;
    billboard->mUnk_70.x = billboard->mUnk_70.y;
    RestartBillboardAnim(billboard);
    ResetBillboardColors(billboard);
}
