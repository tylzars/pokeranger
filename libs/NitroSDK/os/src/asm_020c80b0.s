    .text
    .arm


// Sets the IRQ- and FIQ-disable bits of the cpsr to r0 (bits 0xc0, as OS_DisableInterrupts_IrqAndFiq returned them)
//   and returns the old bits.
    .global OS_RestoreInterrupts_IrqAndFiq
    .type OS_RestoreInterrupts_IrqAndFiq, @function
OS_RestoreInterrupts_IrqAndFiq:
    // cpsr = (cpsr & ~0xc0) | r0
    mrs r1, cpsr
    bic r2, r1, #192
    orr r2, r2, r0
    msr cpsr_c, r2
    // return the old IRQ and FIQ bits
    and r0, r1, #192
    bx lr
    .size OS_RestoreInterrupts_IrqAndFiq, . - OS_RestoreInterrupts_IrqAndFiq
