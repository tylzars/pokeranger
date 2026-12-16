#include "code_020c80ec.h"

u32 OS_DisableInterrupts(void);
void OS_Halt(void);

void func_020c80ec(void) {
    while (1) {
        OS_DisableInterrupts();
        OS_Halt();
    }
}
