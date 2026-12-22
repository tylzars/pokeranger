#include "code_020c5a9c.h"
#include "interrupt_control_4.h"

void IrqDma0(void) {
    OSi_IrqCallback(0);
}
