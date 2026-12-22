#include "code_020c7d94.h"
#include "code_020c5b4c.h"
#include "code_020c5c00.h"
#include "data_020f6cac.h"
#include "data_020f6cb8.h"

void OS_SetIrqFunction(u32 intrBit, void (*function)(u32));
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
static u16 OSi_TimerReserved;
static u16 OSi_UseTick;
static u32 OSi_NeedResetTimer;
static volatile u64 gTickCount;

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
    gTickCount = 0;
    reg_OS_TM0CNT_H = 0;
    reg_OS_TM0CNT_L = 0;
    reg_OS_TM0CNT_H = 0xc1;
    OS_SetIrqFunction(8, (void (*)(u32))OSi_CountUpTick);
    OS_EnableIrqMask(8);
    OSi_NeedResetTimer = 0;
}

void OSi_CountUpTick(void) {
    gTickCount += 1;
    if (OSi_NeedResetTimer != 0) {
        reg_OS_TM0CNT_H = 0;
        reg_OS_TM0CNT_L = 0;
        reg_OS_TM0CNT_H = 0xc1;
        OSi_NeedResetTimer = 0;
    }
    OSi_EnterTimerCallback(0, (void (*)(u32)) OSi_CountUpTick, 0);
}

u64 OS_GetTick(void) {
    volatile TickReading a;
    u32 c;

    c = OS_DisableInterrupts();
    a.mCounter = reg_OS_TM0CNT_L;
    a.mOverflowCount = gTickCount & 0xffffffffffffULL;
    if ((reg_OS_IF & 8) != 0 && (a.mCounter & 0x8000) == 0) {
        a.mOverflowCount += 1;
    }
    OS_RestoreInterrupts(c);
    return (a.mOverflowCount << 16) | a.mCounter;
}

u32 OS_GetTickLo(void) {
    u32 timerCounter;
    timerCounter = reg_OS_TM0CNT_L;
    return timerCounter;
}

void OSi_SetTimerReserved(u32 timerNum) {
    OSi_TimerReserved |= 1 << timerNum;
}
