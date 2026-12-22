    .text
    .arm

// 64-bit multiply: r1:r0 = low 64 bits of (r1:r0) * (r3:r2).
    .global _ll_mul
    .type _ll_mul, @function
    .global _ull_mul
    .type _ull_mul, @function
_ll_mul:
_ull_mul:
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
    .size _ll_mul, . - _ll_mul
