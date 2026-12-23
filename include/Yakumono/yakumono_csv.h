#pragma once

#include "types.h"
#include "Sprite/anim_channel_reset.h"

struct YakumonoRow;
struct YakumonoAnim;
struct YakumonoListSlot;

typedef struct YakumonoCsv {
    YakumonoCsv();
    ~YakumonoCsv();
    /* 00 */ s32 mKindMax;
    /* 04 */ YakumonoRow *mYakumono;
    /* 08 */ YakumonoListSlot *mYakumonoList;
    /* 0c */ YakumonoAnim *mAnimList;
    /* 10 */ void *mFile;
} YakumonoCsv;

typedef struct YakumonoAnim {
    /* 00 */ AnimChannelCommand *mCommands;
    /* 04 */ s32 mUnk_04;
} YakumonoAnim;
