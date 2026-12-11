    .text
    .arm


// Disables IRQ and FIQ (sets cpsr bits 6 and 7) and returns the old bits (cpsr & 0xc0).
    .global OS_DisableInterrupts_IrqAndFiq
    .type OS_DisableInterrupts_IrqAndFiq, @function
OS_DisableInterrupts_IrqAndFiq:
    // cpsr |= 0xc0 (IRQ and FIQ disabled)
    mrs r0, cpsr
    orr r1, r0, #192
    msr cpsr_c, r1
    // return the old IRQ and FIQ bits
    and r0, r0, #192
    bx lr
    .size OS_DisableInterrupts_IrqAndFiq, . - OS_DisableInterrupts_IrqAndFiq
