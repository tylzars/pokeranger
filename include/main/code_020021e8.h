#pragma once

#include "types.h"
#include "main/code_020020d4.h"

struct ObjDescEntry;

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

struct Unk020021e8 {
    /* 0x00 */ AnimList *mAnimList;
};

BOOL SetAnim(AnimPlayer *player, ObjDescEntry *source, s32 animIndex);
