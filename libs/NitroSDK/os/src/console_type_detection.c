#include "console_type_detection.h"
#include "blocking_message_queue.h"
#include "lock_word_and_bus_ownership.h"
#include "interrupt_and_copy_declarations.h"
#include "lock_id_and_cartridge_unlock.h"

static u32 OSi_ConsoleTypeCache = -1;

u32 OS_GetConsoleType(void) {
    u32 deviceType;
    u32 consoleType;

    if (OSi_ConsoleTypeCache == -1) {
        deviceType = OSi_GetDeviceType();
        if (IsRunOnEmulator() != 0) {
            consoleType = deviceType | 0x10000000;
        } else if (OSi_IsRunOnDebugger() != 0) {
            consoleType = deviceType | 0x40000000;
        } else if ((deviceType & 0x1000000) != 0) {
            consoleType = deviceType | 0x20000000;
        } else {
            consoleType = deviceType | 0x80000000;
        }
        OSi_ConsoleTypeCache = consoleType | SYSTEM_WORK_PTR->mMmemCheckerSub;
    }
    return OSi_ConsoleTypeCache;
}

// Repeats, each pass between OS_DisableInterrupts and OS_RestoreInterrupts, until UnlockCartridge has been called
// (it is when TryLockCartridge returns 0). The result has bit 24 set when two words at fixed addresses are
// 0x544e494e and 0x4f444e45, else bit 25.
u32 OSi_GetDeviceType(void) {
    u32 deviceType;
    s32 isDone;
    u16 cartLockId;
    s32 lockResult;
    u32 savedInterrupts;

    isDone = 0;
    cartLockId = OS_GetLockID();
    deviceType = 0;
    do {
        lockResult = -1;
        savedInterrupts = OS_DisableInterrupts();
        if ((OS_ReadOwnerOfLockWord(&SYSTEM_WORK_PTR->mLockCartridge) & 0x40) != 0 ||
            (lockResult = TryLockCartridge(cartLockId)) == 0) {
            if (*(u32 *) 0x8000000 == 0x544e494e && *(u32 *) 0x8000004 == 0x4f444e45) {
                deviceType = 0x1000000;
            } else {
                deviceType = 0x2000000;
            }
            if (lockResult == 0) {
                UnlockCartridge(cartLockId);
                isDone = 1;
            }
        }
        OS_RestoreInterrupts(savedInterrupts);
    } while (isDone == 0);
    return deviceType;
}

// 1 when a halfword is 1; which of two fixed addresses it is read from depends on whether another halfword is 0.
u32 OSi_IsRunOnDebugger(void) {
    u16 *address;

    if (*HW_CHECK_DEBUGGER_SW == 0) {
        address = HW_CHECK_DEBUGGER_BUF1;
    } else {
        address = HW_CHECK_DEBUGGER_BUF2;
    }
    return *address == 1;
}
