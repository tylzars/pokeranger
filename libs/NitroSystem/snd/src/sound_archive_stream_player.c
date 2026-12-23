#include "sound_archive_stream_player.h"
#include "linked_list_add_remove_and_walk.h"
#include "sound_archive_open_and_lookup.h"
#include "reentrant_thread_mutex.h"
#include "file_open_read_and_seek.h"
#include "sound_stream_channels_and_buffers.h"
#include "sound_fader.h"
#include "thread_creation_and_scheduling.h"
#include "processor_copy_and_fill_loops.h"
#include "cache_flush_and_invalidate.h"
#include "sound_command_alarm_and_bank_data.h"
#include "interrupt_and_copy_declarations.h"

static StrmThread *sPrepareThread;
static s32 sStrmInitialized;
static u8 *sDecodeBuffer;
static NNSFndList sFreeCommandList;
static OSMutex sDecodeMutex;
static LoadCommand sCommandPool[8];
static u8 sDecodeBufferStorage[0x200] __attribute__((aligned(32)));
static StrmThread sStrmThread;
static NNSSndStrmPlayer sStrmPlayer[4];

void InitStrmPlayers(s32 threadPrio, NNSSndHeap *heap) {
    s32 index;
    NNSSndStrmPlayer *player;

    if (sStrmInitialized != 0) {
        SetupStrmPlayers(heap);
        return;
    }
    sStrmInitialized = 1;
    NNS_FndInitList(&sFreeCommandList, 0);
    for (index = 0; index < 8; index++) {
        NNS_FndAppendListObject(&sFreeCommandList, &sCommandPool[index]);
    }
    InitMutex(&sDecodeMutex);
    sDecodeBuffer = sDecodeBufferStorage;
    player = sStrmPlayer;
    for (index = 0; index < 4; index++, player++) {
        player->mActiveFlag = 0;
        InitFile(&player->mFile);
        InitStrm(&player->mStream);
        player->mPlayerNo = index;
        player->mChannelCapacity = 0;
        player->mBuffer = 0;
        player->mBufferSize = 0;
        player->mAllocChannelCount = 0;
    }
    SetupStrmPlayers(heap);
    StartStrmThread(&sStrmThread, threadPrio);
}

BOOL SetupStrmPlayers(NNSSndHeap *heap) {
    s32 index;
    u32 bytes;
    s32 channel;
    u8 *info;
    void *memory;
    NNSSndStrmPlayer *player = sStrmPlayer;
    for (index = 0; index < 4; index++, player++) {
        info = GetStrmPlayerInfo(index);
        if (info == 0) {
            continue;
        }
        player->mChannelCapacity = info[0];
        for (channel = 0; channel < info[0]; channel++) {
            player->mPlayerChannelNo[channel] = (info + channel)[1];
        }

        if (heap == 0) {
            continue;
        }
        bytes = player->mChannelCapacity << 11;
        memory = NNS_SndHeapAlloc(heap, bytes, (NNSSndHeapDisposeCallback) StrmBufferDisposeCallback, player, 0);
        if (memory == 0) {
            return FALSE;
        }
        ForceStopStream(player);
        player->mBuffer = memory;
        player->mBufferSize = bytes;
    }

    return TRUE;
}

BOOL PrepareStrm(NNSSndStrmPlayer **handle, s32 playerNo, s32 priority, s32 strmNo, s32 offsetMs) {
    StrmInfo *info = GetStrmInfo(strmNo);

    if (info == 0) {
        return FALSE;
    }
    if (priority < 0) {
        priority = info->mPriority;
    }
    if (playerNo < 0) {
        playerNo = info->mPlayerNo;
    }
    return PrepareStrmEx(handle, info, playerNo, priority, strmNo, offsetMs, 0, 0, 0, 0);
}

void StartPreparedStrm(NNSSndStrmPlayer **handle) {
    NNSSndStrmPlayer *player = *handle;

    if (player != 0) {
        player->mStartFlag = 1;
    }
}

BOOL StartStrm(NNSSndStrmPlayer **handle, s32 playerNo, s32 priority, s32 strmNo, s32 offsetMs) {
    if (!PrepareStrm(handle, playerNo, priority, strmNo, offsetMs)) {
        return FALSE;
    }
    StartPreparedStrm(handle);
    return TRUE;
}

void StopAllStrm(s32 fadeSteps) {
    s32 index;
    NNSSndStrmPlayer *player = sStrmPlayer;

    for (index = 0; index < 4; index++, player++) {
        if (player->mActiveFlag) {
            StopStrmPlayer(player, fadeSteps);
        }
    }
}

void MoveStrmVolume(NNSSndStrmPlayer **handle, s32 volume, s32 steps) {
    NNSSndStrmPlayer *player = *handle;

    if (player == 0) {
        return;
    }
    if (player->mFadeOutFlag) {
        return;
    }
    NNSi_SndFaderSet(&player->mFader, volume << 8, steps);
}

void InitStrmHandle(NNSSndStrmPlayer **handle) {
    *handle = 0;
}

void ReleaseStrmHandle(NNSSndStrmPlayer **handle) {
    if (*handle != 0) {
        (*handle)->mHandle = 0;
        *handle = 0;
    }
}

s32 GetStrmPlayPositionMs(NNSSndStrmPlayer **handle) {
    NNSSndStrmPlayer *player = *handle;
    u64 position;

    if (player == 0) {
        return 0;
    }
    position = player->mPlayPosition;
    position *= 1000;
    return position / (u64) player->mSampleRate;
}

// Starts prepared streams, applies fades and frees finished players.
void ArcStrmMain(void) {
    s32 index;
    s32 volume;
    u32 faded;
    NNSSndStrmPlayer *player = sStrmPlayer;
    for (index = 0; index < 4; index++, player++) {
        if (!player->mActiveFlag) {
            continue;
        }
        if (player->mFinishCounter == 0) {
            ForceStopStream(player);
            continue;
        }
        if (player->mStartFlag && player->mPrepareFlag != 0) {
            NNS_SndStrmStart(&player->mStream);
            player->mPlayFlag = 1;
            player->mStartFlag = 0;
        }
        if (!player->mPlayFlag) {
            continue;
        }
        NNSi_SndFaderUpdate(&player->mFader);
        volume = gVolumeDecibelTable[player->mInitVolume];
        faded = gVolumeDecibelTable[NNSi_SndFaderGet(&player->mFader) >> 8];
        volume = faded + volume;
        if (volume != player->mVolume) {
            NNS_SndStrmSetVolume(&player->mStream, volume);
            player->mVolume = volume;
        }
        if (player->mFadeOutFlag && NNSi_SndFaderIsFinished(&player->mFader)) {
            ForceStopStream(player);
        }
    }
}

NNSSndStrmPlayer *AllocStrmPlayer(NNSSndStrmPlayer **handle, s32 playerNo, s32 priority) {
    NNSSndStrmPlayer *player;

    if (*handle != 0) {
        ReleaseStrmHandle(handle);
    }
    player = &sStrmPlayer[playerNo];
    if (player->mBuffer == 0) {
        return 0;
    }
    if (player->mActiveFlag) {
        if (priority < player->mPrio) {
            return 0;
        }
        ForceStopStream(player);
    }
    player->mPrio = priority;
    player->mActiveFlag = 1;
    player->mHandle = handle;
    *handle = player;
    return player;
}

void FreePlayer(NNSSndStrmPlayer *player) {
    if (player->mHandle != 0) {
        *player->mHandle = 0;
        player->mHandle = 0;
    }
    player->mActiveFlag = 0;
    player->mStartFlag = 0;
    player->mPlayFlag = 0;
}

// Takes a player, opens the stream and sets it up without starting it.
BOOL PrepareStrmEx(NNSSndStrmPlayer **handle, StrmInfo *info, s32 playerNo, s32 priority, s32 strmNo, u32 offsetMs,
                   void (*callback)(s32 handle, s32 info, void *playerNo[], s32 priority, s32 strmNo, s32 offsetMs),
                   s32 callbackArg, BOOL (*nextCallback)(s32 handle, u32 *info, u32 *playerNo, void *priority),
                   void *nextArg) {
    NNSSndStrmPlayer *player;
    s32 format;
    s32 channels;

    player = AllocStrmPlayer(handle, playerNo, priority);
    if (player == 0) {
        return FALSE;
    }
    SetStrmSourceFuncs(player, info->mFileId);
    if (!player->mOpenFunc(player, info->mFileId)) {
        FreePlayer(player);
        return FALSE;
    }
    player->mPlayPosition = player->mSampleRate * offsetMs / 1000;
    if (player->mPlayPosition != 0 && player->mSampleFormat == 2) {
        player->mSkipPending = 1;
    } else {
        player->mSkipPending = 0;
    }
    player->mFinishCounter = 4;
    player->mEndFlag = 0;
    player->mPlayFlag = 0;
    player->mPrepareFlag = 0;
    player->mStartFlag = 0;
    player->mFadeOutFlag = 0;
    player->mCommandCount = 0;
    player->mDataCallback = callback;
    player->mDataCallbackArg = callbackArg;
    player->mNextStrmCallback = nextCallback;
    player->mNextStrmArg = nextArg;
    player->mStrmNo = strmNo;
    player->mVolume = 0;
    player->mInitVolume = info->mVolume;
    NNSi_SndFaderInit(&player->mFader);
    NNSi_SndFaderSet(&player->mFader, 0x7f00, 1);
    switch (player->mSampleFormat) {
        case 0:
            format = 0;
            break;
        case 1:
        case 2:
            format = 1;
            break;
    }
    channels = player->mChannelCount;
    if (info->mFlags & 1) {
        channels = 2;
    }
    if (channels > player->mChannelCapacity) {
        channels = player->mChannelCapacity;
    }
    player->mMonoFlag = channels == 1;
    if (!AllocStrmPlayerChannels(player, channels, player->mPlayerChannelNo)) {
        player->mCloseFunc(player);
        FreePlayer(player);
        return FALSE;
    }
    if (!SetupStrm(&player->mStream, format, player->mBuffer, player->mBufferSize * channels / player->mChannelCapacity,
                   player->mChannelTimer, 4, (NNSSndStrmCallback) QueueLoadCommand, player)) {
        FreeChannel(player);
        player->mCloseFunc(player);
        FreePlayer(player);
        return FALSE;
    }
    if (channels == 2) {
        SetStrmChannelPan(&player->mStream, 0, 0);
        SetStrmChannelPan(&player->mStream, 1, 0x7f);
    }
    return TRUE;
}

void StopStrmPlayer(NNSSndStrmPlayer *player, s32 fadeSteps) {
    if (!player->mPlayFlag) {
        ForceStopStream(player);
        return;
    }
    if (fadeSteps == 0) {
        ForceStopStream(player);
        return;
    }
    NNSi_SndFaderSet(&player->mFader, 0, fadeSteps);
    player->mFadeOutFlag = 1;
    player->mPrio = 0;
}

void ForceStopStream(NNSSndStrmPlayer *player) {
    LockMutex(&sStrmThread.mMutex);
    if (sPrepareThread != 0) {
        LockMutex(&sPrepareThread->mMutex);
    }
    if (player->mPlayFlag) {
        NNS_SndStrmStop(&player->mStream);
    }
    if (player->mActiveFlag) {
        player->mStopFunc(player);
    }
    ReleaseStreamPlayer(player);
    UnlockMutex(&sStrmThread.mMutex);
    if (sPrepareThread != 0) {
        UnlockMutex(&sPrepareThread->mMutex);
    }
}

void ReleaseStreamPlayer(NNSSndStrmPlayer *player) {
    if (!player->mActiveFlag) {
        return;
    }
    FreeChannel(player);
    player->mCloseFunc(player);
    RemoveCommandByPlayer(&sStrmThread.mCommandList, player);
    if (sPrepareThread != 0) {
        RemoveCommandByPlayer((NNSFndList *) ((u8 *) sPrepareThread + 0x4ac), player);
    }
    FreePlayer(player);
}

BOOL AllocStrmPlayerChannels(NNSSndStrmPlayer *player, s32 channelCount, u8 *channels) {
    if (player->mAllocChannelCount == 0) {
        if (AllocStrmChannels(&player->mStream, channelCount, channels) == 0) {
            return FALSE;
        }
    }
    player->mAllocChannelCount++;
    return TRUE;
}

void FreeChannel(NNSSndStrmPlayer *player) {
    if (player->mAllocChannelCount == 0) {
        return;
    }
    player->mAllocChannelCount--;
    if (player->mAllocChannelCount != 0) {
        return;
    }
    NNS_SndStrmFreeChannel(&player->mStream);
}

void StartStrmThread(StrmThread *worker, u32 priority) {
    CreateThread(&worker->mThread, StrmWorkerLoop, worker, &worker->mThreadQueue, 0x400, priority);
    NNS_FndInitList(&worker->mCommandList, 0);
    InitMutex(&worker->mMutex);
    worker->mThreadQueue = 0;
    OS_WakeupThreadDirect(&worker->mThread);
}

void RemoveCommandByPlayer(NNSFndList *commandList, NNSSndStrmPlayer *player) {
    u32 enabled;
    LoadCommand *request;
    LoadCommand *next;

    enabled = OS_DisableInterrupts();
    request = NNS_FndGetNextListObject(commandList, 0);
    if (request != 0) {
        do {
            next = NNS_FndGetNextListObject(commandList, request);
            if (request->mPlayer == player) {
                NNS_FndRemoveListObject(commandList, request);
                FreeCommandBuffer(request);
            }
            request = next;
        } while (request != 0);
    }
    OS_RestoreInterrupts(enabled);
}

LoadCommand *PopLoadCommand(NNSFndList *list) {
    u32 enabled;
    LoadCommand *command;

    enabled = OS_DisableInterrupts();
    command = NNS_FndGetNextListObject(list, 0);
    if (command != 0) {
        NNS_FndRemoveListObject(list, command);
        command->mPlayer->mCommandCount--;
    }
    OS_RestoreInterrupts(enabled);
    return command;
}

LoadCommand *AllocLoadCommand(void) {
    u32 enabled;
    LoadCommand *command;

    enabled = OS_DisableInterrupts();
    command = NNS_FndGetNextListObject(&sFreeCommandList, 0);
    if (command != 0) {
        NNS_FndRemoveListObject(&sFreeCommandList, command);
    }
    OS_RestoreInterrupts(enabled);
    return command;
}

void FreeCommandBuffer(LoadCommand *command) {
    u32 enabled;

    enabled = OS_DisableInterrupts();
    NNS_FndAppendListObject(&sFreeCommandList, command);
    OS_RestoreInterrupts(enabled);
}

void StrmBufferDisposeCallback(s32 memory, s32 size, NNSSndStrmPlayer *player) {
    if (memory != (s32) player->mBuffer) {
        return;
    }
    LockMutex(&sStrmThread.mMutex);
    if (sPrepareThread != 0) {
        LockMutex(&sPrepareThread->mMutex);
    }
    ForceStopStream(player);
    player->mBuffer = 0;
    player->mBufferSize = 0;
    player->mChannelCapacity = 0;
    if (player->mAllocChannelCount > 0) {
        NNS_SndStrmFreeChannel(&player->mStream);
        player->mAllocChannelCount = 0;
    }
    UnlockMutex(&sStrmThread.mMutex);
    if (sPrepareThread != 0) {
        UnlockMutex(&sPrepareThread->mMutex);
    }
}

// Stream callback: queues a load of the next block, dropping the oldest when two are waiting.
void QueueLoadCommand(s32 status, s32 channelCount, void **buffers, s32 length, s32 format, NNSSndStrmPlayer *player) {
    LoadCommand *oldest;
    LoadCommand *command;
    s32 i;
    StrmThread *worker;

    if (player->mCommandCount >= 2) {
        for (oldest = NNS_FndGetNextListObject(&sStrmThread.mCommandList, 0); oldest != 0;
             oldest = NNS_FndGetNextListObject(&sStrmThread.mCommandList, oldest)) {
            if (oldest->mPlayer == player) {
                break;
            }
        }
        for (i = 0; i < oldest->mChannelCount; i++) {
            MI_CpuFill8(oldest->mBuffers[i], 0, oldest->mLength);
        }
        NNS_FndRemoveListObject(&sStrmThread.mCommandList, oldest);
        player->mCommandCount--;
        FreeCommandBuffer(oldest);
    }
    command = AllocLoadCommand();
    command->mPlayer = player;
    command->mStatus = status;
    command->mChannelCount = channelCount;
    for (i = 0; i < channelCount; i++) {
        command->mBuffers[i] = buffers[i];
    }
    command->mLength = length;
    worker = &sStrmThread;
    if (status == STRM_STATUS_SETUP) {
        if (sPrepareThread != 0) {
            worker = sPrepareThread;
        }
    }
    player->mCommandCount++;
    NNS_FndAppendListObject(&worker->mCommandList, command);
    WakeupThread(&worker->mThreadQueue);
}

// At the end of the data asks the next stream callback for a follow-on stream and switches to it.
void SwitchToNextStrm(NNSSndStrmPlayer *player) {
    u32 current[2];
    u32 next[2];
    StrmInfo *info;
    u32 format;
    u32 sampleRate;

    current[0] = player->mPlayerNo;
    current[1] = player->mStrmNo;
    next[0] = player->mStrmNo;
    next[1] = 0;
    if (player->mNextStrmCallback(0, current, next, player->mNextStrmArg) == 0) {
        return;
    }
    info = GetStrmInfo(next[0]);
    if (info == 0) {
        return;
    }
    format = player->mSampleFormat;
    sampleRate = player->mSampleRate;
    player->mCloseFunc(player);
    SetStrmSourceFuncs(player, info->mFileId);
    if (player->mOpenFunc(player, info->mFileId) == 0) {
        return;
    }
    if (sampleRate != player->mSampleRate) {
        return;
    }
    if (format == 0) {
        if (player->mSampleFormat != 0) {
            return;
        }
    }
    if (format != 0) {
        if (player->mSampleFormat == 0) {
            return;
        }
    }
    player->mStrmNo = next[0];
    player->mPlayPosition = player->mSampleRate * next[1] / 1000;
    if (player->mPlayPosition != 0 && player->mSampleFormat == 2) {
        player->mSkipPending = 1;
    } else {
        player->mSkipPending = 0;
    }
    player->mEndFlag = 0;
}

static const s8 sStepIndexDeltas[16] = {-1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, 2, 4, 6, 8};

static const s16 sStepSizes[89] = {
    7,    8,     9,     10,    11,    12,    13,    14,    16,    17,    19,    21,    23,    25,    28,
    31,   34,    37,    41,    45,    50,    55,    60,    66,    73,    80,    88,    97,    107,   118,
    130,  143,   157,   173,   190,   209,   230,   253,   279,   307,   337,   371,   408,   449,   494,
    544,  598,   658,   724,   796,   876,   963,   1060,  1166,  1282,  1411,  1552,  1707,  1878,  2066,
    2272, 2499,  2749,  3024,  3327,  3660,  4026,  4428,  4871,  5358,  5894,  6484,  7132,  7845,  8630,
    9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767,
};

static inline s16 DecodeSample(DecoderState *state, u32 code) {
    s32 step;
    s32 sample;
    s32 index;
    s32 delta;

    sample = state->mSample;
    index = state->mStepIndex;
    step = sStepSizes[index];
    delta = step >> 3;
    if (code & 4) {
        delta += step;
    }
    if (code & 2) {
        delta += step >> 1;
    }
    if (code & 1) {
        delta += step >> 2;
    }
    if (code & 8) {
        sample -= delta;
        if (sample < -0x8000) {
            sample = -0x8000;
        }
    } else {
        sample += delta;
        if (sample > 0x7fff) {
            sample = 0x7fff;
        }
    }
    index += sStepIndexDeltas[code];
    if (index < 0) {
        index = 0;
    } else if (index > 88) {
        index = 88;
    }
    state->mSample = sample;
    state->mStepIndex = index;
    return sample;
}

// Fills the buffers of a load command from the stream, decoding 4-bit data and padding with silence past the end.
void ExecLoadCommand(LoadCommand *command) {
    NNSSndStrmPlayer *player;
    u32 wrapped;
    u32 done;
    u32 remaining;
    u32 blockSize;
    u32 offset;
    u32 filePos;
    u32 samples;
    u32 bytes;
    u32 readSize;
    s32 i;
    u32 block;
    u32 blockLen;
    u32 readOffset;

    player = command->mPlayer;
    if (player->mEndFlag) {
        if (player->mFinishCounter > 0) {
            (*(u32 *) &player->mFinishCounter)--;
        }
    }
    remaining = command->mLength;
    done = 0;
    while (remaining != 0) {
        if (player->mEndFlag) {
            for (i = 0; i < command->mChannelCount; i++) {
                MI_CpuFill8((u8 *) command->mBuffers[i] + done, 0, remaining);
            }
            break;
        }
        block = player->mPlayPosition / player->mBlockSamples;
        if (block < player->mBlockCount - 1) {
            blockSize = player->mBlockSize;
            blockLen = player->mBlockSamples;
        } else {
            blockSize = player->mLastBlockSize;
            blockLen = player->mLastBlockSamples;
        }
        offset = player->mPlayPosition - block * player->mBlockSamples;
        samples = remaining;
        if (player->mSampleFormat != 0) {
            samples = remaining >> 1;
        }
        if (player->mSkipPending) {
            if (offset == 0) {
                player->mSkipPending = 0;
            } else {
                samples = offset;
                offset = 0;
            }
        }
        wrapped = 0;
        if (offset + samples >= blockLen) {
            samples = blockLen - offset;
            if (block >= player->mBlockCount - 1) {
                if (player->mLoopFlag != 0) {
                    wrapped = 1;
                } else {
                    player->mEndFlag = 1;
                }
            }
        }
        readOffset = offset;
        bytes = samples;
        switch (player->mSampleFormat) {
            case 0:
                readSize = samples;
                break;
            case 1:
                readOffset = offset << 1;
                bytes = samples << 1;
                readSize = bytes;
                break;
            case 2:
                readSize = ((offset + samples + 1) >> 1) - (offset >> 1);
                readOffset = offset >> 1;
                if (offset == 0) {
                    readSize += 4;
                } else {
                    readOffset += 4;
                }
                bytes = bytes << 1;
                break;
        }
        filePos = player->mChannelCount * (block * player->mBlockSize) + readOffset;
        filePos += player->mDataOffset;
        for (i = 0; i < command->mChannelCount; i++) {
            u8 *output = (u8 *) command->mBuffers[i] + done;
            s16 *outSamples = (s16 *) output;
            DecoderState *state = &player->mDecoderState[i];
            if (i < player->mChannelCount) {
                u32 readCount;
                if (player->mSampleFormat == 2) {
                    LockMutex(&sDecodeMutex);
                    output = sDecodeBuffer;
                }
                readCount = player->mReadFunc(player, output, readSize, filePos + i * blockSize);
                if (readCount != readSize) {
                    bytes = 0;
                    samples = 0;
                    wrapped = 0;
                    player->mEndFlag = 1;
                    if (player->mSampleFormat == 2) {
                        UnlockMutex(&sDecodeMutex);
                    }
                    break;
                }
                if (player->mSampleFormat == 2) {
                    u32 end = offset + samples;
                    u8 *buffer = sDecodeBuffer;
                    u8 *input = buffer;
                    u32 sample;
                    if (offset == 0) {
                        input = buffer + 4;
                        *state = *(DecoderState *) buffer;
                    }
                    sample = offset;
                    if (offset & 1) {
                        *outSamples = DecodeSample(state, (*input >> 4) & 15);
                        outSamples++;
                        sample++;
                        input++;
                    }
                    end &= ~1;
                    while (sample < end) {
                        *outSamples++ = DecodeSample(state, *input & 15);
                        sample++;
                        *outSamples++ = DecodeSample(state, (*input >> 4) & 15);
                        sample++;
                        input++;
                    }
                    if (sample < offset + samples) {
                        *outSamples = DecodeSample(state, *input & 15);
                    }
                    UnlockMutex(&sDecodeMutex);
                }
            } else if (player->mMonoFlag) {
                MI_CpuFill8(output, 0, bytes);
            } else {
                MI_CpuCopy8((u8 *) command->mBuffers[0] + done, output, bytes);
            }
        }
        if (player->mSkipPending) {
            player->mSkipPending = 0;
        } else {
            if (wrapped != 0) {
                player->mPlayPosition = player->mLoopStart;
            } else {
                player->mPlayPosition = player->mPlayPosition + samples;
            }
            done = done + bytes;
            remaining = remaining - bytes;
            if (player->mEndFlag) {
                if (player->mNextStrmCallback != 0) {
                    SwitchToNextStrm(player);
                }
            }
        }
    }
    if (player->mDataCallback != 0) {
        player->mDataCallback(command->mStatus, command->mChannelCount, command->mBuffers, command->mLength,
                              player->mSampleFormat == 0 ? STRM_FORMAT_PCM8 : STRM_FORMAT_PCM16,
                              player->mDataCallbackArg);
    }
    for (i = 0; i < command->mChannelCount; i++) {
        DC_FlushRange(command->mBuffers[i], command->mLength);
    }
    if (command->mStatus == STRM_STATUS_SETUP) {
        player->mPrepareFlag = 1;
    }
}

void SetStrmSourceFuncs(NNSSndStrmPlayer *player, u32 fileId) {
    if (ArcGetFileAddress(fileId) == NULL) {
        player->mOpenFunc = OpenFileStrm;
        player->mCloseFunc = CloseFileStrm;
        player->mReadFunc = ReadFileStrm;
        player->mStopFunc = StopFileStrm;
        return;
    }
    player->mOpenFunc = OpenMemoryStrm;
    player->mCloseFunc = NopCloseMemoryStrm;
    player->mReadFunc = ReadMemoryStrm;
    player->mStopFunc = NopStopMemoryStrm;
}

BOOL OpenFileStrm(NNSSndStrmPlayer *player, u32 fileId) {
    FSFileID arcFileId;

    if (ArcReadFile(fileId, player->mHeader, 0x40, 0) != 0x40) {
        return FALSE;
    }
    GetArcFileId(&arcFileId);
    if (OpenFileFast(&player->mFile, arcFileId) == 0) {
        return FALSE;
    }
    player->mUnk_a0 = GetArcFileOffset(fileId);
    return TRUE;
}

u32 CloseFileStrm(NNSSndStrmPlayer *player) {
    return FS_CloseFile(&player->mFile);
}

u32 ReadFileStrm(NNSSndStrmPlayer *player, void *dest, u32 size, u32 position) {
    SeekFile(&player->mFile, player->mUnk_a0 + position, 0);
    return ReadFile(&player->mFile, dest, size);
}

void StopFileStrm(NNSSndStrmPlayer *player) {
    CancelFile(&player->mFile);
}

BOOL OpenMemoryStrm(NNSSndStrmPlayer *player, u32 fileId) {
    player->mUnk_a0 = (u32) ArcGetFileAddress(fileId);
    MI_CpuCopy8((void *) player->mUnk_a0, player->mHeader, 0x40);
    return TRUE;
}

u32 NopCloseMemoryStrm(NNSSndStrmPlayer *player) {}

u32 ReadMemoryStrm(NNSSndStrmPlayer *player, void *dest, u32 size, u32 position) {
    MI_CpuCopy8((u8 *) player->mUnk_a0 + position, dest, size);
    return size;
}

void NopStopMemoryStrm(NNSSndStrmPlayer *player) {}

// Loader thread: waits to be woken and runs the queued load commands.
void StrmWorkerLoop(void *arg) {
    StrmThread *worker = arg;
    LoadCommand *command;

    for (;;) {
        SleepThread(&worker->mThreadQueue);
        for (;;) {
            LockMutex(&worker->mMutex);
            command = PopLoadCommand(&worker->mCommandList);
            if (command == 0) {
                UnlockMutex(&worker->mMutex);
                break;
            }
            ExecLoadCommand(command);
            FreeCommandBuffer(command);
            UnlockMutex(&worker->mMutex);
        }
    }
}
