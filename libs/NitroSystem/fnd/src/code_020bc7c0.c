#include "code_020bc7c0.h"
#include "code_020c9098.h"
#include "code_020c929c.h"
#include "sound_main_init_and_channel_locks.h"
#include "sound_capture_effect.h"
#include "code_020bca1c.h"
#include "code_020cdf6c.h"
#include "code_020bf8c4.h"
#include "sound_command_requests.h"

static s8 sCurDriverInfo;
static u32 sNnsSndInitialized;
static u32 sDriverInfoFirstFlag;
static PMSleepCallbackInfo sPostSleepCallback;
static PMSleepCallbackInfo sPreSleepCallback;

// Sets up the sound driver, the sleep callbacks and the resource, capture and player state once.
void NNS_SndInit(void) {
    if (sNnsSndInitialized != 0) {
        return;
    }
    sNnsSndInitialized = 1;
    SND_Init();
    sPreSleepCallback.mCallback = BeginSleep;
    sPreSleepCallback.mArg = 0;
    sPostSleepCallback.mCallback = (PMSleepCallback) EndSleep;
    sPostSleepCallback.mArg = 0;
    PrependPreSleepCallback(&sPreSleepCallback);
    AppendPostSleepCallback(&sPostSleepCallback);
    NNSi_SndInitResourceMgr();
    InitCaptureState();
    NNSi_SndPlayerInit();
    sCurDriverInfo = -1;
    sDriverInfoFirstFlag = 1;
}

// Handles the driver replies, then runs the player and capture updates and sends the queued commands.
void NNS_SndMain(void) {
    while (SND_RecvCommandReply(0) != 0) {
    }
    NNSi_SndPlayerMain();
    NNSi_SndCaptureMain();
    ArcStrmMain();
    SND_FlushCommand(0);
}

// Sleep callback: stops the capture and the sound timers and waits for the sound commands to finish.
void BeginSleep(void *arg) {
    u32 tag;

    NNSi_SndCaptureBeginSleep();
    SND_StopTimer(0, 0, 0, 0);
    tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(tag);
}

void EndSleep(void) {
    NNSi_SndCaptureEndSleep();
}
