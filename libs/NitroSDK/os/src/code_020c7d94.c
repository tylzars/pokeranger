#include "code_020c7d94.h"

OSIrqMask OS_DisableIrqMask(OSIrqMask intr);
extern u32 OSi_VAlarmQueue[2];
extern u32 OSi_PreviousVCount;
extern u32 OSi_VFrameCount;
extern u16 OSi_UseVAlarm;
extern u32 OSi_AlarmQueue[2];
extern u16 OSi_UseAlarm;
extern volatile u64 data_020f6ca4;
void OS_SetIrqFunction(u32 intrBit, void (*function)(u32));
extern u16 OSi_UseTick;
extern u32 OSi_NeedResetTimer;
OSIrqMask OS_EnableIrqMask(OSIrqMask intr);
void OSi_EnterTimerCallback(s32 timerNo, void (*callback)(u32), s32 arg);
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
extern u16 OSi_TimerReserved;

void OS_InitVAlarm(void) {
    if (OSi_UseVAlarm != 0) {
        return;
    }
    OSi_UseVAlarm = 1;
    OSi_VAlarmQueue[0] = 0;
    OSi_VAlarmQueue[1] = 0;
    OS_DisableIrqMask(4);
    OSi_VFrameCount = 0;
    OSi_PreviousVCount = 0;
}

void OS_InitAlarm(void) {
    if (OSi_UseAlarm != 0) {
        return;
    }
    OSi_UseAlarm = 1;
    OSi_SetTimerReserved(1);
    OSi_AlarmQueue[0] = 0;
    OSi_AlarmQueue[1] = 0;
    OS_DisableIrqMask(16);
}

void OS_InitTick(void) {
    if (OSi_UseTick != 0) {
        return;
    }
    OSi_UseTick = 1;
    OSi_SetTimerReserved(0);
    data_020f6ca4 = 0;
    reg_OS_TM0CNT_H = 0;
    reg_OS_TM0CNT_L = 0;
    reg_OS_TM0CNT_H = 0xc1;
    OS_SetIrqFunction(8, (void (*)(u32))OSi_CountUpTick);
    OS_EnableIrqMask(8);
    OSi_NeedResetTimer = 0;
}

void OSi_CountUpTick(void) {
    data_020f6ca4 += 1;
    if (OSi_NeedResetTimer != 0) {
        reg_OS_TM0CNT_H = 0;
        reg_OS_TM0CNT_L = 0;
        reg_OS_TM0CNT_H = 0xc1;
        OSi_NeedResetTimer = 0;
    }
    OSi_EnterTimerCallback(0, (void (*)(u32)) OSi_CountUpTick, 0);
}

u64 OS_GetTick(void) {
    volatile Unk020c7d94 a;
    u32 c;

    c = OS_DisableInterrupts();
    a.mUnk_00 = reg_OS_TM0CNT_L;
    a.mUnk_04 = data_020f6ca4 & 0xffffffffffffULL;
    if ((reg_OS_IF & 8) != 0 && (a.mUnk_00 & 0x8000) == 0) {
        a.mUnk_04 += 1;
    }
    OS_RestoreInterrupts(c);
    return (a.mUnk_04 << 16) | a.mUnk_00;
}

u32 OS_GetTickLo(void) {
    u32 timerCounter;
    timerCounter = reg_OS_TM0CNT_L;
    return timerCounter;
}

void OSi_SetTimerReserved(u32 timerNum) {
    OSi_TimerReserved |= 1 << timerNum;
}
