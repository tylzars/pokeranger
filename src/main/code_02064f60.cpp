#include "main/code_02064f60.h"
#include "main/code_02047210.h"
#include "main/code_0200568c.h"

#pragma thumb off

CollCommon::~CollCommon() {
    if (data_020f4584->mUnk_00 == this) {
        data_020f4584->mUnk_00 = mUnk_3c;
    } else {
        if (mUnk_38 != 0) {
            mUnk_38->mUnk_3c = mUnk_3c;
        }
        if (mUnk_3c != 0) {
            mUnk_3c->mUnk_38 = mUnk_38;
        }
    }
}
