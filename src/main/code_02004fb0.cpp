#include "main/code_02004fb0.h"
#include "main/code_0206549c.h"

#pragma thumb on

void func_02004fdc(UnkStruct_02007bc4 *a, s32 b) {
    if (b) {
        if ((a->mUnk_41c & 0x20) == 0) {
            a->mUnk_41c |= 0x20;
        }
    } else {
        a->mUnk_41c &= ~0x30;
    }
}

void func_02004fb0(UnkStruct_02007bc4 *a, s32 b) {
    if (b) {
        if ((a->mUnk_41c & 0x80) == 0) {
            a->mUnk_41c |= 0x80;
        }
    } else {
        a->mUnk_41c &= ~0xc0;
    }
}
