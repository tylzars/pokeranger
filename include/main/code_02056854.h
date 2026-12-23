#pragma once

#include "types.h"

// mArrivalWalkKind: the players slide in at once, or after a delay.
#define ARRIVAL_WALK_AT_ONCE 1
#define ARRIVAL_WALK_DELAYED 2
struct BgAnimCommand;

struct MapRecord {
    /* 00 */ char *mName;
    /* 04 */ u16 mCellX;
    /* 06 */ u16 mCellZ;
    /* 08 */ s8 mOffsetX;
    /* 09 */ s8 mOffsetZ;
    /* 0a */ u8 mDirection;
    /* 0b */ u8 mUnk_0b;
    /* 0c */ u8 pad_0c;
    /* 0d */ u8 mIsJumpEndPoint;
    /* 0e */ u8 mArrivalWalkKind;
    /* 0f */ u8 mSpawnsYakumono;
    /* 10 */ u8 mFgmSequenceId;
    /* 11 */ u8 pad_11[0x3];
    /* 14 */ BgAnimCommand *mBgAnimScript;
};
