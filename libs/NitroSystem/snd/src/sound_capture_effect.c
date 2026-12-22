#include "sound_capture_effect.h"
#include "code_020c8de4.h"
#include "code_020c931c.h"
#include "sound_command_requests.h"
#include "sound_fader.h"
#include "sound_main_init_and_channel_locks.h"
#include "code_020c6ad0.h"

static s32 data_020f5a00;
static OSMessageQueue sMesgQ;
static CaptureParam sCapParam;

void InitCaptureState(void) {
    data_020f5a00 = 0;
    sCapParam.mActiveFlag = 0;
}

s32 NNSi_SndFaderGet(NNSSndFader *fade);
void NNS_SndUnlockChannel(u32 channels);
void DC_FlushRange(const void *startAddr, u32 nBytes);
void func_020c87c4(u32 data, void *destp, u32 size);

// For a reverb capture steps the fader, stops the capture when the fade out has finished and otherwise sets the
// volume of the playback channels from the fader.
void NNSi_SndCaptureMain(void) {
    CaptureParam *capture = &sCapParam;
    NNSSndFader *levelFader;
    s32 scaledLevel;

    if (capture->mActiveFlag == 0) {
        return;
    }
    if (capture->mType != 0) {
        return;
    }
    levelFader = &capture->mFader;
    NNSi_SndFaderUpdate(levelFader);
    if (capture->mFadeOutFlag != 0 && NNSi_SndFaderIsFinished(levelFader) != 0) {
        NNSi_SndCaptureStop();
        return;
    }
    scaledLevel = NNSi_SndFaderGet(levelFader) >> 8;
    if (scaledLevel == capture->mVolume) {
        return;
    }
    SND_SetChannelVolume(capture->mPlayChBitMask, scaledLevel, 0);
    capture->mVolume = scaledLevel;
}

// Stops the timers, waits for the commands, drops the alarm messages, unlocks what the capture locked and restores
// the output selector of an effect capture.
void NNSi_SndCaptureStop(void) {
    CaptureParam *capture = &sCapParam;
    s32 hasAlarm;
    u32 tag;

    if (capture->mActiveFlag == 0) {
        return;
    }
    hasAlarm = capture->mAlarmNo >= 0;
    SND_StopTimer(capture->mPlayChBitMask, capture->mCapBitMask, hasAlarm != 0 ? 1 << capture->mAlarmNo : 0, 0);
    if (hasAlarm != 0) {
        tag = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(tag);
        while (ReceiveMessage(&sMesgQ, 0, 0) != 0) {
        }
    }
    if (capture->mCapBitMask != 0) {
        NNS_SndUnlockCapture(capture->mCapBitMask);
    }
    if (capture->mChBitMask != 0) {
        NNS_SndUnlockChannel(capture->mChBitMask);
    }
    if (hasAlarm != 0) {
        NNS_SndFreeAlarm(capture->mAlarmNo);
    }
    if (capture->mType == 1) {
        SND_SetOutputSelector(0, 0, 0, 0);
    }
    capture->mActiveFlag = 0;
}

// Stops the capture timers and waits for the commands, for the sleep mode.
void NNSi_SndCaptureBeginSleep(void) {
    CaptureParam *capture = &sCapParam;
    u32 tag;

    if (capture->mActiveFlag == 0) {
        return;
    }
    SND_StopTimer(capture->mPlayChBitMask, capture->mCapBitMask, capture->mAlarmNo >= 0 ? 1 << capture->mAlarmNo : 0,
                  0);
    tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(tag);
}

// Clears and flushes both buffers and restarts the capture timers after sleep mode.
void NNSi_SndCaptureEndSleep(void) {
    CaptureParam *capture = &sCapParam;
    volatile u32 zeroL;
    volatile u32 zeroR;

    if (capture->mActiveFlag == 0) {
        return;
    }
    capture->mCurBuffer = 0;
    zeroL = 0;
    func_020c87c4(zeroL, capture->mBufferL, capture->mBufLen);
    zeroR = 0;
    func_020c87c4(zeroR, capture->mBufferR, capture->mBufLen);
    DC_FlushRange(capture->mBufferL, capture->mBufLen);
    DC_FlushRange(capture->mBufferR, capture->mBufLen);
    SND_StartTimer(capture->mPlayChBitMask, capture->mCapBitMask, capture->mAlarmNo >= 0 ? 1 << capture->mAlarmNo : 0,
                   0);
}
