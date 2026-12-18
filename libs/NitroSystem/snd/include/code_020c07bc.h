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
    /* a4 */ u8 mUnk_a4[0x18];
    /* bc */ u8 mUnk_bc;
    /* bd */ u8 mUnk_bd[3];
    /* c0 */ u16 mUnk_c0;
    /* c2 */ u8 mUnk_c2[0x22];
    /* e4 */ NNSSndFader mFader;
    /* f4 */ u8 mUnk_f4[0x18];
    /* 10c */ s32 mActiveFlag : 1;
    /* 10c */ s32 mPlayFlag : 1;
    /* 10c */ s32 mStartFlag : 1;
    /* 10c */ s32 mFadeOutFlag : 1;
    /* 10c */ s32 mUnk_10c_4 : 1;
    /* 10c */ s32 mUnk_10c_5 : 1;
    /* 10c */ s32 mUnk_10c_6 : 26;
    /* 110 */ s32 mFinishCounter;
    /* 114 */ s32 mPrepareFlag;
    /* 118 */ s32 mCommandCount;
    /* 11c */ s32 mAllocChannelCount;
    /* 120 */ u8 mUnk_120;
    /* 121 */ u8 mUnk_121[7];
    /* 128 */ s32 mUnk_128;
    /* 12c */ s32 mUnk_12c;
    /* 130 */ u8 mUnk_130[8];
    /* 138 */ BOOL (*mUnk_138)(s32 a, u32 *b, u32 *c, void *d);
    /* 13c */ void *mUnk_13c;
    /* 140 */ s32 mUnk_140;
    /* 144 */ s32 mUnk_144;
    /* 148 */ u32 *mHandle;
    /* 14c */ s32 mPrio;
    /* 150 */ s32 mInitVolume;
    /* 154 */ s32 mVolume;
    /* 158 */ u32 mUnk_158;
    /* 15c */ BOOL (*mUnk_15c)(struct NNSSndStrmPlayer *a, u32 b);
    /* 160 */ u32 (*mUnk_160)(struct NNSSndStrmPlayer *a);
    /* 164 */ u32 (*mUnk_164)(struct NNSSndStrmPlayer *a, void *b, u32 c, u32 d);
    /* 168 */ void (*mUnk_168)(struct NNSSndStrmPlayer *a);
} NNSSndStrmPlayer;

#ifdef __cplusplus
extern "C" {
#endif

void RemoveCommandByPlayer(NNSFndList *commandList, NNSSndStrmPlayer *player);

#ifdef __cplusplus
}
#endif
