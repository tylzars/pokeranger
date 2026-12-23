#include "terminate_by_endless_halt.h"
#include "interrupt_and_copy_declarations.h"
#include "processor_interrupt_flags_and_halt.h"

void OS_Terminate(void) {
    while (1) {
        OS_DisableInterrupts();
        OS_Halt();
    }
}
