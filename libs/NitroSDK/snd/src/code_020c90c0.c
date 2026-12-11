#include "code_020c90c0.h"

s32 func_020c92dc(void);
s32 func_020c929c(void);
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void SNDi_CallAlarmHandler(int alarmNo);
void OS_SpinWait(u32 a);
void PXI_SetFifoRecvCallback(s32 fifotag, void (*callback)(u32 fifotag, u32 callback));
s32 PXI_IsCallbackReady(s32 fifotag, s32 proc);
s32 PXI_SendWordByFifo(s32 fifotag, u32 data, s32 err);
extern SNDCommand *sFreeListEnd;
extern SNDCommand *sFreeList;
u32 func_020c6ad0(void);
extern u32 sSndInitialized;
void SND_CommandInit(void);
void func_020c6f30(OSMutex *mutex);
extern OSMutex sSndMutex;
void SND_AlarmInit(void);

// Counts the records that were sent and not yet taken back.
s32 SND_CountWaitingCommand(void) {
    s32 free;

    free = func_020c92dc();
    return 0x100 - free - func_020c929c();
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
    u32 s = OS_DisableInterrupts();
    SNDCommand *c = sFreeList;
    SNDCommand *n;

    if (c == 0) {
        OS_RestoreInterrupts(s);
        return 0;
    }
    n = c->mNext;
    sFreeList = n;
    if (n == 0) {
        sFreeListEnd = 0;
    }
    OS_RestoreInterrupts(s);
    return c;
}

// Returns 1 unless the port at 0x04fff200 does not answer.
u32 IsCommandAvailable(void) {
    u32 enabled;
    u32 value;

    if (func_020c6ad0() == 0) {
        return 1;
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
    func_020c6f30(&sSndMutex);
    SND_CommandInit();
    SND_AlarmInit();
}
