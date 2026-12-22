#include "types.h"
#include "code_020c5a8c.h"
#include "code_020c5a9c.h"
#include "code_020c5b48.h"
#include "interrupt_control.h"
#include "interrupt_control_5.h"
#include "interrupt_control_7.h"

#pragma explicit_zero_data on

u32 data_027c0000 = 0;
void (*data_027c0004[22])(void) = {
    func_020c5b48, func_020c5b48, func_020c5b48, OSi_IrqTimer0, OSi_IrqTimer1, OSi_IrqTimer2,
    OSi_IrqTimer3, func_020c5b48, func_020c5a9c, OSi_IrqDma1,   OSi_IrqDma2,   OSi_IrqDma3,
    func_020c5b48, func_020c5b48, func_020c5b48, func_020c5b48, func_020c5b48, func_020c5b48,
    func_020c5b48, func_020c5b48, func_020c5b48, func_020c5b48,
};
