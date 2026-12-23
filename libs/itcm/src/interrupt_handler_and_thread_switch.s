    .text
    .extern CP_SaveContext
    .extern CPi_RestoreContext
    .extern gThreadSystem
    .extern OSi_IrqThreadQueue
    .extern OS_IRQTable
    .arm

// Interrupt handler: acknowledges the lowest-numbered enabled pending interrupt and jumps to its table entry, which
//   returns into WakeAndSwitchThreads.
    .global OS_IrqHandler
    .type OS_IrqHandler, @function
OS_IrqHandler:
    // keep the return address
    stmfd sp!, {lr}
    // ip = 0x04000210; return when the master enable at 0x04000208 is 0
    mov ip, #67108864
    add ip, ip, #528
    ldr r1, [ip, #-8]
    cmp r1, #0
    ldmeqfd sp!, {pc}
    // r1 = enabled interrupts (0x04000210) & pending ones (0x04000214); return when none
    ldmia ip, {r1, r2}
    ands r1, r1, r2
    ldmeqfd sp!, {pc}
    // take bits off from the top until none is left, so r0 ends as the leading zeros of the lowest one
    mov r3, #-2147483648
OS_IrqHandler_next_bit:
    clz r0, r1
    bics r1, r1, r3, lsr r0
    bne OS_IrqHandler_next_bit
    // acknowledge that interrupt: write its bit to 0x04000214
    mov r1, r3, lsr r0
    str r1, [ip, #4]
    // r0 = bit number; jump to that table entry with lr = WakeAndSwitchThreads
    rsbs r0, r0, #31
    ldr r1, OS_IrqHandler_handler_table
    ldr r0, [r1, r0, lsl #2]
    ldr lr, OS_IrqHandler_return_to
    bx r0
OS_IrqHandler_handler_table:
    .word OS_IRQTable
OS_IrqHandler_return_to:
    .word WakeAndSwitchThreads
    .size OS_IrqHandler, . - OS_IrqHandler

// Runs after an interrupt handler returns: marks the list entries waiting on the raised flags, then, when a
//   reschedule is asked for, saves the interrupted context and resumes the first ready list entry.
    .global WakeAndSwitchThreads
    .type WakeAndSwitchThreads, @function
WakeAndSwitchThreads:
    // r3 = the flag halfword at OSi_IrqThreadQueue; none set: go to the reschedule test
    ldr ip, WakeAndSwitchThreads_flags
    ldrh r3, [ip]
    mov r0, #0
    cmp r3, #0
    beq WakeAndSwitchThreads_reschedule
    // clear the flags, set the reschedule halfword at gThreadSystem, ip = list head (+0xc)
    strh r0, [ip]
    ldr ip, WakeAndSwitchThreads_list
    mov r1, #1
    strh r1, [ip]
    ldr ip, [ip, #12]
    mov r2, #1
WakeAndSwitchThreads_next_waiter:
    // each entry whose bit number (+0x6c) is set in the flags gets state (+0x64) 1; +0x68 is the next one
    cmp ip, #0
    beq WakeAndSwitchThreads_reschedule
    ldr r0, [ip, #108]
    tst r3, r1, lsl r0
    strne r2, [ip, #100]
    ldr ip, [ip, #104]
    b WakeAndSwitchThreads_next_waiter
WakeAndSwitchThreads_reschedule:
    // return through the saved address unless a reschedule is asked for
    ldr ip, WakeAndSwitchThreads_list
    ldrh r1, [ip]
    cmp r1, #0
    ldreq pc, [sp], #4
    // clear the request
    mov r1, #0
    strh r1, [ip]
    // IRQ mode with IRQ and FIQ disabled (0xd2)
    mov r3, #210
    msr cpsr_c, r3
    // find the first entry of the list whose state is 1
    add r2, ip, #12
    ldr r1, [r2]
WakeAndSwitchThreads_find_ready:
    cmp r1, #0
    ldrneh r0, [r1, #100]
    cmpne r0, #1
    ldrne r1, [r1, #104]
    bne WakeAndSwitchThreads_find_ready
    cmp r1, #0
    bne WakeAndSwitchThreads_switch
WakeAndSwitchThreads_leave:
    // nothing to switch to: IRQ mode with IRQ disabled (0x92), return
    mov r3, #146
    msr cpsr_c, r3
    ldr pc, [sp], #4
WakeAndSwitchThreads_switch:
    // r0 = the current entry (+0x8); the same one: leave
    ldr r0, [ip, #8]
    cmp r1, r0
    beq WakeAndSwitchThreads_leave
    // call the switch callback (+0x10) with r0 = old and r1 = new entry, when one is set
    ldr r3, [ip, #16]
    cmp r3, #0
    beq WakeAndSwitchThreads_save_context
    stmfd sp!, {r0, r1, ip}
    mov lr, pc
    bx r3
    ldmfd sp!, {r0, r1, ip}
WakeAndSwitchThreads_save_context:
    // the new entry is current; word 0 of the old context gets the saved status register
    str r1, [ip, #8]
    mrs r2, spsr
    str r2, [r0, #0]!
    // save the coprocessor state at +0x48 of the old context
    stmfd sp!, {r0, r1}
    add r0, r0, #0
    add r0, r0, #72
    ldr r1, WakeAndSwitchThreads_save_coprocessor
    blx r1
    ldmfd sp!, {r0, r1}
    // the interrupted r0 and r1, off the IRQ stack, to +0x4 and +0x8
    ldmib sp!, {r2, r3}
    stmib r0!, {r2, r3}
    // the interrupted r2, r3, ip and return address; store r2-ip and the user sp and lr
    ldmib sp!, {r2, r3, ip, lr}
    stmib r0!, {r2, r3, r4, r5, r6, r7, r8, r9, sl, fp, ip, sp, lr}^
    // then the return address
    stmib r0!, {lr}
    // supervisor mode (0xd3): store its sp
    mov r3, #211
    msr cpsr_c, r3
    stmib r0!, {sp}
    // restore the coprocessor state from +0x48 of the new context
    stmfd sp!, {r1}
    add r0, r1, #0
    add r0, r0, #72
    ldr r1, WakeAndSwitchThreads_restore_coprocessor
    blx r1
    ldmfd sp!, {r1}
    // the new supervisor sp (+0x44)
    ldr sp, [r1, #68]
    // back to IRQ mode (0xd2)
    mov r3, #210
    msr cpsr_c, r3
    // the new saved status register, return address (+0x40) and user registers r0-lr
    ldr r2, [r1, #0]!
    msr spsr_fc, r2
    ldr lr, [r1, #64]
    ldmib r1!, {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, sl, fp, ip, sp, lr}^
    // no operation after the user register load
    mov r0, r0
    // write r0-r3, ip and the return address over the IRQ stack frame, then return
    stmda sp!, {r0, r1, r2, r3, ip, lr}
    ldmfd sp!, {pc}
WakeAndSwitchThreads_flags:
    .word OSi_IrqThreadQueue
WakeAndSwitchThreads_list:
    .word gThreadSystem
WakeAndSwitchThreads_save_coprocessor:
    .word CP_SaveContext
WakeAndSwitchThreads_restore_coprocessor:
    .word CPi_RestoreContext
    .size WakeAndSwitchThreads, . - WakeAndSwitchThreads
