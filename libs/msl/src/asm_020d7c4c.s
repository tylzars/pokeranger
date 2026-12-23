    .text
    .arm

// Double equality of r1:r0 (a) and r3:r2 (b) into the Z flag; unordered sets ne (movs ip, #1).
    .global CompareDoublesEqualFlags
    .type CompareDoublesEqualFlags, @function
CompareDoublesEqualFlags:
    // ip = 0x00200000: adding a high word shifted left by one to it carries when the exponent is all ones
    mov ip, #2097152
    // is a infinity or a NaN?
    cmn ip, r1, lsl #1
    bcs CompareDoublesEqualFlags_check_nan_a
    // is b infinity or a NaN?
    cmn ip, r3, lsl #1
    bcs CompareDoublesEqualFlags_check_nan_b
CompareDoublesEqualFlags_compare:
    // both are ordered: a set sign bit takes the other path
    orrs ip, r3, r1
    bmi CompareDoublesEqualFlags_sign_set
    // both positive: compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    bx lr
CompareDoublesEqualFlags_sign_set:
    // +0 and -0: everything but the sign bits zero counts as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    bxeq lr
    // a sign bit set: compare the raw words the other way round
    cmp r3, r1
    cmpeq r2, r0
    bx lr
CompareDoublesEqualFlags_check_nan_a:
    // a has an all-ones exponent: a nonzero high mantissa is a NaN
    beq CompareDoublesEqualFlags_check_low_a
    // unordered: the flags say not equal
    movs ip, #1
    bx lr
CompareDoublesEqualFlags_check_low_a:
    // a nonzero low mantissa is a NaN too
    cmp r0, #0
    bls CompareDoublesEqualFlags_a_infinite
    // unordered: the flags say not equal
    movs ip, #1
    bx lr
CompareDoublesEqualFlags_a_infinite:
    // a is an infinity: compare unless b has an all-ones exponent as well
    cmn ip, r3, lsl #1
    bcc CompareDoublesEqualFlags_compare
CompareDoublesEqualFlags_check_nan_b:
    // b has an all-ones exponent: a nonzero high mantissa is a NaN
    beq CompareDoublesEqualFlags_check_low_b
    // unordered: the flags say not equal
    movs ip, #1
    bx lr
CompareDoublesEqualFlags_check_low_b:
    // a nonzero low mantissa is a NaN too, else b is an infinity: compare
    cmp r2, #0
    bls CompareDoublesEqualFlags_compare
    // unordered: the flags say not equal
    movs ip, #1
    bx lr
    .size CompareDoublesEqualFlags, . - CompareDoublesEqualFlags

// Entry into CompareDoublesEqualFlags past its NaN tests: the same compare into the flags.
    .global CompareDoublesEqualNoNanCheck
    .type CompareDoublesEqualNoNanCheck, @function
CompareDoublesEqualNoNanCheck:
    // compare r1:r0 with r3:r2; the flags are the result
    b CompareDoublesEqualFlags_compare
    .size CompareDoublesEqualNoNanCheck, . - CompareDoublesEqualNoNanCheck
