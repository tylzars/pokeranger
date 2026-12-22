#include "code_020bd43c.h"
#include "code_020bd3c4.h"
#include "linked_list_init.h"
#include "code_020bc990.h"
#include "code_020bc154.h"
#include "code_020c8de4.h"
#include "sound_command_requests.h"
#include "sound_main_init_and_channel_locks.h"
#include "linked_list_ops.h"
#include "code_020c931c.h"
#include "code_020c8db8.h"
#include "code_020cdf6c.h"

static s32 data_020f5930;
static NNSFndList sStrmList;
static void *data_020f5940[16];
static NNSSndStrmChannel sStrmChannel[16];

void func_020bd9b4(NNSSndStrm *stream) {
    if (data_020f5930 == 0) {
        NNS_FndInitList(&sStrmList, 0);
        data_020f5930 = 1;
    }
    stream->mPreSleepInfo.mCallback = (PMSleepCallback) func_020bd43c;
    stream->mPreSleepInfo.mArg = stream;
    stream->mPostSleepInfo.mCallback = (PMSleepCallback) func_020bd3c4;
    stream->mPostSleepInfo.mArg = stream;
    stream->mChBitMask = 0;
    stream->mNumChannels = 0;
    stream->mActiveFlag = 0;
    stream->mStartFlag = 0;
}

BOOL func_020bd950(NNSSndStrm *stream, s32 count, u8 *channels) {
    u32 mask;
    s32 i;

    mask = 0;
    for (i = 0; i < count; i++) {
        stream->mChannelNo[i] = channels[i];
        mask |= 1 << channels[i];
    }
    if (NNS_SndLockChannel(mask) == 0) {
        return 0;
    }
    stream->mNumChannels = count;
    stream->mChBitMask = mask;
    return 1;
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

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

BOOL func_020bd750(NNSSndStrm *stream, u32 b, void *c, u32 d, s32 e, s32 f, NNSSndStrmCallback g, void *h) {
    s32 i;
    u32 tick;
    u32 enabled;

    if (stream->mActiveFlag) {
        NNS_SndStrmStop(stream);
    }
    tick = d / (stream->mNumChannels * (f << 5));
    tick *= f;
    stream->mChBufLen = tick << 5;
    tick = stream->mChBufLen;
    if (b == 1) {
        tick >>= 1;
    }
    tick = e * tick / f;
    stream->mAlarmNo = NNS_SndAllocAlarm();
    if (stream->mAlarmNo < 0) {
        return 0;
    }
    for (i = 0; i < stream->mNumChannels; i++) {
        u32 ch = stream->mChannelNo[i];

        sStrmChannel[ch].mBuffer = (u8 *) c + stream->mChBufLen * i;
        sStrmChannel[ch].mVolume = 0;
        SND_SetupChannelPcm(ch, b, sStrmChannel[ch].mBuffer, 1, 0, stream->mChBufLen >> 2, 0x7f, 0, e << 5, 0x40);
    }
    SND_SetupAlarm(stream->mAlarmNo, tick, tick, (SNDAlarmHandler) func_020bd548, stream);
    NNS_FndAppendListObject(&sStrmList, stream);
    stream->mFormat = b;
    stream->mInterval = f;
    stream->mCallback = g;
    stream->mCallbackArg = h;
    stream->mCurBuffer = 0;
    stream->mVolume = 0;
    stream->mActiveFlag = 1;
    enabled = OS_DisableInterrupts();
    stream->mInterval = 1;
    func_020bd490(stream, 0);
    stream->mInterval = f;
    OS_RestoreInterrupts(enabled);
    return 1;
}

void ForceStopStrm(NNSSndStrm *stream);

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

void func_020bd60c(NNSSndStrm *stream, s32 index, u32 value) {
    if (index > stream->mNumChannels - 1) {
        return;
    }
    func_020c8db8(1 << stream->mChannelNo[index], value);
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

void func_020bd548(NNSSndStrm *stream) {
    func_020bd490(stream, 1);
}

s32 _u32_div_f(s32 a, s32 b);

void func_020bd490(NNSSndStrm *stream, s32 status) {
    s32 i;
    u32 len;
    u32 offset;
    len = _u32_div_f(stream->mChBufLen, stream->mInterval);
    offset = len * stream->mCurBuffer;
    for (i = 0; (i = (s32) i) < stream->mNumChannels; i = i + 1u) {
        data_020f5940[i] = (u8 *) sStrmChannel[stream->mChannelNo[i]].mBuffer + offset;
    }

    stream->mCallback(status, stream->mNumChannels, data_020f5940, len, stream->mFormat, stream->mCallbackArg);
    stream->mCurBuffer++;
    if (stream->mCurBuffer >= stream->mInterval) {
        stream->mCurBuffer = 0;
    }
}

void func_020bd43c(NNSSndStrm *stream) {
    u32 tag;

    if (!stream->mStartFlag) {
        return;
    }
    SND_StopTimer(stream->mChBitMask, 0, 1 << stream->mAlarmNo, 0);
    tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(tag);
}
