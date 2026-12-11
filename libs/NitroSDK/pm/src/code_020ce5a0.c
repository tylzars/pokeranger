#include "code_020ce5a0.h"

u32 PM_SendUtilityCommandAsync(u32 number, PMCallback callback, void *arg);
void PMi_WaitBusy(void);
void PMi_DummyCallback(u32 result, void *arg);

u32 PMi_SetLEDAsync(u32 status, PMCallback callback, void *arg) {
    u32 utilityCommand;

    switch (status) {
        case LED_STATUS_ARG_ON:
            utilityCommand = LED_COMMAND_ON;
            break;
        case LED_STATUS_ARG_THIRD:
            utilityCommand = LED_COMMAND_FOR_THIRD_STATUS;
            break;
        case LED_STATUS_ARG_SECOND:
            utilityCommand = LED_COMMAND_FOR_SECOND_STATUS;
            break;
        default:
            utilityCommand = 0;
            break;
    }
    if (utilityCommand == 0) {
        return 0xffff;
    }
    return PM_SendUtilityCommandAsync(utilityCommand, callback, arg);
}

u32 PMi_SetLED(u32 status) {
    u32 replyCode;
    u32 sendStatus;

    sendStatus = PMi_SetLEDAsync(status, PMi_DummyCallback, &replyCode);
    if (sendStatus != 0) {
        return sendStatus;
    }
    PMi_WaitBusy();
    return replyCode;
}

u32 PM_SetBackLightAsync(u32 target, u32 sw, PMCallback callback, void *arg) {
    u32 utilityCommand;

    utilityCommand = 0;
    if (target == 0) {
        if (sw == POWER_SWITCH_ARG_ON) {
            utilityCommand = 6;
        }
        if (sw == POWER_SWITCH_ARG_OFF) {
            utilityCommand = 7;
        }
    } else if (target == 1) {
        if (sw == POWER_SWITCH_ARG_ON) {
            utilityCommand = 4;
        }
        if (sw == POWER_SWITCH_ARG_OFF) {
            utilityCommand = 5;
        }
    } else if (target == 2) {
        if (sw == POWER_SWITCH_ARG_ON) {
            utilityCommand = 8;
        }
        if (sw == POWER_SWITCH_ARG_OFF) {
            utilityCommand = 9;
        }
    }
    if (utilityCommand == 0) {
        return 0xffff;
    }
    return PM_SendUtilityCommandAsync(utilityCommand, callback, arg);
}
