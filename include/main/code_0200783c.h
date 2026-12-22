#pragma once

#include "types.h"
#include "main/code_02007048.h"

struct Unk0200783c {
    /* 0x00 */ Billboard *mBillboard;
    /* 0x04 */ u8 pad_04[6];
    /* 0x0a */ s16 mAnimId;
    /* 0x0c */ s16 mPrevAnimId;
    /* 0x0e */ s16 mFrameIndex;
    /* 0x10 */ s16 mPrevFrameIndex;
    /* 0x12 */ u8 pad_12[2];
    /* 0x14 */ s32 mPlayRate;
    /* 0x18 */ s32 mFrameFraction;
};

void func_0200783c(Unk0200783c *anim);
