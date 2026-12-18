#pragma once

#include "types.h"
#include "main/code_020295fc.h"

class UnkStruct_0208e818 {
public:
    UnkStruct_0208e818() : mUnk_0e00(0x20) {
        mUnk_0e4c = 0;
        mUnk_0e50 = 0;
        mUnk_0e52 = 0;
        mUnk_0e54 = 24;
        mUnk_0e56 = 19;
    }

    /* 000 */ u8 mUnk_00[0xe00];
    /* e00 */ Unk020295fc mUnk_0e00;
    /* e4c */ s32 mUnk_0e4c;
    /* e50 */ u16 mUnk_0e50;
    /* e52 */ u16 mUnk_0e52;
    /* e54 */ s16 mUnk_0e54;
    /* e56 */ s16 mUnk_0e56;
};

void func_0208e818(UnkStruct_0208e818 *a, s32 b);
