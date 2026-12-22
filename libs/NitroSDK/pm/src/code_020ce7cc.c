#include "code_020ce7cc.h"
#include "power_management_commands.h"
#include "code_020ceb20.h"
#include "code_020cea5c.h"

extern volatile s32 PMi_SleepEndFlag;
extern volatile s32 PMi_SyncFlag;
extern PMiWork PMi_Work;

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
