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

// Returns the processor mode: cpsr bits 0..4 (0x10 user, 0x12 IRQ, 0x13 supervisor, 0x17 abort, 0x1b undefined, 0x1f
//   system).
    .global OS_GetProcMode
    .type OS_GetProcMode, @function
OS_GetProcMode:
    // r0 = cpsr & 0x1f
    mrs r0, cpsr
    and r0, r0, #31
    bx lr
    .size OS_GetProcMode, . - OS_GetProcMode

// Halts the CPU until an interrupt arrives (CP15 c7, c0, 4: wait for interrupt).
    .global OS_Halt
    .type OS_Halt, @function
OS_Halt:
    // CP15 c7, c0, 4: wait for interrupt (the value written is ignored)
    mov r0, #0
    mcr p15, 0, r0, c7, c0, 4
    bx lr
    .size OS_Halt, . - OS_Halt

// Waits r0 / 4 + 1 turns of an empty loop.
    .global OS_SpinWait
    .type OS_SpinWait, @function
OS_SpinWait:
OS_SpinWait_loop:
    // count down by 4 until the subtraction borrows
    subs r0, r0, #4
    bcs OS_SpinWait_loop
    bx lr
    .size OS_SpinWait, . - OS_SpinWait
