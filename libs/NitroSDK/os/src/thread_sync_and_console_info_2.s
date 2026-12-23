    .text
    .arm
    .extern CP_SaveContext
    .extern CPi_RestoreContext

// Saves the current context into r0 and returns 0; when OS_LoadContext later loads it, execution comes back out of this
// function with r0 = 1. Layout: cpsr, r0-r14 (r0 stored as 1), the resume pc + 4, the supervisor sp, then what
// CP_SaveContext stores.
    .global OS_SaveContext
    .type OS_SaveContext, @function
OS_SaveContext:
    // pass the end of the context to CP_SaveContext (r0 kept)
    stmfd sp!, {r0, lr}
    add r0, r0, #72
    ldr r1, OS_SaveContext_save_cp_context
    blx r1
    ldmfd sp!, {r0, lr}
    // the first word = the cpsr now; r1 = the register block after it
    add r1, r0, #0
    mrs r2, cpsr
    str r2, [r1], #4
    // the supervisor sp word: switch to supervisor mode, IRQ and FIQ off (0xd3), read sp, switch back
    mov r0, #211
    msr cpsr_c, r0
    str sp, [r1, #64]
    msr cpsr_c, r2
    // r0-r14 into the register block, with r0 = 1: the value seen when the context is resumed
    mov r0, #1
    stmia r1, {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, sl, fp, ip, sp, lr}
    // the pc word = the address after the bx lr below; the load resumes 4 bytes earlier, at that bx lr
    add r0, pc, #8
    str r0, [r1, #60]
    // return 0 now
    mov r0, #0
    bx lr
OS_SaveContext_save_cp_context:
    // the function called on the end of the context
    .word CP_SaveContext
    .size OS_SaveContext, . - OS_SaveContext

// Loads a context saved by OS_SaveContext and resumes it (does not return): passes the end of the context to
// CPi_RestoreContext, then loads the cpsr, r0-r14 (user/system bank), the supervisor sp, and jumps to the saved pc
// minus 4.
    .global OS_LoadContext
    .type OS_LoadContext, @function
OS_LoadContext:
    // pass the end of the context to CPi_RestoreContext (r0 kept)
    stmfd sp!, {r0, lr}
    add r0, r0, #72
    ldr r1, OS_LoadContext_restore_cp_context
    blx r1
    ldmfd sp!, {r0, lr}
    // switch to supervisor mode with IRQ and FIQ off: mode bits = 0x13, plus 0xc0
    mrs r1, cpsr
    bic r1, r1, #31
    orr r1, r1, #211
    msr cpsr_c, r1
    // spsr = the saved cpsr; r0 = the register block after it
    ldr r1, [r0], #4
    msr spsr_fsxc, r1
    // supervisor sp = the word after r14; lr = the saved pc
    ldr sp, [r0, #64]
    ldr lr, [r0, #60]
    // r0-r14 of the user/system bank
    ldmia r0, {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, sl, fp, ip, sp, lr}^
    // no-op after the banked ldm
    mov r0, r0
    // resume at the saved pc - 4 with cpsr = spsr
    subs pc, lr, #4
OS_LoadContext_restore_cp_context:
    // the function called on the end of the context
    .word CPi_RestoreContext
    .size OS_LoadContext, . - OS_LoadContext
