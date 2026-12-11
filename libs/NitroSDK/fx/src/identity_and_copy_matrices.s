    .text
    .arm

// Writes the 2x2 identity matrix at r0 (0x1000 is 1.0).
    .global MTX_Identity22_
    .type MTX_Identity22_, @function
MTX_Identity22_:
    // r1, r3 = 0; r2 = 1.0
    mov r1, #0
    mov r2, #4096
    mov r3, #0
    // row 0: 1, 0
    stmia r0!, {r2, r3}
    // row 1: 0, 1
    stmia r0!, {r1, r2}
    bx lr
    .size MTX_Identity22_, . - MTX_Identity22_
