#include "code_020c5a8c.h"
#include "interrupt_control_4.h"

void OSi_IrqDma1(void) {
    OSi_IrqCallback(1);
}
