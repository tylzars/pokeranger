#include "code_020c615c.h"
#include "code_020c6258.h"
#include "interrupt_control_4.h"

void OS_Halt(void);
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

Unk020f699cB func_020c6170(Unk020f699cB a) {
    u32 e;
    Unk020f699cB b;

    e = OS_DisableInterrupts();
    b = data_020f699c.mUnk_10;
    data_020f699c.mUnk_10 = a;
    OS_RestoreInterrupts(e);
    return b;
}

void func_020c615c(void) {
    OS_EnableInterrupts();
    for (;;) {
        OS_Halt();
    }
}
