#include "power_management_commands.h"
#include "power_request_lock_and_callback.h"
#include "power_reply_callback_and_init.h"
#include "interrupt_callbacks_and_enable_mask.h"
#include "arm_fifo_messaging.h"
#include "cartridge_access_and_detection.h"
#include "interrupt_and_copy_declarations.h"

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

u32 ReadRegister(u16 registerAddr, u16 *buffer) {
    u32 result;
    u32 sendResult;

    sendResult = PMi_ReadRegisterAsync(registerAddr, buffer, PMi_DummyCallback, &result);
    if (sendResult != 0) {
        return sendResult;
    }
    PMi_WaitBusy();
    return result;
}

extern PMiWork PMi_Work;

u32 PMi_WriteRegisterAsync(u32 registerAddr, u32 data, PMCallback callback, void *arg) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    PMi_Work.mCallback = callback;
    PMi_Work.mCallbackArg = arg;
    PMi_SendPxiData((registerAddr & 0xff) | 0x02006400);
    PMi_SendPxiData((data & 0xffff) | 0x01010000);
    return 0;
}

u32 WriteRegister(u16 registerAddr, u16 data) {
    u32 result;
    u32 sendResult;

    sendResult = PMi_WriteRegisterAsync(registerAddr, data, PMi_DummyCallback, &result);
    if (sendResult != 0) {
        return sendResult;
    }
    PMi_WaitBusy();
    return result;
}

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

u32 SetBackLight(u32 target, u32 powerSwitch) {
    u32 result;
    u32 sendResult;

    sendResult = PM_SetBackLightAsync(target, powerSwitch, PMi_DummyCallback, &result);
    if (sendResult != 0) {
        return sendResult;
    }
    PMi_WaitBusy();
    return result;
}

u32 PM_ForceToPowerOffAsync(PMCallback callback, void *arg) {
    return PM_SendUtilityCommandAsync(0xe, callback, arg);
}

// Sends the power-off utility command (14) and waits for the reply.
u32 PM_ForceToPowerOff(void) {
    u32 replyCode;
    u32 sendStatus;

    sendStatus = PM_ForceToPowerOffAsync(PMi_DummyCallback, &replyCode);
    if (sendStatus != 0) {
        return sendStatus;
    }
    PMi_WaitBusy();
    return replyCode;
}

// Writes register 2 and waits for the reply; start-up code passes 1 after initialising the microphone.
u32 PM_SetAmp(u32 status) {
    return WriteRegister(2, status);
}

// Reads register 0 and stores bit 0x8 through top and bit 0x4 through bottom as 0 or 1. Returns the read result.
u32 PM_GetBackLight(u32 *top, u32 *bottom) {
    u16 registerValue;
    u32 result;

    result = ReadRegister(0, &registerValue);
    if (result != 0) {
        return result;
    }
    if (top != 0) {
        *top = (registerValue & 8) != 0 ? 1 : 0;
    }
    if (bottom != 0) {
        *bottom = (registerValue & 4) != 0 ? 1 : 0;
    }
    return result;
}

u32 GetAmplifier(u32 *status) {
    u16 value;
    u32 result;

    result = ReadRegister(2, &value);
    if (result != 0) {
        return result;
    }
    if (status != 0) {
        *status = value;
    }
    return result;
}

void OS_SpinWait(u32 a);
void OS_Halt(void);
extern PMSleepCallbackInfo *PMi_PreSleepCallbackList;
extern PMSleepCallbackInfo *PMi_PostSleepCallbackList;
extern u32 PMi_LCDCount;

// Sends one word on tag 8, retrying until the FIFO accepts it.
void PMi_SendPxiData(u32 data) {
    while (PXI_SendWordByFifo(8, data, 0) != 0) {
    }
}

void PM_GoSleepMode(u32 trigger, u32 logic, u32 keyPattern) {
    u32 irq;
    u32 mask;
    u32 lcd;
    u32 top;
    u32 bottom;
    u32 forceOff = 0;
    u32 dispCnt;
    u32 subDispCnt;
    volatile u32 vblankCount;
    u32 sleepParam;
    u16 ime;

    PMi_ExecuteList(PMi_PreSleepCallbackList);
    ime = reg_OS_IME;
    reg_OS_IME = forceOff;
    irq = OS_DisableInterrupts();
    mask = OS_DisableIrqMask(0x3fffff);
    OS_SetIrqMask(0x40000);
    OS_RestoreInterrupts(irq);
    reg_OS_IME;
    reg_OS_IME = 1;
    if (trigger & 8) {
        if (SYSTEM_WORK_PTR->mWmBootBuf.mBootType == 2) {
            trigger &= ~8;
        }
    }
    if (trigger & 0x10) {
        if (CTRDG_IsExisting() == 0) {
            trigger &= ~0x10;
        }
    }
    dispCnt = reg_GX_DISPCNT;
    subDispCnt = reg_GXS_DB_DISPCNT;
    lcd = PM_GetLCDPower();
    PM_GetBackLight(&top, &bottom);
    SetBackLight(2, 0);
    vblankCount = SYSTEM_WORK_PTR->mVblankCount;
    while (vblankCount == ReadVblankCount()) {
    }
    vblankCount = SYSTEM_WORK_PTR->mVblankCount;
    reg_GX_DISPCNT &= ~0x30000;
    reg_GXS_DB_DISPCNT &= ~0x10000;
    while (vblankCount == ReadVblankCount()) {
    }
    vblankCount = SYSTEM_WORK_PTR->mVblankCount;
    while (vblankCount == ReadVblankCount()) {
    }
    sleepParam = (u16) (trigger | (top << 5) | (bottom << 6));
    logic = logic | keyPattern;
    while (PMi_SendSleepStart(sleepParam, logic) != 0) {
    }
    OS_Halt();
    OS_SpinWait(0x332340);
    if (trigger & 8) {
        if (reg_OS_IF & 0x100000) {
            forceOff = 1;
        }
    }
    if (forceOff == 0) {
        if (lcd == 1) {
            PMi_SetLCDPower(1, 1, 1, 0);
        } else {
            PMi_SetLED(1);
        }
        reg_GX_DISPCNT = dispCnt;
        reg_GXS_DB_DISPCNT = subDispCnt;
    }
    OS_DisableInterrupts();
    OS_SetIrqMask(mask);
    OS_RestoreInterrupts(irq);
    reg_OS_IME;
    reg_OS_IME = ime;
    if (forceOff != 0) {
        PM_ForceToPowerOff();
    }
    PMi_ExecuteList(PMi_PostSleepCallbackList);
}

u32 PMi_SetLCDPower(u32 sw, u32 led, u32 skip, u32 isSync) {
    switch (sw) {
        case 1:
            if (skip == 0) {
                if (((OSSystemWork *) 0x027ffc00)->mVblankCount - PMi_LCDCount <= 7) {
                    return 0;
                }
            }
            if (led != 0) {
                if (isSync != 0) {
                    PMi_SetLED(led);
                } else {
                    PMi_SetLEDAsync(led, 0, 0);
                }
            }
            reg_GX_POWCNT |= 1;
            break;
        case 0:
            reg_GX_POWCNT &= ~1;
            PMi_LCDCount = ((OSSystemWork *) 0x027ffc00)->mVblankCount;
            if (led != 0) {
                if (isSync != 0) {
                    PMi_SetLED(led);
                } else {
                    PMi_SetLEDAsync(led, 0, 0);
                }
            }
            break;
    }
    return 1;
}

BOOL PM_SetLCDPower(u32 sw) {
    if (sw != POWER_SWITCH_ARG_ON) {
        sw = POWER_SWITCH_ARG_OFF;
    }
    return PMi_SetLCDPower(sw, 0, 0, 1);
}

// Returns bit 0 of reg_GX_POWCNT: 1 while the screens are powered.
int PM_GetLCDPower(void) {
    return (reg_GX_POWCNT & 1) != 0 ? 1 : 0;
}

// Puts info first in *listp.
void PMi_PrependList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info) {
    if (listp != 0) {
        info->mNext = *listp;
        *listp = info;
    }
}

// Puts info last in *listp.
void PMi_AppendList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info) {
    PMSleepCallbackInfo *last;
    PMSleepCallbackInfo *next;

    if (listp == 0) {
        return;
    }
    last = *listp;
    if (last == 0) {
        info->mNext = 0;
        *listp = info;
        return;
    }
    next = last->mNext;
    while (next != 0) {
        last = next;
        next = next->mNext;
    }
    info->mNext = next;
    last->mNext = info;
}

// Unlinks info from *listp.
void PMi_DeleteList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info) {
    PMSleepCallbackInfo *current;
    PMSleepCallbackInfo *previous;

    if (listp == 0) {
        return;
    }
    current = *listp;
    previous = current;
    if (current == 0) {
        return;
    }
    do {
        if (current == info) {
            if (current == previous) {
                *listp = current->mNext;
            } else {
                previous->mNext = current->mNext;
            }
            return;
        }
        previous = current;
        current = current->mNext;
    } while (current != 0);
}

// Calls PMSleepCallbackInfo.mCallback with mArg for each entry of the list.
void PMi_ExecuteList(PMSleepCallbackInfo *list) {
    if (list == 0) {
        return;
    }
    do {
        list->mCallback(list->mArg);
        list = list->mNext;
    } while (list != 0);
}
