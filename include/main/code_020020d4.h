#pragma once

#include "types.h"

struct AnimPlayer {
    void Rewind();
    void ResetPlayback();
    void ResetToDefaults();

    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 mAnimIndex;
    /* 0x02 */ s16 mFrameTimer;
    /* 0x04 */ s16 mCommandPos;
    /* 0x06 */ s16 mLoopRemaining;
    /* 0x08 */ s16 mLoopStartPos;
    /* 0x0a */ s16 mUnk_0a;
    /* 0x0c */ s16 mUnk_0c;
    /* 0x0e */ signed char mStepsPerCall;
    /* 0x0f */ u8 mUnk_0f;
};

int func_020020d4(void *player, void *data);
