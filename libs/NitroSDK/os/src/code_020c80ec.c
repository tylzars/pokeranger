#include "code_020c80ec.h"
#include "callees_020ca000.h"

void OS_Halt(void);

void OS_Terminate(void) {
    while (1) {
        OS_DisableInterrupts();
        OS_Halt();
    }
}
