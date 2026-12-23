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

    .thumb

// Writes a 2x2 scale matrix at r0: r1 and r2 on the diagonal, 0 elsewhere.
    .global SetScaleMatrix2x2
    .type SetScaleMatrix2x2, @function
SetScaleMatrix2x2:
    // first value; r0 moves on to the second
    stmia r0!, {r1}
    mov r1, #0
    // last value
    str r2, [r0, #8]
    mov r2, #0
    // the two zeros between them
    stmia r0!, {r1, r2}
    bx lr
    .size SetScaleMatrix2x2, . - SetScaleMatrix2x2
