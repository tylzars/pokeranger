#include "sound_system_main.h"
#include "code_020bc7c0.h"
#include "code_020c90c0.h"
#include "code_020c931c.h"
#include "sound_main_init_and_channel_locks.h"

extern PMSleepCallbackInfo sPreSleepCallback;
extern u32 sDriverInfoFirstFlag;
void BeginSleep(void *arg);
extern PMSleepCallbackInfo sPostSleepCallback;
void NNSi_SndPlayerInit(void);
void func_020bdce4(void);
void func_020cdfb4(PMSleepCallbackInfo *info);
void func_020cdf9c(PMSleepCallbackInfo *info);
extern s8 sCurDriverInfo;
extern u32 sNnsSndInitialized;
void NNSi_SndPlayerMain(void);
void NNSi_SndCaptureMain(void);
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
    func_020cdfb4(&sPreSleepCallback);
    func_020cdf9c(&sPostSleepCallback);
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
