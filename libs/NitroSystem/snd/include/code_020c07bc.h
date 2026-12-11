#pragma once

#include "types.h"
#include "file_archive_access_2.h"
#include "linked_list_ops.h"
#include "sound_archive_load.h"
#include "sound_fader.h"
#include "sound_stream_control.h"
#include "sound_archive_stream.h"

// A stream player: its stream, file, fader and the active, play, start and fade out flags.
typedef struct NNSSndStrmPlayer {
    /* 00 */ NNSSndStrm mStream;
    /* 5c */ FSFile mFile;
    /* a4 */ u8 mUnk_a4[0x40];
    /* e4 */ NNSSndFader mFader;
    /* f4 */ u8 mUnk_f4[0x18];
    /* 10c */ s32 mActiveFlag : 1;
    /* 10c */ s32 mPlayFlag : 1;
    /* 10c */ s32 mStartFlag : 1;
    /* 10c */ s32 mFadeOutFlag : 1;
    /* 10c */ s32 mUnk_10c_4 : 28;
    /* 110 */ s32 mFinishCounter;
    /* 114 */ s32 mPrepareFlag;
    /* 118 */ s32 mCommandCount;
    /* 11c */ s32 mAllocChannelCount;
    /* 120 */ u8 mUnk_120[0x28];
    /* 148 */ u32 *mHandle;
    /* 14c */ u8 mPrio[4];
    /* 150 */ s32 mInitVolume;
    /* 154 */ s32 mVolume;
    /* 158 */ u8 mUnk_158[4];
    /* 15c */ u8 mUnk_15c[4];
    /* 160 */ void (*mUnk_160)(struct NNSSndStrmPlayer *a);
} NNSSndStrmPlayer;

#ifdef __cplusplus
extern "C" {
#endif

void RemoveCommandByPlayer(NNSFndList *commandList, NNSSndStrmPlayer *player);

#ifdef __cplusplus
}
#endif
