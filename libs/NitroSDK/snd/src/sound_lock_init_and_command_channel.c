#include "sound_lock_init_and_command_channel.h"
#include "sound_command_alarm_and_bank_data.h"
#include "reentrant_thread_mutex.h"

static u32 sSndInitialized;
#include "reentrant_thread_mutex.h"
#include "blocking_message_queue.h"
#include "arm_fifo_messaging.h"
#include "interrupt_and_copy_declarations.h"
#include "processor_interrupt_flags_and_halt.h"

OSMutex sSndMutex;

// Counts the records that were sent and not yet taken back.
s32 SND_CountWaitingCommand(void) {
    s32 free;

    free = CountFreeCommand();
    return 0x100 - free - CountReservedCommand();
}

// Runs the alarm handler for data with interrupts off.
void PxiFifoCallback(u32 tag, u32 data) {
    u32 enabled;

    enabled = OS_DisableInterrupts();
    SNDi_CallAlarmHandler(data);
    OS_RestoreInterrupts(enabled);
}

// Sets the sound FIFO callback and, when the command channel is available, waits until the other side is ready.
void InitPXI(void) {
    PXI_SetFifoRecvCallback(7, PxiFifoCallback);
    if (IsCommandAvailable() == 0) {
        return;
    }
    if (PXI_IsCallbackReady(7, 1) != 0) {
        return;
    }
    do {
        OS_SpinWait(0x64);
    } while (PXI_IsCallbackReady(7, 1) == 0);
}

// Sends the request-command-processing message until the FIFO takes it.
void RequestCommandProc(void) {
    while (PXI_SendWordByFifo(7, 0, 0) < 0) {
    }
}

SNDCommand *AllocCommand(void) {
    u32 enabled = OS_DisableInterrupts();
    SNDCommand *command = sFreeList;
    SNDCommand *next;

    if (command == 0) {
        OS_RestoreInterrupts(enabled);
        return 0;
    }
    next = command->mNext;
    sFreeList = next;
    if (next == 0) {
        sFreeListEnd = 0;
    }
    OS_RestoreInterrupts(enabled);
    return command;
}

// Returns 1 unless the port at 0x04fff200 does not answer.
BOOL IsCommandAvailable(void) {
    u32 enabled;
    u32 value;

    if (IsRunOnEmulator() == 0) {
        return TRUE;
    }
    enabled = OS_DisableInterrupts();
    reg_EMU_PORT = 0x10;
    value = reg_EMU_PORT;
    OS_RestoreInterrupts(enabled);
    return value != 0;
}

void SND_Init(void) {
    if (sSndInitialized != 0) {
        return;
    }
    sSndInitialized = 1;
    InitMutex(&sSndMutex);
    SND_CommandInit();
    SND_AlarmInit();
}

void LockSoundMutex(void) {
    LockMutex(&sSndMutex);
}

void UnlockSoundMutex(void) {
    UnlockMutex(&sSndMutex);
}
