#pragma once

#include "types.h"
#include "file_archive_access_2.h"
#include "linked_list_ops.h"

// A command in a stream thread's mCommandList or in sFreeCommandList: its link and the stream player it belongs to.
typedef struct LoadCommand {
    /* 00 */ u8 mLink[8];
    /* 08 */ struct NNSSndStrmPlayer *mPlayer;
    /* 0c */ s32 mStatus;
    /* 10 */ s32 mChannelCount;
    /* 14 */ void *mBuffers[6];
    /* 2c */ s32 mLength;
} LoadCommand;

#ifdef __cplusplus
extern "C" {
#endif

void FreeCommandBuffer(LoadCommand *command);

#ifdef __cplusplus
}
#endif

#include "file_and_archive_types.h"
#include "sound_fader.h"
#include "code_020bd43c.h"
#include "code_020bdf8c.h"

typedef struct DecoderState {
    /* 00 */ s16 mSample;
    /* 02 */ u8 mStepIndex;
    /* 03 */ u8 mUnk_03;
} DecoderState;

// A stream player: its stream, file, fader and the active, play, start and fade out flags.
typedef struct NNSSndStrmPlayer {
    /* 00 */ NNSSndStrm mStream;
    /* 5c */ FSFile mFile;
    /* a0 */ u32 mUnk_a0;
    /* a4 */ u8 mHeader[0x18];
    /* bc */ u8 mSampleFormat;
    /* bd */ u8 mLoopFlag;
    /* be */ u8 mChannelCount;
    /* bf */ u8 mUnk_bf;
    /* c0 */ u16 mSampleRate;
    /* c2 */ u16 mChannelTimer;
    /* c4 */ u32 mLoopStart;
    /* c8 */ u8 mUnk_c8[4];
    /* cc */ u32 mDataOffset;
    /* d0 */ u32 mBlockCount;
    /* d4 */ u32 mBlockSize;
    /* d8 */ u32 mBlockSamples;
    /* dc */ u32 mLastBlockSize;
    /* e0 */ u32 mLastBlockSamples;
    /* e4 */ NNSSndFader mFader;
    /* f4 */ DecoderState mDecoderState[4];
    /* 104 */ u8 mUnk_104[8];
    /* 10c */ s32 mActiveFlag : 1;
    /* 10c */ s32 mPlayFlag : 1;
    /* 10c */ s32 mStartFlag : 1;
    /* 10c */ s32 mFadeOutFlag : 1;
    /* 10c */ s32 mSkipPending : 1;
    /* 10c */ s32 mEndFlag : 1;
    /* 10c */ s32 mMonoFlag : 1;
    /* 10c */ s32 mUnk_10c_7 : 25;
    /* 110 */ s32 mFinishCounter;
    /* 114 */ s32 mPrepareFlag;
    /* 118 */ s32 mCommandCount;
    /* 11c */ s32 mAllocChannelCount;
    /* 120 */ u8 mChannelCapacity;
    /* 121 */ u8 mUnk_121;
    /* 122 */ u8 mPlayerChannelNo[6];
    /* 128 */ void *mBuffer;
    /* 12c */ u32 mBufferSize;
    /* 130 */ void (*mDataCallback)(s32 a, s32 b, void *c[], s32 d, s32 e, s32 f);
    /* 134 */ s32 mDataCallbackArg;
    /* 138 */ BOOL (*mNextStrmCallback)(s32 a, u32 *b, u32 *c, void *d);
    /* 13c */ void *mNextStrmArg;
    /* 140 */ s32 mStrmNo;
    /* 144 */ s32 mPlayerNo;
    /* 148 */ struct NNSSndStrmPlayer **mHandle;
    /* 14c */ s32 mPrio;
    /* 150 */ s32 mInitVolume;
    /* 154 */ s32 mVolume;
    /* 158 */ u32 mPlayPosition;
    /* 15c */ BOOL (*mOpenFunc)(struct NNSSndStrmPlayer *a, u32 b);
    /* 160 */ u32 (*mCloseFunc)(struct NNSSndStrmPlayer *a);
    /* 164 */ u32 (*mReadFunc)(struct NNSSndStrmPlayer *a, void *b, u32 c, u32 d);
    /* 168 */ void (*mStopFunc)(struct NNSSndStrmPlayer *a);
} NNSSndStrmPlayer;

#ifdef __cplusplus
extern "C" {
#endif

void RemoveCommandByPlayer(NNSFndList *commandList, NNSSndStrmPlayer *player);

#ifdef __cplusplus
}
#endif

typedef enum StrmFormat {
    STRM_FORMAT_PCM8,
    STRM_FORMAT_PCM16,
} StrmFormat;

#ifdef __cplusplus
extern "C" {
#endif

void ExecLoadCommand(LoadCommand *command);

#ifdef __cplusplus
}
#endif

#include "code_020bf8c4.h"

#ifdef __cplusplus
extern "C" {
#endif

void SwitchToNextStrm(NNSSndStrmPlayer *player);
void QueueLoadCommand(s32 status, s32 channelCount, void **buffers, s32 length, s32 format, NNSSndStrmPlayer *player);
void StrmBufferDisposeCallback(s32 memory, s32 size, NNSSndStrmPlayer *player);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

LoadCommand *PopLoadCommand(NNSFndList *list);
LoadCommand *AllocLoadCommand(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void StartStrmThread(StrmThread *worker, u32 priority);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void FreeChannel(NNSSndStrmPlayer *player);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

BOOL AllocStrmPlayerChannels(NNSSndStrmPlayer *player, s32 channelCount, u8 *channels);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void ReleaseStreamPlayer(NNSSndStrmPlayer *player);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void ForceStopStream(NNSSndStrmPlayer *player);
void StopStrmPlayer(NNSSndStrmPlayer *player, s32 fadeSteps);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

BOOL PrepareStrmEx(NNSSndStrmPlayer **handle, StrmInfo *info, s32 playerNo, s32 priority, s32 strmNo, u32 offsetMs,
                   void (*callback)(s32 handle, s32 info, void *playerNo[], s32 priority, s32 strmNo, s32 offsetMs),
                   s32 callbackArg, BOOL (*nextCallback)(s32 handle, u32 *info, u32 *playerNo, void *priority),
                   void *nextArg);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void FreePlayer(NNSSndStrmPlayer *player);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

NNSSndStrmPlayer *AllocStrmPlayer(NNSSndStrmPlayer **handle, s32 playerNo, s32 priority);
void ArcStrmMain(void);
s32 GetStrmPlayPositionMs(NNSSndStrmPlayer **handle);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void ReleaseStrmHandle(NNSSndStrmPlayer **handle);
void InitStrmHandle(NNSSndStrmPlayer **handle);
void MoveStrmVolume(NNSSndStrmPlayer **handle, s32 volume, s32 steps);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

BOOL StartStrm(NNSSndStrmPlayer **handle, s32 playerNo, s32 priority, s32 strmNo, s32 offsetMs);
void StopAllStrm(s32 fadeSteps);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void StartPreparedStrm(NNSSndStrmPlayer **handle);

#ifdef __cplusplus
}
#endif

#include "code_020be510.h"

#ifdef __cplusplus
extern "C" {
#endif

void InitStrmPlayers(s32 threadPrio, NNSSndHeap *heap);
BOOL SetupStrmPlayers(NNSSndHeap *heap);
BOOL PrepareStrm(NNSSndStrmPlayer **handle, s32 playerNo, s32 priority, s32 strmNo, s32 offsetMs);

#ifdef __cplusplus
}
#endif
