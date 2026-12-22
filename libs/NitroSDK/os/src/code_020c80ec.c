#include "code_020c80ec.h"

u32 OS_DisableInterrupts(void);
void OS_Halt(void);

void OS_Terminate(void) {
    while (1) {
        OS_DisableInterrupts();
        OS_Halt();
    }
}
