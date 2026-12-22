    .text
    .arm

// 64-bit multiply: r1:r0 = low 64 bits of (r1:r0) * (r3:r2).
    .global func_020d8bb4
    .type func_020d8bb4, @function
func_020d8bb4:
    stmfd sp!, {r4, r5, lr}
    // low words: the full 64-bit product, low half in r5, high half in r4
    umull r5, r4, r0, r2
    // add the two cross products to the high half
    mla r4, r0, r3, r4
    mla r4, r2, r1, r4
    // return the result in r1:r0
    mov r1, r4
    mov r0, r5
    ldmfd sp!, {r4, r5, lr}
    bx lr
    .size func_020d8bb4, . - func_020d8bb4
