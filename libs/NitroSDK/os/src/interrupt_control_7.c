#include "interrupt_control_7.h"

void OSi_IrqCallback(int index);

void OSi_IrqTimer3(void) {
    OSi_IrqCallback(7);
}
