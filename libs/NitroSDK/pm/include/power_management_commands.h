#pragma once

#include "types.h"
#include "registers.h"
#include "interrupt_callbacks_and_enable_mask.h"
#include "console_type_detection.h"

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

// Values of the status argument of PMi_SetLEDAsync.
enum {
    LED_STATUS_ARG_ON = 1,
    LED_STATUS_ARG_SECOND,
    LED_STATUS_ARG_THIRD,
};

// Utility commands PMi_SetLEDAsync sends.
enum {
    LED_COMMAND_ON = 1,
    LED_COMMAND_FOR_THIRD_STATUS,
    LED_COMMAND_FOR_SECOND_STATUS,
};

typedef struct PMiWork {
    // Nonzero while a command is in flight.
    /* 00 */ volatile s32 mLock;
    // Called once with the reply result when the command finishes; 0 when there is none.
    /* 04 */ PMCallback mCallback;
    // Second argument of mCallback.
    /* 08 */ void *mCallbackArg;
    // Where the reply byte of the get-LED-pattern command (0x67) is stored.
    /* 0c */ u32 *mWork;
} PMiWork;

// One per register number 0 to 3: where a register read puts the reply byte.
typedef struct PMData16 {
    // Cleared when a read is requested and set to 1 when its reply arrives; nothing reads it.
    /* 00 */ u16 mFlag;
    /* 02 */ u8 mUnk_02[2];
    // Where the reply byte is stored; 0 when the caller gave none.
    /* 04 */ u16 *mBuffer;
} PMData16;

#ifdef __cplusplus
extern "C" {
#endif

void PMi_ExecuteList(PMSleepCallbackInfo *list);
void PMi_DeleteList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info);
void PMi_AppendList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info);
void PMi_PrependList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info);
BOOL PM_GetLCDPower(void);
BOOL PM_SetLCDPower(u32 sw);
BOOL PMi_SetLCDPower(u32 sw, u32 led, u32 skip, u32 isSync);
void PM_GoSleepMode(u32 trigger, u32 logic, u32 keyPattern);
void PMi_SendPxiData(u32 data);
u32 GetAmplifier(u32 *status);
u32 PM_GetBackLight(u32 *top, u32 *bottom);
u32 PM_SetAmp(u32 status);
u32 PM_ForceToPowerOff(void);
u32 PM_ForceToPowerOffAsync(PMCallback callback, void *arg);
u32 SetBackLight(u32 target, u32 powerSwitch);
u32 PM_SetBackLightAsync(u32 target, u32 sw, PMCallback callback, void *arg);
u32 PMi_SetLED(u32 status);
u32 PMi_SetLEDAsync(u32 status, PMCallback callback, void *arg);
u32 WriteRegister(u16 registerAddr, u16 data);
u32 PMi_WriteRegisterAsync(u32 registerAddr, u32 data, PMCallback callback, void *arg);
u32 ReadRegister(u16 registerAddr, u16 *buffer);
u32 PMi_ReadRegisterAsync(u32 registerAddr, u16 *buffer, PMCallback callback, void *arg);
u32 PM_SendUtilityCommandAsync(u32 number, PMCallback callback, void *arg);
s32 PMi_SendSleepStart(u32 trigger, u16 keyIntrData);

static inline u32 ReadVblankCount(void) {
    return SYSTEM_WORK_PTR->mVblankCount;
}

#ifdef __cplusplus
}
#endif
