    .text
    .arm


// Double a != b: 1 when unordered or different, 0 when equal.
    .global _dneq
    .type _dneq, @function
_dneq:
    // ip = 0x00200000: cmn ip, hi << 1 carries when the exponent is all ones (infinity or NaN)
    mov ip, #2097152
    // a's exponent all ones?
    cmn ip, r1, lsl #1
    bcs _dneq_check_a_nan
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcs _dneq_check_b_nan
_dneq_compare:
    // a sign bit set in either high word: compare the other way round
    orrs ip, r3, r1
    bmi _dneq_sign_set
    // compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    // different gives 1, equal gives 0
    movne r0, #1
    moveq r0, #0
    bx lr
_dneq_sign_set:
    // +0 and -0: high words that are only sign bits and zero low words count as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #0
    bxeq lr
    // reversed: compare the high words, then the low words
    cmp r3, r1
    cmpeq r2, r0
    // different gives 1, equal gives 0
    movne r0, #1
    moveq r0, #0
    bx lr
_dneq_check_a_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #1
    bxne lr
    // a's mantissa low word set: a NaN, not infinity
    cmp r0, #0
    movhi r0, #1
    bxhi lr
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcc _dneq_compare
_dneq_check_b_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #1
    bxne lr
    // b's mantissa low word set: a NaN, not infinity
    cmp r2, #0
    movhi r0, #1
    bxhi lr
    b _dneq_compare
    .size _dneq, . - _dneq

// Double a == b: 1 when equal, 0 when unordered or different.
    .global _deq
    .type _deq, @function
_deq:
    // ip = 0x00200000: cmn ip, hi << 1 carries when the exponent is all ones (infinity or NaN)
    mov ip, #2097152
    // a's exponent all ones?
    cmn ip, r1, lsl #1
    bcs _deq_check_a_nan
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcs _deq_check_b_nan
_deq_compare:
    // a sign bit set in either high word: compare the other way round
    orrs ip, r3, r1
    bmi _deq_sign_set
    // compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    moveq r0, #1
    // equal gives 1, different gives 0
    movne r0, #0
    bx lr
_deq_sign_set:
    // +0 and -0: high words that are only sign bits and zero low words count as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #1
    bxeq lr
    // reversed: compare the high words, then the low words
    cmp r3, r1
    cmpeq r2, r0
    moveq r0, #1
    // equal gives 1, different gives 0
    movne r0, #0
    bx lr
_deq_check_a_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // a's mantissa low word set: a NaN, not infinity
    cmp r0, #0
    movhi r0, #0
    bxhi lr
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcc _deq_compare
_deq_check_b_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // b's mantissa low word set: a NaN, not infinity
    cmp r2, #0
    movhi r0, #0
    bxhi lr
    b _deq_compare
    .size _deq, . - _deq
