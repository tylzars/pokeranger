#include "sound_stream_channels_and_buffers.h"
#include "linked_list_add_remove_and_walk.h"
#include "sound_channel_alarm_and_capture_locks.h"
#include "sound_sequence_players.h"
#include "sound_command_requests.h"
#include "sound_command_alarm_and_bank_data.h"
#include "sleep_callback_list_registration.h"
#include "interrupt_and_copy_declarations.h"
#include "integer_multiply_and_divide.h"

static s32 sStrmListInitialized;
static NNSFndList sStrmList;
static void *sStrmBufferPtrs[16];
static NNSSndStrmChannel sStrmChannel[16];

void InitStrm(NNSSndStrm *stream) {
    if (sStrmListInitialized == 0) {
        NNS_FndInitList(&sStrmList, 0);
        sStrmListInitialized = 1;
    }
    stream->mPreSleepInfo.mCallback = (PMSleepCallback) StopStrmForSleep;
    stream->mPreSleepInfo.mArg = stream;
    stream->mPostSleepInfo.mCallback = (PMSleepCallback) RestartStrmAfterSleep;
    stream->mPostSleepInfo.mArg = stream;
    stream->mChBitMask = 0;
    stream->mNumChannels = 0;
    stream->mActiveFlag = 0;
    stream->mStartFlag = 0;
}

BOOL AllocStrmChannels(NNSSndStrm *stream, s32 count, u8 *channels) {
    u32 mask;
    s32 i;

    mask = 0;
    for (i = 0; i < count; i++) {
        stream->mChannelNo[i] = channels[i];
        mask |= 1 << channels[i];
    }
    if (NNS_SndLockChannel(mask) == 0) {
        return FALSE;
    }
    stream->mNumChannels = count;
    stream->mChBitMask = mask;
    return TRUE;
}

// Unlocks the channels of the stream.
void NNS_SndStrmFreeChannel(NNSSndStrm *stream) {
    if (stream->mChBitMask == 0) {
        return;
    }
    NNS_SndUnlockChannel(stream->mChBitMask);
    stream->mChBitMask = 0;
    stream->mNumChannels = 0;
}

// Sets up the channels, alarm and buffers of a stream and fills the first blocks.
BOOL SetupStrm(NNSSndStrm *stream, u32 format, void *buffer, u32 bufferSize, s32 timer, s32 interval,
               NNSSndStrmCallback callback, void *callbackArg) {
    s32 i;
    u32 tick;
    u32 enabled;

    if (stream->mActiveFlag) {
        NNS_SndStrmStop(stream);
    }
    tick = bufferSize / (stream->mNumChannels * (interval << 5));
    tick *= interval;
    stream->mChBufLen = tick << 5;
    tick = stream->mChBufLen;
    if (format == 1) {
        tick >>= 1;
    }
    tick = timer * tick / interval;
    stream->mAlarmNo = NNS_SndAllocAlarm();
    if (stream->mAlarmNo < 0) {
        return FALSE;
    }
    for (i = 0; i < stream->mNumChannels; i++) {
        u32 ch = stream->mChannelNo[i];

        sStrmChannel[ch].mBuffer = (u8 *) buffer + stream->mChBufLen * i;
        sStrmChannel[ch].mVolume = 0;
        SND_SetupChannelPcm(ch, format, sStrmChannel[ch].mBuffer, 1, 0, stream->mChBufLen >> 2, 0x7f, 0, timer << 5,
                            0x40);
    }
    SND_SetupAlarm(stream->mAlarmNo, tick, tick, (SNDAlarmHandler) StrmAlarmCallback, stream);
    NNS_FndAppendListObject(&sStrmList, stream);
    stream->mFormat = format;
    stream->mInterval = interval;
    stream->mCallback = callback;
    stream->mCallbackArg = callbackArg;
    stream->mCurBuffer = 0;
    stream->mVolume = 0;
    stream->mActiveFlag = 1;
    enabled = OS_DisableInterrupts();
    stream->mInterval = 1;
    FillStrmBuffer(stream, STRM_STATUS_SETUP);
    stream->mInterval = interval;
    OS_RestoreInterrupts(enabled);
    return TRUE;
}

// Starts the timers of the stream and, on the first start, adds its sleep callbacks.
void NNS_SndStrmStart(NNSSndStrm *stream) {
    SND_StartTimer(stream->mChBitMask, 0, 1 << stream->mAlarmNo, 0);
    if (stream->mStartFlag) {
        return;
    }
    PrependPreSleepCallback(&stream->mPreSleepInfo);
    AppendPostSleepCallback(&stream->mPostSleepInfo);
    stream->mStartFlag = 1;
}

// Stops the stream when it is set up.
void NNS_SndStrmStop(NNSSndStrm *stream) {
    if (stream->mActiveFlag) {
        ForceStopStrm(stream);
    }
}

// Sets NNSSndStrm.mVolume and the volume of every channel of the stream, added to the volume of the channel.
void NNS_SndStrmSetVolume(NNSSndStrm *stream, s32 volume) {
    u32 channel;
    s32 channelIndex;
    s32 level;

    stream->mVolume = volume;
    for (channelIndex = 0; channelIndex < stream->mNumChannels; channelIndex++) {
        channel = stream->mChannelNo[channelIndex];
        level = SND_CalcChannelVolume(stream->mVolume + sStrmChannel[channel].mVolume);
        SND_SetChannelVolume(1 << channel, level & 0xff, level >> 8);
    }
}

void SetStrmChannelPan(NNSSndStrm *stream, s32 index, u32 value) {
    if (index > stream->mNumChannels - 1) {
        return;
    }
    QueueChannelPan(1 << stream->mChannelNo[index], value);
}

// Stops the timers and the sleep callbacks of a started stream, waits for the sound commands, and shuts it down.
void ForceStopStrm(NNSSndStrm *stream) {
    u32 tag;

    if (stream->mStartFlag) {
        SND_StopTimer(stream->mChBitMask, 0, 1 << stream->mAlarmNo, 0);
        DeletePreSleepCallback(&stream->mPreSleepInfo);
        DeletePostSleepCallback(&stream->mPostSleepInfo);
        stream->mStartFlag = 0;
        tag = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(tag);
    }
    ShutdownStrm(stream);
}

// Frees the alarm of the stream, removes it from the stream list and marks it not set up.
void ShutdownStrm(NNSSndStrm *stream) {
    NNS_SndFreeAlarm(stream->mAlarmNo);
    NNS_FndRemoveListObject(&sStrmList, stream);
    stream->mActiveFlag = 0;
}

void StrmAlarmCallback(NNSSndStrm *stream) {
    FillStrmBuffer(stream, STRM_STATUS_INTERRUPT);
}

// Has the stream callback fill the next block and steps the block index.
void FillStrmBuffer(NNSSndStrm *stream, s32 status) {
    s32 i;
    u32 len;
    u32 offset;
    len = _u32_div_f(stream->mChBufLen, stream->mInterval);
    offset = len * stream->mCurBuffer;
    for (i = 0; (i = (s32) i) < stream->mNumChannels; i = i + 1u) {
        sStrmBufferPtrs[i] = (u8 *) sStrmChannel[stream->mChannelNo[i]].mBuffer + offset;
    }

    stream->mCallback(status, stream->mNumChannels, sStrmBufferPtrs, len, stream->mFormat, stream->mCallbackArg);
    stream->mCurBuffer++;
    if (stream->mCurBuffer >= stream->mInterval) {
        stream->mCurBuffer = 0;
    }
}

// Sleep callback before sleeping: stops the stream timer.
void StopStrmForSleep(NNSSndStrm *stream) {
    u32 tag;

    if (!stream->mStartFlag) {
        return;
    }
    SND_StopTimer(stream->mChBitMask, 0, 1 << stream->mAlarmNo, 0);
    tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(tag);
}

// Sleep callback after waking: refills the blocks and restarts the timer.
void RestartStrmAfterSleep(NNSSndStrm *stream) {
    u32 enabled;

    if (!stream->mStartFlag) {
        return;
    }
    while (stream->mCurBuffer != 0) {
        enabled = OS_DisableInterrupts();
        FillStrmBuffer(stream, STRM_STATUS_INTERRUPT);
        OS_RestoreInterrupts(enabled);
    }
    SND_StartTimer(stream->mChBitMask, 0, 1 << stream->mAlarmNo, 0);
}
