#include "main/code_0202c23c.h"
#include "main/code_020b51f8.h"
#include "main/code_0201c9c4.h"
#include "main/code_0201cf54.h"
#include "main/code_0202c330.h"
#include "main/code_0201ce4c.h"
#include "main/code_0201cff4.h"
#include "main/code_0201c968.h"
#include "main/code_02003260.h"

#pragma thumb off

Bg::Bg(u16 b) {
    *(const void **) this = data_020e64c4;
    mUnk_04 = 0;
    mUnk_08 = 0;
    mUnk_0c = 0;
    mUnk_10 = 0;
    mUnk_14 = b;
    mUnk_18 = 0;
    mUnk_1a = 0;
    mUnk_1c = 0;
    func_0202c330(this, func_0202c35c(this));
}
#pragma thumb on

#pragma thumb off

Bg::~Bg() {
    *(const void **) this = data_020e64c4;
    if ((mUnk_14 & 0x200) == 0 && mUnk_10 != 0) {
        func_020b20b0(mUnk_10);
    }
    if (mUnk_0c != 0) {
        func_0201cf54(data_020f18c0, mUnk_0c);
    }
    if (mUnk_08 != 0) {
        func_0201c970(data_020f18bc, mUnk_08);
    }
    if (mUnk_20 != 0) {
        mUnk_20->mUnk_24 = mUnk_24;
    }
    if (mUnk_24 != 0) {
        mUnk_24->mUnk_20 = mUnk_20;
    } else {
        *func_0202c35c(this) = mUnk_20;
    }
}
#pragma thumb on
