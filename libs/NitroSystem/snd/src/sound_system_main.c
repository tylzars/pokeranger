#include "sound_system_main.h"
#include "code_020bc7c0.h"
#include "code_020c90c0.h"
#include "code_020c931c.h"
#include "sound_main_init_and_channel_locks.h"
#include "sound_capture_effect.h"

static s8 sCurDriverInfo;
static u32 sNnsSndInitialized;
static u32 sDriverInfoFirstFlag;
static PMSleepCallbackInfo sPostSleepCallback;
static PMSleepCallbackInfo sPreSleepCallback;

void BeginSleep(void *arg);
void NNSi_SndPlayerInit(void);
void PrependPreSleepCallback(PMSleepCallbackInfo *info);
void AppendPostSleepCallback(PMSleepCallbackInfo *info);
void NNSi_SndPlayerMain(void);
void func_020c0e30(void);

// Sets up the sound driver, the sleep callbacks and the resource, capture and player state once.
void NNS_SndInit(void) {
    if (sNnsSndInitialized != 0) {
        return;
    }
    sNnsSndInitialized = 1;
    SND_Init();
    sPreSleepCallback.mCallback = BeginSleep;
    sPreSleepCallback.mArg = 0;
    sPostSleepCallback.mCallback = (PMSleepCallback) func_020bc7c0;
    sPostSleepCallback.mArg = 0;
    PrependPreSleepCallback(&sPreSleepCallback);
    AppendPostSleepCallback(&sPostSleepCallback);
    NNSi_SndInitResourceMgr();
    func_020bdce4();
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
    func_020c0e30();
    SND_FlushCommand(0);
}
