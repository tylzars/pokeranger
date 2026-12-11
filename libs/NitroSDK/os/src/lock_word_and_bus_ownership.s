    .text
    .extern func_020c5ea4
    .arm

// Jumps to func_020c5ea4 with r0 unchanged; that routine returns to this one's caller.
    .global OS_UnLockCartridge
    .type OS_UnLockCartridge, @function
OS_UnLockCartridge:
    // r1 = the routine's address, then go there
    ldr r1, OS_UnLockCartridge_target
    bx r1
OS_UnLockCartridge_target:
    // the routine jumped to
    .word func_020c5ea4
    .size OS_UnLockCartridge, . - OS_UnLockCartridge
