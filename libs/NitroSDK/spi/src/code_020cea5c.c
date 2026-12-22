#include "code_020cea5c.h"
#include "code_020ca19c.h"
#include "code_020ce7cc.h"
#include "code_020c9fb8.h"

u16 gPowerInitialized;
s32 PMi_SleepEndFlag;
PMSleepCallbackInfo *PMi_PostSleepCallbackList;
u32 PMi_LCDCount;
PMSleepCallbackInfo *PMi_PreSleepCallbackList;
s32 PMi_SyncFlag;
PMiWork PMi_Work;
Unk020c6f30 gPowerMutex;

PMData16 PMi_RegisterBuffer[4];

void InitPower(void) {
    s32 i;

    if (gPowerInitialized != 0) {
        return;
    }
    gPowerInitialized = 1;
    PMi_Work.mLock = 0;
    PMi_Work.mCallback = 0;
    InitFifoLink();
    while (PXI_IsCallbackReady(8, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(8, (void (*)(u32 a, u32 b)) PMi_CommonCallback);
    for (i = 0; i < 4; i++) {
        PMi_RegisterBuffer[i].mFlag = 0;
    }
    InitMutex(&gPowerMutex);
    PMi_LCDCount = ((OSSystemWork *) 0x027ffc00)->mVblankCount;
}
