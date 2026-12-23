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

#define ANIM_CMD_FRAME 0x101
#define ANIM_CMD_CELL 0x102
#define ANIM_CMD_VELOCITY_X 0x103
#define ANIM_CMD_VELOCITY_Y 0x104
#define ANIM_CMD_ACCEL_X 0x105
#define ANIM_CMD_ACCEL_Y 0x106
#define ANIM_CMD_LOOP_START 0x110
#define ANIM_CMD_LOOP_END 0x20
#define ANIM_CMD_STOP 0x50
struct AnimCommand {
    /* 0x00 */ s16 mCode;
    /* 0x02 */ s16 mValue;
};

struct AnimList {
    /* 0x00 */ AnimCommand ***mLists;
    /* 0x04 */ u16 mCount;
};

BOOL SetAnim(AnimPlayer *player, ObjDescEntry *source, s32 animIndex);
