#include "main/code_02064f60.h"
#include "main/code_020651f8.h"
#include "main/code_02047210.h"
#include "main/code_0200568c.h"

#pragma thumb off

CollCommon::CollCommon(u8 b, s32 c) {
    mUnk_04 = b;
    mUnk_05 = 0xff;
    mUnk_06 = 0;
    mUnk_07 = 0x21;
    InitCollisionShape(&mUnk_08);
    mUnk_34 = c;
    CollCommon *d = data_020f4584->mUnk_00;
    if (d) {
        d->mUnk_38 = this;
        mUnk_3c = d;
    } else {
        mUnk_3c = NULL;
    }
    data_020f4584->mUnk_00 = this;
}
