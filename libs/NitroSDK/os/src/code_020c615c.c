#include "code_020c615c.h"
#include "code_020c6258.h"
#include "interrupt_control_4.h"

void OS_Halt(void);
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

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
