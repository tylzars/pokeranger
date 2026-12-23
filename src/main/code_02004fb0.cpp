#include "main/code_02004fb0.h"
#include "main/code_0206549c.h"

#pragma thumb on

void UnkStruct_02007bc4::func_02004fdc(s32 enabled) {
    if (enabled) {
        if ((mUnk_41c & 0x20) == 0) {
            mUnk_41c |= 0x20;
        }
    } else {
        mUnk_41c &= ~0x30;
    }
}

void UnkStruct_02007bc4::func_02004fb0(s32 enabled) {
    if (enabled) {
        if ((mUnk_41c & 0x80) == 0) {
            mUnk_41c |= 0x80;
        }
    } else {
        mUnk_41c &= ~0xc0;
    }
}
