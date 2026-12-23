#pragma once

#include "types.h"
#include "main/code_02095940.h"

struct Unk020f4734B;
struct YakumonoAnim;
struct Unk02092d04N;

typedef struct YakumonoCsv {
    /* 00 */ s32 mKindMax;
    /* 04 */ Unk020f4734B *mYakumono;
    /* 08 */ Unk02092d04N *mYakumonoList;
    /* 0c */ YakumonoAnim *mAnimList;
    /* 10 */ void *mFile;
} YakumonoCsv;

YakumonoCsv *ReleaseYakumonoCsv(YakumonoCsv *tables);
YakumonoCsv *LoadYakumonoCsv(YakumonoCsv *tables);

typedef struct YakumonoAnim {
    /* 00 */ AnimChannelCommand *mCommands;
    /* 04 */ s32 mUnk_04;
} YakumonoAnim;
