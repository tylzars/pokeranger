#pragma once

#include "types.h"

// AnimPlayer flag bit: playback does not advance while it is set.
#define ANIM_FLAG_PAUSED 1
struct ObjDescEntry;

struct AnimPlayer {
    AnimPlayer();
    void Rewind();
    void ResetPlayback();
    void ResetToDefaults();
    BOOL IsAnimEnding(ObjDescEntry *data);

    /* 0x00 */ u8 mCellIndex;
    /* 0x01 */ u8 mAnimIndex;
    /* 0x02 */ s16 mFrameTimer;
    /* 0x04 */ s16 mCommandPos;
    /* 0x06 */ s16 mLoopRemaining;
    /* 0x08 */ s16 mLoopStartPos;
    /* 0x0a */ s16 mOffsetX;
    /* 0x0c */ s16 mOffsetY;
    /* 0x0e */ signed char mStepsPerCall;
    /* 0x0f */ u8 mFlags;
};
