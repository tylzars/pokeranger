    .text
    .extern CompareDoublesOrderedFlags
    .arm


// Double a > b: 1 or 0, 0 when unordered.
    .global _dgr
    .type _dgr, @function
_dgr:
    // ip = 0x00200000: cmn ip, hi << 1 carries when the exponent is all ones (infinity or NaN)
    mov ip, #2097152
    // a's exponent all ones?
    cmn ip, r1, lsl #1
    bcs _dgr_check_a_nan
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcs _dgr_check_b_nan
_dgr_compare:
    // a sign bit set in either high word: compare the other way round
    orrs ip, r3, r1
    bmi _dgr_sign_set
    // compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    movhi r0, #1
    movls r0, #0
    bx lr
_dgr_sign_set:
    // +0 and -0: high words that are only sign bits and zero low words count as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #0
    bxeq lr
    // reversed: compare the high words, then the low words
    cmp r3, r1
    cmpeq r2, r0
    movhi r0, #1
    movls r0, #0
    bx lr
_dgr_check_a_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // a's mantissa low word set: a NaN, not infinity
    cmp r0, #0
    movhi r0, #0
    bxhi lr
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcc _dgr_compare
_dgr_check_b_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // b's mantissa low word set: a NaN, not infinity
    cmp r2, #0
    movhi r0, #0
    bxhi lr
    b _dgr_compare
    .size _dgr, . - _dgr

// Double a >= b: 1 or 0, 0 when unordered.
    .global _dgeq
    .type _dgeq, @function
_dgeq:
    // ip = 0x00200000: cmn ip, hi << 1 carries when the exponent is all ones (infinity or NaN)
    mov ip, #2097152
    // a's exponent all ones?
    cmn ip, r1, lsl #1
    bcs _dgeq_check_a_nan
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcs _dgeq_check_b_nan
_dgeq_compare:
    // a sign bit set in either high word: compare the other way round
    orrs ip, r3, r1
    bmi _dgeq_sign_set
    // compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    movcs r0, #1
    movcc r0, #0
    bx lr
_dgeq_sign_set:
    // +0 and -0: high words that are only sign bits and zero low words count as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #1
    bxeq lr
    // reversed: compare the high words, then the low words
    cmp r3, r1
    cmpeq r2, r0
    movcs r0, #1
    movcc r0, #0
    bx lr
_dgeq_check_a_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // a's mantissa low word set: a NaN, not infinity
    cmp r0, #0
    movhi r0, #0
    bxhi lr
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcc _dgeq_compare
_dgeq_check_b_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // b's mantissa low word set: a NaN, not infinity
    cmp r2, #0
    movhi r0, #0
    bxhi lr
    b _dgeq_compare
    .size _dgeq, . - _dgeq
