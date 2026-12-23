#include "types.h"
#include "interrupt_callbacks_and_enable_mask.h"

#pragma explicit_zero_data on

u32 OSi_IrqThreadQueue = 0;
void (*OS_IRQTable[22])(void) = {
    NopOsIrq, NopOsIrq,    NopOsIrq,    OSi_IrqTimer0, OSi_IrqTimer1, OSi_IrqTimer2, OSi_IrqTimer3, NopOsIrq,
    IrqDma0,  OSi_IrqDma1, OSi_IrqDma2, OSi_IrqDma3,   NopOsIrq,      NopOsIrq,      NopOsIrq,      NopOsIrq,
    NopOsIrq, NopOsIrq,    NopOsIrq,    NopOsIrq,      NopOsIrq,      NopOsIrq,
};
