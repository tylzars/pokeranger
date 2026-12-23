#include "terminate_by_endless_halt.h"
#include "interrupt_and_copy_declarations.h"

void OS_Halt(void);

void OS_Terminate(void) {
    while (1) {
        OS_DisableInterrupts();
        OS_Halt();
    }
}
