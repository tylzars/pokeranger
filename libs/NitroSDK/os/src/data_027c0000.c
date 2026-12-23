#include "types.h"
#include "code_020c5a8c.h"
#include "code_020c5a9c.h"
#include "code_020c5b48.h"
#include "interrupt_control.h"
#include "interrupt_control_5.h"
#include "interrupt_control_7.h"

#pragma explicit_zero_data on

u32 OSi_IrqThreadQueue = 0;
void (*OS_IRQTable[22])(void) = {
    NopOsIrq, NopOsIrq,    NopOsIrq,    OSi_IrqTimer0, OSi_IrqTimer1, OSi_IrqTimer2, OSi_IrqTimer3, NopOsIrq,
    IrqDma0,  OSi_IrqDma1, OSi_IrqDma2, OSi_IrqDma3,   NopOsIrq,      NopOsIrq,      NopOsIrq,      NopOsIrq,
    NopOsIrq, NopOsIrq,    NopOsIrq,    NopOsIrq,      NopOsIrq,      NopOsIrq,
};
