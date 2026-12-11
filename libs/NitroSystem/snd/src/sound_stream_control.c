#include "sound_stream_control.h"
#include "code_020c8de4.h"
#include "code_020c931c.h"
#include "sound_main_init_and_channel_locks.h"

void func_020cdf84(PMSleepCallbackInfo *info);
void func_020cdf6c(PMSleepCallbackInfo *info);
extern NNSFndList sStrmList;
void NNS_FndRemoveListObject(NNSFndList *list, void *object);

// Stops the timers and the sleep callbacks of a started stream, waits for the sound commands, and shuts it down.
void ForceStopStrm(NNSSndStrm *stream) {
    u32 tag;

    if (stream->mStartFlag) {
        SND_StopTimer(stream->mChBitMask, 0, 1 << stream->mAlarmNo, 0);
        func_020cdf84(&stream->mPreSleepInfo);
        func_020cdf6c(&stream->mPostSleepInfo);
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
