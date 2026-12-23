    .text
    .arm
    .extern gDebugExceptionVector
    .extern gUserExceptionHandler
    .extern OSi_UserExceptionHandlerArg
    .extern OSi_ExContext

// Returns the data TCM base address: the CP15 data TCM region register (c9, c1, 0) with its low 12 bits (size and
//   flags) cleared.
    .global OS_GetDTCMAddress
    .type OS_GetDTCMAddress, @function
OS_GetDTCMAddress:
    // r0 = CP15 c9, c1, 0: data TCM base and size
    mrc p15, 0, r0, c9, c1, 0
    // keep the base (bits 12..31)
    ldr r1, OS_GetDTCMAddress_base_mask
    and r0, r0, r1
    bx lr
OS_GetDTCMAddress_base_mask:
    // the base address bits of the region register
    .word 0xfffff000
    .size OS_GetDTCMAddress, . - OS_GetDTCMAddress

// Turns the protection unit on: sets bit 0 of the CP15 control register (c1, c0, 0).
    .global OS_EnableProtectionUnit
    .type OS_EnableProtectionUnit, @function
OS_EnableProtectionUnit:
    // read the control register, set bit 0 (protection unit on), write it back
    mrc p15, 0, r0, c1, c0, 0
    orr r0, r0, #1
    mcr p15, 0, r0, c1, c0, 0
    bx lr
    .size OS_EnableProtectionUnit, . - OS_EnableProtectionUnit

// Turns the protection unit off: clears bit 0 of the CP15 control register (c1, c0, 0).
    .global OS_DisableProtectionUnit
    .type OS_DisableProtectionUnit, @function
OS_DisableProtectionUnit:
    // read the control register, clear bit 0 (protection unit off), write it back
    mrc p15, 0, r0, c1, c0, 0
    bic r0, r0, #1
    mcr p15, 0, r0, c1, c0, 0
    bx lr
    .size OS_DisableProtectionUnit, . - OS_DisableProtectionUnit

// Sets protection region 1 (base, size and enable bit in r0) through CP15 c6, c1, 0.
    .global OS_SetProtectionRegion1
    .type OS_SetProtectionRegion1, @function
OS_SetProtectionRegion1:
    // CP15 c6, c1, 0: the protection region 1 register
    mcr p15, 0, r0, c6, c1, 0
    bx lr
    .size OS_SetProtectionRegion1, . - OS_SetProtectionRegion1

// Sets protection region 2 (base, size and enable bit in r0) through CP15 c6, c2, 0.
    .global OS_SetProtectionRegion2
    .type OS_SetProtectionRegion2, @function
OS_SetProtectionRegion2:
    // CP15 c6, c2, 0: the protection region 2 register
    mcr p15, 0, r0, c6, c2, 0
    bx lr
    .size OS_SetProtectionRegion2, . - OS_SetProtectionRegion2

// Exception handler (InitException stores its address in a word of main RAM): calls the handler in
// gDebugExceptionVector first when one is set, saves r0-r3, sp and lr just below the start of main RAM and runs on that
// stack, calls OSi_GetAndDisplayContext (save the context, call the user callback) when in abort or undefined mode,
// then stops in an endless loop.
    .global OSi_ExceptionHandler
    .type OSi_ExceptionHandler, @function
OSi_ExceptionHandler:
    // a handler in gDebugExceptionVector: call it first (lr = the next instruction)
    ldr ip, OSi_ExceptionHandler_first_handler
    ldr ip, [ip]
    cmp ip, #0
    movne lr, pc
    bxne ip
    // push r0-r3, sp and lr below the start of main RAM; ip = that block
    ldr ip, OSi_ExceptionHandler_save_area_top
    stmdb ip!, {r0, r1, r2, r3, sp, lr}
    // r0 = bit 0 of sp on entry to the handler (passed on to the context save)
    and r0, sp, #1
    // run on the new block as the stack
    mov sp, ip
    // r1 = the processor mode (cpsr bits 0..4)
    mrs r1, cpsr
    and r1, r1, #31
    // 0x17: abort mode: save the context and call the user callback
    teq r1, #23
    bne OSi_ExceptionHandler_check_undefined
    bl OSi_GetAndDisplayContext
    b OSi_ExceptionHandler_stop
OSi_ExceptionHandler_check_undefined:
    // 0x1b: undefined instruction mode: the same
    teq r1, #27
    bne OSi_ExceptionHandler_stop
    bl OSi_GetAndDisplayContext
OSi_ExceptionHandler_stop:
    // no handler in gDebugExceptionVector: loop here forever
    ldr ip, OSi_ExceptionHandler_first_handler
    ldr ip, [ip]
    cmp ip, #0
OSi_ExceptionHandler_hang_without_handler:
    beq OSi_ExceptionHandler_hang_without_handler
OSi_ExceptionHandler_hang_with_handler:
    // a handler: loop here forever (mov r0, r0 is a no-op)
    mov r0, r0
    b OSi_ExceptionHandler_hang_with_handler
    // never reached: restore r0-r3, sp and lr and return
    ldmfd sp!, {r0, r1, r2, r3, ip, lr}
    mov sp, ip
    bx lr
OSi_ExceptionHandler_first_handler:
    // the handler called before anything else (0: none)
    .word gDebugExceptionVector
OSi_ExceptionHandler_save_area_top:
    // the saved registers go just below this address
    .word 0x02000000
    .size OSi_ExceptionHandler, . - OSi_ExceptionHandler

// Calls OSi_SetExContext with r0 unchanged, then OSi_DisplayExContext.
    .global OSi_GetAndDisplayContext
    .type OSi_GetAndDisplayContext, @function
OSi_GetAndDisplayContext:
    // save only the return address
    stmfd sp!, {lr}
    // the two calls, the first with r0 as it came in
    bl OSi_SetExContext
    bl OSi_DisplayExContext
    // restore it and return
    ldmfd sp!, {lr}
    bx lr
    .size OSi_GetAndDisplayContext, . - OSi_GetAndDisplayContext

// Saves the interrupted program's registers into the exception context at OSi_ExContext, from the block
// OSi_ExceptionHandler pushed (ip = that block: r0-r3, sp, lr) and the four words at sp on entry to the handler; r0 =
// bit 0 of that sp.
    .global OSi_SetExContext
    .type OSi_SetExContext, @function
OSi_SetExContext:
    // r1 = the context; store the cpsr now and r0 (bit 0 of sp on entry to the handler)
    ldr r1, OSi_SetExContext_context
    mrs r2, cpsr
    str r2, [r1, #116]
    str r0, [r1, #108]
    // r0-r3 from the pushed block into the context
    ldr r0, [ip]
    str r0, [r1, #4]
    ldr r0, [ip, #4]
    str r0, [r1, #8]
    ldr r0, [ip, #8]
    str r0, [r1, #12]
    ldr r0, [ip, #12]
    str r0, [r1, #16]
    // r2 = sp on entry to the handler, from the block, bit 0 cleared
    ldr r2, [ip, #16]
    bic r2, r2, #1
    // r4-r11 (still untouched) into the context
    add r0, r1, #20
    stmia r0, {r4, r5, r6, r7, r8, r9, sl, fp}
    // store the block address
    str ip, [r1, #112]
    // the four words at that sp: the first stored as it is, then the interrupted cpsr (kept in r3), r12 and pc
    ldr r0, [r2]
    str r0, [r1, #100]
    ldr r3, [r2, #4]
    str r3, [r1]
    ldr r0, [r2, #8]
    str r0, [r1, #52]
    ldr r0, [r2, #12]
    str r0, [r1, #64]
    // switch to the interrupted mode (IRQ off: |0x80, ARM state: &~0x20), keeping the cpsr now in r0
    mrs r0, cpsr
    orr r3, r3, #128
    bic r3, r3, #32
    msr cpsr_fsxc, r3
    // that mode's sp, lr and spsr into the context
    str sp, [r1, #56]
    str lr, [r1, #60]
    mrs r2, spsr
    str r2, [r1, #124]
    // back to the exception mode
    msr cpsr_fsxc, r0
    bx lr
OSi_SetExContext_context:
    // the exception context
    .word OSi_ExContext
    .size OSi_SetExContext, . - OSi_SetExContext

// Calls the user exception callback (gUserExceptionHandler) with the context OSi_ExContext and the argument
//   OSi_UserExceptionHandlerArg, in system mode with IRQ off on the current stack, with the protection unit turned on around the
//   call; returns at once when no callback is set.
    .global OSi_DisplayExContext
    .type OSi_DisplayExContext, @function
OSi_DisplayExContext:
    stmfd sp!, {lr}
    sub sp, sp, #4
    // no callback (0): return
    ldr r0, OSi_DisplayExContext_callback
    ldr r0, [r0]
    cmp r0, #0
    addeq sp, sp, #4
    ldmeqfd sp!, {lr}
    bxeq lr
    // switch to system mode with IRQ off (cpsr = 0x9f) and keep the same stack
    mov r0, sp
    ldr r1, OSi_DisplayExContext_system_mode_irq_off
    msr cpsr_fsxc, r1
    mov sp, r0
    // protection unit on
    bl OS_EnableProtectionUnit
    // callback(context, argument)
    ldr r1, OSi_DisplayExContext_argument
    ldr r0, OSi_DisplayExContext_callback
    ldr r1, [r1]
    ldr r2, [r0]
    ldr r0, OSi_DisplayExContext_context
    blx r2
    // protection unit off
    bl OS_DisableProtectionUnit
    add sp, sp, #4
    ldmfd sp!, {lr}
    bx lr
OSi_DisplayExContext_callback:
    // the user exception callback (0: none)
    .word gUserExceptionHandler
OSi_DisplayExContext_system_mode_irq_off:
    // cpsr: system mode (0x1f), IRQ disabled (0x80)
    .word 0x0000009f
OSi_DisplayExContext_argument:
    // the callback's second argument
    .word OSi_UserExceptionHandlerArg
OSi_DisplayExContext_context:
    // the exception context, the callback's first argument
    .word OSi_ExContext
    .size OSi_DisplayExContext, . - OSi_DisplayExContext
