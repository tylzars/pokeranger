#pragma once

#include "registers.h"
#include "types.h"
#include "interrupt_control_4.h"
#include "code_020c6950.h"

typedef void (*PMSleepCallback)(void *arg);

typedef struct PMSleepCallbackInfo {
    /* 00 */ PMSleepCallback mCallback;
    /* 04 */ void *mArg;
    /* 08 */ struct PMSleepCallbackInfo *mNext;
} PMSleepCallbackInfo;

typedef void (*PMCallback)(u32 result, void *arg);

// Values of the sw argument of the power and backlight commands.
#define POWER_SWITCH_ARG_OFF 0

#define POWER_SWITCH_ARG_ON 1

static inline u32 func_0206ccf0_inline(void) {
    return SYSTEM_WORK_PTR->mVblankCount;
}

#ifdef __cplusplus
extern "C" {
#endif

void PMi_ExecuteList(PMSleepCallbackInfo *list);
void PMi_DeleteList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info);
void PMi_AppendList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info);
void PMi_PrependList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info);
int PM_GetLCDPower(void);
BOOL PM_SetLCDPower(u32 sw);
u32 PMi_SetLCDPower(u32 sw, u32 led, u32 skip, u32 isSync);
void PM_GoSleepMode(u32 trigger, u32 logic, u32 keyPattern);
void PMi_SendPxiData(u32 data);

#ifdef __cplusplus
}
#endif
