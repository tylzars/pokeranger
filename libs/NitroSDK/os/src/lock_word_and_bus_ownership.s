    .text
    .extern UnlockCartridge
    .arm

// Jumps to UnlockCartridge with r0 unchanged; that routine returns to this one's caller.
    .global OS_UnLockCartridge
    .type OS_UnLockCartridge, @function
OS_UnLockCartridge:
    // r1 = the routine's address, then go there
    ldr r1, OS_UnLockCartridge_target
    bx r1
OS_UnLockCartridge_target:
    // the routine jumped to
    .word UnlockCartridge
    .size OS_UnLockCartridge, . - OS_UnLockCartridge
