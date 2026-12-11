#pragma once

#include "types.h"
#include "linked_list_ops.h"

typedef struct NNSSndPlayer {
    /* 00 */ NNSFndList mPlayerList;
    /* 0c */ NNSFndList mHeapList;
    /* 18 */ u32 mPlayableSeqCount;
    /* 1c */ s32 mAllocChBitFlag;
    /* 20 */ u8 mVolume;
    /* 21 */ u8 mUnk_21[3];
} NNSSndPlayer;

#ifdef __cplusplus
extern "C" {
#endif

void NNS_SndPlayerSetPlayableSeqCount(s32 index, s32 seqCount);

#ifdef __cplusplus
}
#endif
