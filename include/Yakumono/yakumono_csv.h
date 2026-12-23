#pragma once

#include "types.h"
#include "Sprite/anim_channel_reset.h"
#include "Yakumono/yakumono_reactions.h"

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

typedef struct YakumonoRow {
    /* 00 */ s32 mSecondYakumonoId;
    /* 04 */ s32 mNameTextId;
    /* 08 */ const char **mPictureFileName;
    /* 0c */ u8 pad_0c[0x4];
    /* 10 */ struct YakumonoDrawDesc *mDrawDesc;
    /* 14 */ u16 mPaletteRow;
    /* 16 */ u16 mActionId;
    /* 18 */ AnimChannelCommand *mStartCommands;
    /* 1c */ s32 mDescriptionTextId;
    /* 20 */ YakumonoRequirement mRequirements[4];
} YakumonoRow;

extern YakumonoCsv *gYakumonoCsv;
