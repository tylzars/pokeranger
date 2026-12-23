    .text
    .arm

// Double three-way compare of r1:r0 (a) with r3:r2 (b): 0 equal, 1 less, 2 greater, 3 unordered.
    .global CompareDoublesThreeWay
    .type CompareDoublesThreeWay, @function
CompareDoublesThreeWay:
    // ip = 0x00200000: adding a high word shifted left by one to it carries when the exponent is all ones
    mov ip, #2097152
    // is a infinity or a NaN?
    cmn ip, r1, lsl #1
    bcs CompareDoublesThreeWay_check_nan_a
    // is b infinity or a NaN?
    cmn ip, r3, lsl #1
    bcs CompareDoublesThreeWay_check_nan_b
CompareDoublesThreeWay_compare:
    // both are ordered: a set sign bit takes the other path
    orrs ip, r3, r1
    bmi CompareDoublesThreeWay_sign_set
    // both positive: compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    moveq r0, #0
    movcc r0, #1
    movhi r0, #2
    bx lr
CompareDoublesThreeWay_sign_set:
    // +0 and -0: everything but the sign bits zero counts as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #0
    bxeq lr
    // a sign bit set: compare the raw words the other way round
    cmp r3, r1
    cmpeq r2, r0
    moveq r0, #0
    movcc r0, #1
    movhi r0, #2
    bx lr
CompareDoublesThreeWay_check_nan_a:
    // a has an all-ones exponent: a nonzero high mantissa is a NaN
    movne r0, #3
    bxne lr
    // a nonzero low mantissa is a NaN too
    cmp r0, #0
    movhi r0, #3
    bxhi lr
    // a is an infinity: compare unless b has an all-ones exponent as well
    cmn ip, r3, lsl #1
    bcc CompareDoublesThreeWay_compare
CompareDoublesThreeWay_check_nan_b:
    // b has an all-ones exponent: a nonzero high mantissa is a NaN
    movne r0, #3
    bxne lr
    // a nonzero low mantissa is a NaN too
    cmp r2, #0
    movhi r0, #3
    bxhi lr
    // b is an infinity: compare
    b CompareDoublesThreeWay_compare
    .size CompareDoublesThreeWay, . - CompareDoublesThreeWay

// Double three-way compare of r1:r0 (a) with r3:r2 (b): 0 equal, 1 less, 2 greater, 3 unordered.
    .global CompareDoublesThreeWayTwin
    .type CompareDoublesThreeWayTwin, @function
CompareDoublesThreeWayTwin:
    // ip = 0x00200000: adding a high word shifted left by one to it carries when the exponent is all ones
    mov ip, #2097152
    // is a infinity or a NaN?
    cmn ip, r1, lsl #1
    bcs CompareDoublesThreeWayTwin_check_nan_a
    // is b infinity or a NaN?
    cmn ip, r3, lsl #1
    bcs CompareDoublesThreeWayTwin_check_nan_b
CompareDoublesThreeWayTwin_compare:
    // both are ordered: a set sign bit takes the other path
    orrs ip, r3, r1
    bmi CompareDoublesThreeWayTwin_sign_set
    // both positive: compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    moveq r0, #0
    movcc r0, #1
    movhi r0, #2
    bx lr
CompareDoublesThreeWayTwin_sign_set:
    // +0 and -0: everything but the sign bits zero counts as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #0
    bxeq lr
    // a sign bit set: compare the raw words the other way round
    cmp r3, r1
    cmpeq r2, r0
    moveq r0, #0
    movcc r0, #1
    movhi r0, #2
    bx lr
CompareDoublesThreeWayTwin_check_nan_a:
    // a has an all-ones exponent: a nonzero high mantissa is a NaN
    movne r0, #3
    bxne lr
    // a nonzero low mantissa is a NaN too
    cmp r0, #0
    movhi r0, #3
    bxhi lr
    // a is an infinity: compare unless b has an all-ones exponent as well
    cmn ip, r3, lsl #1
    bcc CompareDoublesThreeWayTwin_compare
CompareDoublesThreeWayTwin_check_nan_b:
    // b has an all-ones exponent: a nonzero high mantissa is a NaN
    movne r0, #3
    bxne lr
    // a nonzero low mantissa is a NaN too
    cmp r2, #0
    movhi r0, #3
    bxhi lr
    // b is an infinity: compare
    b CompareDoublesThreeWayTwin_compare
    .size CompareDoublesThreeWayTwin, . - CompareDoublesThreeWayTwin
