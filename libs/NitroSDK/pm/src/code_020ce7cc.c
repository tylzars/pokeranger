#include "code_020ce7cc.h"

u32 PMi_SetLCDPower(u32 sw, u32 led, u32 skip, u32 isSync);
extern volatile s32 PMi_SleepEndFlag;
extern volatile s32 PMi_SyncFlag;
void PMi_SendPxiData(u32 data);
s32 PMi_Lock(void);
extern PMiWork PMi_Work;
extern PMData16 PMi_RegisterBuffer[5];

s32 PMi_SendSleepStart(u32 trigger, u16 keyIntrData) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    PMi_SyncFlag = 0;
    PMi_SendPxiData(0x03006000);
    do {
    } while (PMi_SyncFlag == 0);
    PMi_SyncFlag = 0;
    PMi_SleepEndFlag = 0;
    PMi_SetLCDPower(0, 2, 0, 0);
    PMi_SendPxiData((trigger & 0xff) | 0x02006100);
    PMi_SendPxiData((keyIntrData & 0xffff) | 0x01010000);
    return 0;
}

u32 PM_SendUtilityCommandAsync(u32 number, PMCallback callback, void *arg) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    PMi_Work.mCallback = callback;
    PMi_Work.mCallbackArg = arg;
    PMi_SendPxiData(((number >> 16) & 0xff) | 0x02006300);
    PMi_SendPxiData((number & 0xffff) | 0x01010000);
    return 0;
}

u32 PMi_ReadRegisterAsync(u32 registerAddr, u16 *buffer, PMCallback callback, void *arg) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    PMi_RegisterBuffer[registerAddr].mFlag = 0;
    PMi_Work.mCallback = callback;
    PMi_Work.mCallbackArg = arg;
    PMi_RegisterBuffer[registerAddr].mBuffer = buffer;
    PMi_SendPxiData((registerAddr & 0xff) | 0x03006500);
    return 0;
}
