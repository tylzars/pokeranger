#include "code_020ce970.h"
#include "code_020c9fc4.h"
#include "power_management_commands.h"
#include "code_020c9fb8.h"
#include "code_020ceb20.h"

u16 gPowerInitialized;
volatile s32 PMi_SleepEndFlag;
PMSleepCallbackInfo *PMi_PostSleepCallbackList;
u32 PMi_LCDCount;
PMSleepCallbackInfo *PMi_PreSleepCallbackList;
volatile s32 PMi_SyncFlag;
PMiWork PMi_Work;
OSMutex gPowerMutex;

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

// Receive handler of the tag-8 channel. An error finishes the command with 2. Replies 0x70-0x73 store their byte
// through PMData16.mBuffer (result 0); 0x60 sets PMi_SyncFlag; 0x62 sets PMi_SleepEndFlag; 0x67
// stores through PMiWork.mWork (result 0). Then finishes the command with the result.
void PMi_CommonCallback(u32 tag, u32 data, u32 err) {
    u16 reply;
    u16 pxiCommand;
    u32 *work;

    if (err != 0) {
        PMi_CallCallbackAndUnlock(2);
        return;
    }
    pxiCommand = (data & 0x7f00) >> 8;
    reply = data & 0xff;
    if (pxiCommand >= 0x70 && pxiCommand <= 0x73) {
        u16 *buffer;
        u16 value;

        value = reply & 0xff;
        buffer = PMi_RegisterBuffer[pxiCommand - 0x70].mBuffer;
        if (buffer != 0) {
            *buffer = value;
        }
        PMi_RegisterBuffer[pxiCommand - 0x70].mFlag = 1;
        reply = 0;
    } else if (pxiCommand == 0x60) {
        PMi_SyncFlag = 1;
    } else if (pxiCommand == 0x62) {
        PMi_SleepEndFlag = 1;
    } else if (pxiCommand == 0x67) {
        work = PMi_Work.mWork;
        if (work != 0) {
            *work = reply;
        }
        reply = 0;
    }
    PMi_CallCallbackAndUnlock(reply);
}
