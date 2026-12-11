    .text
    .arm


// Enables IRQ (clears cpsr bit 7) and returns the old IRQ-disable bit (0x80 or 0).
    .global OS_EnableInterrupts
    .type OS_EnableInterrupts, @function
OS_EnableInterrupts:
    // cpsr &= ~0x80 (IRQ enabled)
    mrs r0, cpsr
    bic r1, r0, #128
    msr cpsr_c, r1
    // return the old IRQ bit
    and r0, r0, #128
    bx lr
    .size OS_EnableInterrupts, . - OS_EnableInterrupts
// Disables IRQ (sets cpsr bit 7) and returns the old IRQ-disable bit (0x80 or 0).
    .global OS_DisableInterrupts
    .type OS_DisableInterrupts, @function
OS_DisableInterrupts:
    // cpsr |= 0x80 (IRQ disabled)
    mrs r0, cpsr
    orr r1, r0, #128
    msr cpsr_c, r1
    // return the old IRQ bit
    and r0, r0, #128
    bx lr
    .size OS_DisableInterrupts, . - OS_DisableInterrupts
