#include "code_020c615c.h"
#include "code_020c6258.h"
#include "interrupt_control_4.h"
#include "callees_020ca000.h"

void OS_Halt(void);

SwitchThreadCallback SetSwitchThreadCallback(SwitchThreadCallback a) {
    u32 e;
    SwitchThreadCallback b;

    e = OS_DisableInterrupts();
    b = gThreadSystem.mSwitchCallback;
    gThreadSystem.mSwitchCallback = a;
    OS_RestoreInterrupts(e);
    return b;
}

void OSi_IdleThreadProc(void *arg) {
    OS_EnableInterrupts();
    for (;;) {
        OS_Halt();
    }
}
