#include "code_020bd650.h"
#include "code_020c8de4.h"
#include "code_020c931c.h"

void func_020cdf9c(PMSleepCallbackInfo *info);
void func_020cdfb4(PMSleepCallbackInfo *info);
void ForceStopStrm(NNSSndStrm *stream);
extern NNSSndStrmChannel sStrmChannel[16];

// Starts the timers of the stream and, on the first start, adds its sleep callbacks.
void NNS_SndStrmStart(NNSSndStrm *stream) {
    SND_StartTimer(stream->mChBitMask, 0, 1 << stream->mAlarmNo, 0);
    if (stream->mStartFlag) {
        return;
    }
    func_020cdfb4(&stream->mPreSleepInfo);
    func_020cdf9c(&stream->mPostSleepInfo);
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
