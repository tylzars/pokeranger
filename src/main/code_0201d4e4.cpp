#include "main/code_0201d4e4.h"

#pragma thumb off

Unk0201d4f8A::Unk0201d4f8A() {
    s32 i;
    data_020f18c4 = mUnk_00;
    for (i = 0; i < 32; i++) {
        mUnk_00[i].mUnk_00 = 0;
        mUnk_00[i].mUnk_04 = 0;
    }
}

Unk0201d4f8A::~Unk0201d4f8A() {
    data_020f18c4 = 0;
}
