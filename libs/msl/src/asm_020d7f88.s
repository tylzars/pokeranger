    .text
    .arm

// Double ordered compare of r1:r0 (a) with r3:r2 (b) into the flags; unordered sets them with adds (0 + 0).
    .global CompareDoublesOrderedFlagsZeroAdd
    .type CompareDoublesOrderedFlagsZeroAdd, @function
CompareDoublesOrderedFlagsZeroAdd:
    // ip = 0x00200000: adding a high word shifted left by one to it carries when the exponent is all ones
    mov ip, #2097152
    // is a infinity or a NaN?
    cmn ip, r1, lsl #1
    bcs CompareDoublesOrderedFlagsZeroAdd_check_nan_a
    // is b infinity or a NaN?
    cmn ip, r3, lsl #1
    bcs CompareDoublesOrderedFlagsZeroAdd_check_nan_b
CompareDoublesOrderedFlagsZeroAdd_compare:
    // both are ordered: a set sign bit takes the other path
    orrs ip, r3, r1
    bmi CompareDoublesOrderedFlagsZeroAdd_sign_set
    // both positive: compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    bx lr
CompareDoublesOrderedFlagsZeroAdd_sign_set:
    // +0 and -0: everything but the sign bits zero counts as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    // both zero: set the flags to equal and return
    cmpeq r1, r1
    bxeq lr
    // a sign bit set: compare the raw words the other way round
    cmp r3, r1
    cmpeq r2, r0
    bx lr
CompareDoublesOrderedFlagsZeroAdd_check_nan_a:
    // a has an all-ones exponent: a nonzero high mantissa is a NaN
    beq CompareDoublesOrderedFlagsZeroAdd_check_low_a
    // unordered: set the flags with this add
    mov ip, #0
    adds ip, ip, #0
    bx lr
CompareDoublesOrderedFlagsZeroAdd_check_low_a:
    // a nonzero low mantissa is a NaN too
    cmp r0, #0
    bls CompareDoublesOrderedFlagsZeroAdd_a_infinite
    // unordered: set the flags with this add
    mov ip, #0
    adds ip, ip, #0
    bx lr
CompareDoublesOrderedFlagsZeroAdd_a_infinite:
    // a is an infinity: compare unless b has an all-ones exponent as well
    cmn ip, r3, lsl #1
    bcc CompareDoublesOrderedFlagsZeroAdd_compare
CompareDoublesOrderedFlagsZeroAdd_check_nan_b:
    // b has an all-ones exponent: a nonzero high mantissa is a NaN
    beq CompareDoublesOrderedFlagsZeroAdd_check_low_b
    // unordered: set the flags with this add
    mov ip, #0
    adds ip, ip, #0
    bx lr
CompareDoublesOrderedFlagsZeroAdd_check_low_b:
    // a nonzero low mantissa is a NaN too, else b is an infinity: compare
    cmp r2, #0
    bls CompareDoublesOrderedFlagsZeroAdd_compare
    // unordered: set the flags with this add
    mov ip, #0
    adds ip, ip, #0
    bx lr
    .size CompareDoublesOrderedFlagsZeroAdd, . - CompareDoublesOrderedFlagsZeroAdd

// Entry into CompareDoublesOrderedFlagsZeroAdd past its NaN tests: the same compare into the flags.
    .global CompareDoublesZeroAddNoNanCheck
    .type CompareDoublesZeroAddNoNanCheck, @function
CompareDoublesZeroAddNoNanCheck:
    // compare r1:r0 with r3:r2; the flags are the result
    b CompareDoublesOrderedFlagsZeroAdd_compare
    .size CompareDoublesZeroAddNoNanCheck, . - CompareDoublesZeroAddNoNanCheck
