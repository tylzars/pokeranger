#pragma once

#include "types.h"
#include "registers.h"
#include "interrupt_callbacks_and_enable_mask.h"

typedef struct TickReading {
    /* 00 */ u16 mCounter;
    /* 04 */ u64 mOverflowCount;
} TickReading;

#define reg_OS_TM1CNT_L (*(vu16 *) 0x04000104)
#define reg_OS_TM1CNT_H (*(vu16 *) 0x04000106)
#define REG_EXMEMCNT (*(vu16 *) 0x4000204)
#define REG_IME (*(vu16 *) 0x4000208)
#define REG_IE (*(vu32 *) 0x4000210)
#define REG_IF (*(vu32 *) 0x4000214)
#define THREAD_STATE_PARKED 0
#define THREAD_STATE_RUNNABLE 1
#define THREAD_STATE_FINISHED 2
#define MEM_REGION_MAIN_RAM 0
#define MEM_REGION_MAIN_RAM_EXTRA 2
#define MEM_REGION_ITCM 3
#define MEM_REGION_DTCM 4
#define MEM_REGION_SHARED 5
#define MEM_REGION_WRAM 6

#ifdef __cplusplus
extern "C" {
#endif

void OSi_SetTimerReserved(u32 timerNum);
u32 OS_GetTickLo(void);
u64 OS_GetTick(void);
void OSi_CountUpTick(void);
void OS_InitTick(void);
void OS_InitAlarm(void);
void OS_InitVAlarm(void);

#ifdef __cplusplus
}
#endif
