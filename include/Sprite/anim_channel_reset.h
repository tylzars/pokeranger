#pragma once

#include "types.h"

// mOpcode values of a yakumono command
#define YAKUMONO_OP_WAIT 1
#define YAKUMONO_OP_STOP 2
#define YAKUMONO_OP_LOOP_START 3
#define YAKUMONO_OP_LOOP_END 4
#define YAKUMONO_OP_OFFSET 5
#define YAKUMONO_OP_RANDOM_OFFSET_X 6
#define YAKUMONO_OP_RANDOM_OFFSET_Y 7
#define YAKUMONO_OP_ADD_OFFSET 8
#define YAKUMONO_OP_TURN 9
#define YAKUMONO_OP_CLIP 10
#define YAKUMONO_OP_ADD_COLOR_FADE 11
#define YAKUMONO_OP_DARKEN 12
#define YAKUMONO_OP_RESTORE_COLOR 13
#define YAKUMONO_OP_ALPHA 14
#define YAKUMONO_OP_RANDOM_EFFECT_OFFSET_X 15
#define YAKUMONO_OP_RANDOM_EFFECT_OFFSET_Y 16
#define YAKUMONO_OP_SPAWN_EFFECT 17
#define YAKUMONO_OP_SHRINK_EFFECTS 18
#define YAKUMONO_OP_STOP_EFFECTS 19
#define YAKUMONO_OP_ACTION 20
#define YAKUMONO_OP_PAUSE_ANIM 21
#define YAKUMONO_OP_RESUME_ANIM 22
#define YAKUMONO_OP_EFFECT_OFFSET 23
#define YAKUMONO_OP_STOP_AND_CARRY 24
#define YAKUMONO_OP_MOVE_Z 25
#define YAKUMONO_OP_SOUND 26
typedef struct AnimChannelCommand {
    /* 00 */ s32 mOpcode;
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
