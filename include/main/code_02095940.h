#pragma once

#include "types.h"

typedef struct AnimChannelCommand {
    /* 00 */ s32 mOp;
    /* 04 */ s16 mArg1;
    /* 06 */ s16 mArg2;
} AnimChannelCommand;

typedef struct AnimChannel {
    /* 00 */ AnimChannelCommand *mCommand;
    /* 04 */ s16 mLoopCount;
    /* 06 */ s16 mLoopLimit;
    /* 08 */ u16 mUnk_08;
    /* 0a */ s16 mWaitTimer;
} AnimChannel;

void ResetAnimChannel(AnimChannel *channels, s32 channel);
