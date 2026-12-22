#pragma once

#include "types.h"
#include "main/code_02007048.h"

struct Unk02007960 {
    /* 0x00 */ Billboard *mBillboard;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ u8 mIsDirectionSet;
    /* 0x09 */ u8 pad_09;
    /* 0x0a */ s16 mAnimId;
    /* 0x0c */ s16 mPrevAnimId;
    /* 0x0e */ u8 pad_0e[0xe];
    /* 0x1c */ s32 mAngle;
    /* 0x20 */ u32 mDirectionMode;
};

void func_02007960(Unk02007960 *anim);
