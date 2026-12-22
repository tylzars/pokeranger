#include "code_020cea5c.h"
#include "code_020ca19c.h"
#include "code_020ce7cc.h"

void func_020c9fb8(void);

u16 data_020f89a0;
s32 PMi_SleepEndFlag;
PMSleepCallbackInfo *PMi_PostSleepCallbackList;
u32 PMi_LCDCount;
PMSleepCallbackInfo *PMi_PreSleepCallbackList;
s32 PMi_SyncFlag;
PMiWork PMi_Work;
Unk020c6f30 data_020f89c8;

PMData16 PMi_RegisterBuffer[4];

void func_020cea5c(void) {
    s32 i;

    if (data_020f89a0 != 0) {
        return;
    }
    data_020f89a0 = 1;
    PMi_Work.mLock = 0;
    PMi_Work.mCallback = 0;
    func_020c9fb8();
    while (PXI_IsCallbackReady(8, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(8, (void (*)(u32 a, u32 b)) PMi_CommonCallback);
    for (i = 0; i < 4; i++) {
        PMi_RegisterBuffer[i].mFlag = 0;
    }
    func_020c6f30(&data_020f89c8);
    PMi_LCDCount = ((OSSystemWork *) 0x027ffc00)->mVblankCount;
}
