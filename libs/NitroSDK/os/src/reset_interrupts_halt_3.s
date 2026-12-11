    .text
    .arm

// Sets the IRQ-disable bit of the cpsr to r0 (0x80 or 0, as OS_DisableInterrupts returned it) and returns the old bit.
    .global OS_RestoreInterrupts
    .type OS_RestoreInterrupts, @function
OS_RestoreInterrupts:
    // cpsr = (cpsr & ~0x80) | r0
    mrs r1, cpsr
    bic r2, r1, #128
    orr r2, r2, r0
    msr cpsr_c, r2
    // return the old IRQ bit
    and r0, r1, #128
    bx lr
    .size OS_RestoreInterrupts, . - OS_RestoreInterrupts
