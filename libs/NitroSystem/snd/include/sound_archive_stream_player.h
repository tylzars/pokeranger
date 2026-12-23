#pragma once

#include "types.h"
#include "linked_list_add_remove_and_walk.h"
#include "thread_and_mutex_types.h"
#include "archive_register_load_and_command_queue.h"
#include "file_and_archive_types.h"
#include "sound_sequence_archive_entry_lookup.h"
#include "sound_fader.h"
#include "sound_stream_channels_and_buffers.h"
#include "sound_archive_open_and_lookup.h"
#include "sound_heap_allocation_and_levels.h"
#include "sound_archive_data_loading.h"
#include "file_open_read_and_seek.h"

typedef struct StrmThread StrmThread;

struct StrmThread {
    /* 000 */ OSThread mThread;
    /* 094 */ u8 pad_94[0x494 - 0x94];
    /* 494 */ u16 mThreadQueue;
    /* 496 */ u8 pad_496[2];
    /* 498 */ OSMutex mMutex;
    /* 4ac */ NNSFndList mCommandList;
};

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

// A command in a stream thread's mCommandList or in sFreeCommandList: its link and the stream player it belongs to.
typedef struct LoadCommand {
    /* 00 */ u8 mLink[8];
    /* 08 */ struct NNSSndStrmPlayer *mPlayer;
    /* 0c */ s32 mStatus;
    /* 10 */ s32 mChannelCount;
    /* 14 */ void *mBuffers[6];
    /* 2c */ s32 mLength;
} LoadCommand;

typedef enum StrmFormat {
    STRM_FORMAT_PCM8,
    STRM_FORMAT_PCM16,
} StrmFormat;

#ifdef __cplusplus
extern "C" {
#endif

void StrmWorkerLoop(void *arg);
void FreeCommandBuffer(LoadCommand *command);
void RemoveCommandByPlayer(NNSFndList *commandList, NNSSndStrmPlayer *player);
void ExecLoadCommand(LoadCommand *command);
void SwitchToNextStrm(NNSSndStrmPlayer *player);
void QueueLoadCommand(s32 status, s32 channelCount, void **buffers, s32 length, s32 format, NNSSndStrmPlayer *player);
void StrmBufferDisposeCallback(void *memory, s32 size, NNSSndStrmPlayer *player);
LoadCommand *PopLoadCommand(NNSFndList *list);
LoadCommand *AllocLoadCommand(void);
void StartStrmThread(StrmThread *worker, u32 priority);
void FreeChannel(NNSSndStrmPlayer *player);
BOOL AllocStrmPlayerChannels(NNSSndStrmPlayer *player, s32 channelCount, u8 *channels);
void ReleaseStreamPlayer(NNSSndStrmPlayer *player);
void ForceStopStream(NNSSndStrmPlayer *player);
void StopStrmPlayer(NNSSndStrmPlayer *player, s32 fadeSteps);
BOOL PrepareStrmEx(NNSSndStrmPlayer **handle, StrmInfo *info, s32 playerNo, s32 priority, s32 strmNo, u32 offsetMs,
                   void (*callback)(s32 handle, s32 info, void *playerNo[], s32 priority, s32 strmNo, s32 offsetMs),
                   s32 callbackArg, BOOL (*nextCallback)(s32 handle, u32 *info, u32 *playerNo, void *priority),
                   void *nextArg);
void FreePlayer(NNSSndStrmPlayer *player);
NNSSndStrmPlayer *AllocStrmPlayer(NNSSndStrmPlayer **handle, s32 playerNo, s32 priority);
void ArcStrmMain(void);
s32 GetStrmPlayPositionMs(NNSSndStrmPlayer **handle);
void ReleaseStrmHandle(NNSSndStrmPlayer **handle);
void InitStrmHandle(NNSSndStrmPlayer **handle);
void MoveStrmVolume(NNSSndStrmPlayer **handle, s32 volume, s32 steps);
BOOL StartStrm(NNSSndStrmPlayer **handle, s32 playerNo, s32 priority, s32 strmNo, s32 offsetMs);
void StopAllStrm(s32 fadeSteps);
void StartPreparedStrm(NNSSndStrmPlayer **handle);
void InitStrmPlayers(s32 threadPrio, NNSSndHeap *heap);
BOOL SetupStrmPlayers(NNSSndHeap *heap);
BOOL PrepareStrm(NNSSndStrmPlayer **handle, s32 playerNo, s32 priority, s32 strmNo, s32 offsetMs);
void NopStopMemoryStrm(NNSSndStrmPlayer *player);
u32 ReadMemoryStrm(NNSSndStrmPlayer *player, void *dest, u32 size, u32 position);
u32 NopCloseMemoryStrm(NNSSndStrmPlayer *player);
BOOL OpenMemoryStrm(NNSSndStrmPlayer *player, u32 fileId);
void StopFileStrm(NNSSndStrmPlayer *player);
u32 ReadFileStrm(NNSSndStrmPlayer *player, void *dest, u32 size, u32 position);
u32 CloseFileStrm(NNSSndStrmPlayer *player);
BOOL OpenFileStrm(NNSSndStrmPlayer *player, u32 fileId);
void SetStrmSourceFuncs(NNSSndStrmPlayer *player, u32 fileId);

#ifdef __cplusplus
}
#endif
