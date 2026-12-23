#include "code_020c615c.h"
#include "code_020c6258.h"
#include "interrupt_control_4.h"
#include "callees_020ca000.h"

void OS_Halt(void);

SwitchThreadCallback SetSwitchThreadCallback(SwitchThreadCallback callback) {
    u32 enabled;
    SwitchThreadCallback prevCallback;

    enabled = OS_DisableInterrupts();
    prevCallback = gThreadSystem.mSwitchCallback;
    gThreadSystem.mSwitchCallback = callback;
    OS_RestoreInterrupts(enabled);
    return prevCallback;
}

void OSi_IdleThreadProc(void *arg) {
    OS_EnableInterrupts();
    for (;;) {
        OS_Halt();
    }
}
