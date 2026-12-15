    .text
    .extern CompareDoublesEqualFlags
    .arm


// Double a < b: 1 or 0, 0 when unordered.
    .global _dls
    .type _dls, @function
_dls:
    // ip = 0x00200000: cmn ip, hi << 1 carries when the exponent is all ones (infinity or NaN)
    mov ip, #2097152
    // a's exponent all ones?
    cmn ip, r1, lsl #1
    bcs _dls_check_a_nan
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcs _dls_check_b_nan
_dls_compare:
    // a sign bit set in either high word: compare the other way round
    orrs ip, r3, r1
    bmi _dls_sign_set
    // compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    movcc r0, #1
    movcs r0, #0
    bx lr
_dls_sign_set:
    // +0 and -0: high words that are only sign bits and zero low words count as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #0
    bxeq lr
    // reversed: compare the high words, then the low words
    cmp r3, r1
    cmpeq r2, r0
    movcc r0, #1
    movcs r0, #0
    bx lr
_dls_check_a_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // a's mantissa low word set: a NaN, not infinity
    cmp r0, #0
    movhi r0, #0
    bxhi lr
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcc _dls_compare
_dls_check_b_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // b's mantissa low word set: a NaN, not infinity
    cmp r2, #0
    movhi r0, #0
    bxhi lr
    b _dls_compare
    .size _dls, . - _dls

// Double a <= b: 1 or 0, 0 when unordered.
    .global _dleq
    .type _dleq, @function
_dleq:
    // ip = 0x00200000: cmn ip, hi << 1 carries when the exponent is all ones (infinity or NaN)
    mov ip, #2097152
    // a's exponent all ones?
    cmn ip, r1, lsl #1
    bcs _dleq_check_a_nan
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcs _dleq_check_b_nan
_dleq_compare:
    // a sign bit set in either high word: compare the other way round
    orrs ip, r3, r1
    bmi _dleq_sign_set
    // compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    movls r0, #1
    movhi r0, #0
    bx lr
_dleq_sign_set:
    // +0 and -0: high words that are only sign bits and zero low words count as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #1
    bxeq lr
    // reversed: compare the high words, then the low words
    cmp r3, r1
    cmpeq r2, r0
    movls r0, #1
    movhi r0, #0
    bx lr
_dleq_check_a_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // a's mantissa low word set: a NaN, not infinity
    cmp r0, #0
    movhi r0, #0
    bxhi lr
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcc _dleq_compare
_dleq_check_b_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // b's mantissa low word set: a NaN, not infinity
    cmp r2, #0
    movhi r0, #0
    bxhi lr
    b _dleq_compare
    .size _dleq, . - _dleq
