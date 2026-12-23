    .text
    .arm

// Float three-way compare: 0 equal, 1 less, 2 greater, 3 unordered.
    .global CompareFloatsThreeWay
    .type CompareFloatsThreeWay, @function
CompareFloatsThreeWay:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    movcc r0, #3
    bxcc lr
    // is b a NaN?
    cmp r3, r1, lsl #1
    movcc r0, #3
    bxcc lr
    // negative a: sign-magnitude to two's complement, -(a & 0x7fffffff); same for b below
    cmp r0, #0
    bicmi r0, r0, #-2147483648
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #-2147483648
    rsbmi r1, r1, #0
    // compare the converted values
    cmp r0, r1
    moveq r0, #0
    movlt r0, #1
    movgt r0, #2
    bx lr
    .size CompareFloatsThreeWay, . - CompareFloatsThreeWay

// Float three-way compare like CompareFloatsThreeWay, with the two NaN tests merged (cmpcs).
    .global CompareFloatsThreeWayMerged
    .type CompareFloatsThreeWayMerged, @function
CompareFloatsThreeWayMerged:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    // if a is not, is b a NaN?
    cmpcs r3, r1, lsl #1
    movcc r0, #3
    bxcc lr
    // negative a: sign-magnitude to two's complement, -(a & 0x7fffffff); same for b below
    cmp r0, #0
    bicmi r0, r0, #-2147483648
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #-2147483648
    rsbmi r1, r1, #0
    // compare the converted values
    cmp r0, r1
    moveq r0, #0
    movlt r0, #1
    movgt r0, #2
    bx lr
    .size CompareFloatsThreeWayMerged, . - CompareFloatsThreeWayMerged

// Float a != b: 1 when unordered or different, 0 when equal (+0 and -0 equal).
    .global _fneq
    .type _fneq, @function
_fneq:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    movcc r0, #1
    bxcc lr
    // is b a NaN?
    cmp r3, r1, lsl #1
    movcc r0, #1
    bxcc lr
    // +0 and -0: both zero apart from the sign bits counts as equal
    orr r3, r0, r1
    movs r3, r3, lsl #1
    moveq r0, #0
    bxeq lr
    // compare the converted values
    cmp r0, r1
    // different gives 1, equal gives 0
    movne r0, #1
    moveq r0, #0
    bx lr
    .size _fneq, . - _fneq

// Float a == b: 1 when equal (+0 and -0 equal), 0 when unordered or different.
    .global _feq
    .type _feq, @function
_feq:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    movcc r0, #0
    bxcc lr
    // is b a NaN?
    cmp r3, r1, lsl #1
    movcc r0, #0
    bxcc lr
    // +0 and -0: both zero apart from the sign bits counts as equal
    orr r3, r0, r1
    movs r3, r3, lsl #1
    moveq r0, #1
    bxeq lr
    // compare the converted values
    cmp r0, r1
    moveq r0, #1
    // equal gives 1, different gives 0
    movne r0, #0
    bx lr
    .size _feq, . - _feq

// Float equality into the Z flag; unordered sets ne (movs r2, #1).
    .global CompareFloatsEqualFlags
    .type CompareFloatsEqualFlags, @function
CompareFloatsEqualFlags:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    bcs CompareFloatsEqualFlags_check_b
    // unordered: the flags say not equal
    movs r2, #1
    bx lr
CompareFloatsEqualFlags_check_b:
    // is b a NaN?
    cmp r3, r1, lsl #1
    bcs CompareFloatsEqualFlags_compare
    // unordered: the flags say not equal
    movs r2, #1
    bx lr
CompareFloatsEqualFlags_compare:
    // +0 and -0: both zero apart from the sign bits counts as equal
    orr r3, r0, r1
    movs r3, r3, lsl #1
    bxeq lr
    // compare the converted values
    cmp r0, r1
    bx lr
    .size CompareFloatsEqualFlags, . - CompareFloatsEqualFlags

// Float a < b: 1 or 0, 0 when unordered.
    .global _fls
    .type _fls, @function
_fls:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    // if a is not, is b a NaN?
    cmpcs r3, r1, lsl #1
    movcc r0, #0
    bxcc lr
    // negative a: sign-magnitude to two's complement, -(a & 0x7fffffff); same for b below
    cmp r0, #0
    bicmi r0, r0, #-2147483648
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #-2147483648
    rsbmi r1, r1, #0
    // compare the converted values
    cmp r0, r1
    movlt r0, #1
    movge r0, #0
    bx lr
    .size _fls, . - _fls

// Float a <= b: 1 or 0, 0 when unordered.
    .global _fleq
    .type _fleq, @function
_fleq:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    // if a is not, is b a NaN?
    cmpcs r3, r1, lsl #1
    movcc r0, #0
    bxcc lr
    // negative a: sign-magnitude to two's complement, -(a & 0x7fffffff); same for b below
    cmp r0, #0
    bicmi r0, r0, #-2147483648
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #-2147483648
    rsbmi r1, r1, #0
    // compare the converted values
    cmp r0, r1
    movle r0, #1
    movgt r0, #0
    bx lr
    .size _fleq, . - _fleq

// Float ordered compare into the flags; unordered sets the flags with adds (0xff000000 + 0x10000000).
    .global CompareFloatsOrderedFlags
    .type CompareFloatsOrderedFlags, @function
CompareFloatsOrderedFlags:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    // if a is not, is b a NaN?
    cmpcs r3, r1, lsl #1
    bcs CompareFloatsOrderedFlags_compare
    // unordered: set the flags with the add below
    mov r2, #-16777216
    adds r2, r2, #268435456
    bx lr
CompareFloatsOrderedFlags_compare:
    // +0 and -0: both zero apart from the sign bits counts as equal
    orr r3, r0, r1
    movs r3, r3, lsl #1
    cmpeq r0, r0
    bxeq lr
    // a sign bit set: the raw words compare the other way round
    orrs r2, r0, r1
    bmi CompareFloatsOrderedFlags_sign_set
    // compare the converted values
    cmp r0, r1
    bx lr
CompareFloatsOrderedFlags_sign_set:
    cmp r1, r0
    bx lr
    .size CompareFloatsOrderedFlags, . - CompareFloatsOrderedFlags

// Float a > b: 1 or 0, 0 when unordered.
    .global _fgr
    .type _fgr, @function
_fgr:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    // if a is not, is b a NaN?
    cmpcs r3, r1, lsl #1
    movcc r0, #0
    bxcc lr
    // negative a: sign-magnitude to two's complement, -(a & 0x7fffffff); same for b below
    cmp r0, #0
    bicmi r0, r0, #-2147483648
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #-2147483648
    rsbmi r1, r1, #0
    // compare the converted values
    cmp r0, r1
    movgt r0, #1
    movle r0, #0
    bx lr
    .size _fgr, . - _fgr

// Float a >= b: 1 or 0, 0 when unordered.
    .global _fgeq
    .type _fgeq, @function
_fgeq:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    // if a is not, is b a NaN?
    cmpcs r3, r1, lsl #1
    movcc r0, #0
    bxcc lr
    // negative a: sign-magnitude to two's complement, -(a & 0x7fffffff); same for b below
    cmp r0, #0
    bicmi r0, r0, #-2147483648
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #-2147483648
    rsbmi r1, r1, #0
    // compare the converted values
    cmp r0, r1
    movge r0, #1
    movlt r0, #0
    bx lr
    .size _fgeq, . - _fgeq

// Float ordered compare into the flags; unordered returns the flags of the NaN test.
    .global CompareFloatsOrderedFlagsKeepNanTest
    .type CompareFloatsOrderedFlagsKeepNanTest, @function
CompareFloatsOrderedFlagsKeepNanTest:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    // if a is not, is b a NaN?
    cmpcs r3, r1, lsl #1
    bcs CompareFloatsOrderedFlagsKeepNanTest_compare
    bx lr
CompareFloatsOrderedFlagsKeepNanTest_compare:
    // +0 and -0: both zero apart from the sign bits counts as equal
    orr r3, r0, r1
    movs r3, r3, lsl #1
    cmpeq r0, r0
    bxeq lr
    // a sign bit set: the raw words compare the other way round
    orrs r2, r0, r1
    bmi CompareFloatsOrderedFlagsKeepNanTest_sign_set
    // compare the converted values
    cmp r0, r1
    bx lr
CompareFloatsOrderedFlagsKeepNanTest_sign_set:
    cmp r1, r0
    bx lr
    .size CompareFloatsOrderedFlagsKeepNanTest, . - CompareFloatsOrderedFlagsKeepNanTest

// Float unordered test: 1 when either argument is a NaN, else 0.
    .global FloatsAreUnordered
    .type FloatsAreUnordered, @function
FloatsAreUnordered:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    movcc r0, #1
    bxcc lr
    // is b a NaN?
    cmp r3, r1, lsl #1
    movcc r0, #1
    bxcc lr
    mov r0, #0
    bx lr
    .size FloatsAreUnordered, . - FloatsAreUnordered

// Float ordered test: 0 when either argument is a NaN, else 1.
    .global FloatsAreOrdered
    .type FloatsAreOrdered, @function
FloatsAreOrdered:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    movcc r0, #0
    bxcc lr
    // is b a NaN?
    cmp r3, r1, lsl #1
    movcc r0, #0
    bxcc lr
    mov r0, #1
    bx lr
    .size FloatsAreOrdered, . - FloatsAreOrdered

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

// Double ordered compare of r1:r0 (a) with r3:r2 (b) into the flags; unordered sets them with adds (0xff000000 +
//   0x10000000).
    .global CompareDoublesOrderedFlags
    .type CompareDoublesOrderedFlags, @function
CompareDoublesOrderedFlags:
    // ip = 0x00200000: adding a high word shifted left by one to it carries when the exponent is all ones
    mov ip, #2097152
    // is a infinity or a NaN?
    cmn ip, r1, lsl #1
    bcs CompareDoublesOrderedFlags_check_nan_a
    // is b infinity or a NaN?
    cmn ip, r3, lsl #1
    bcs CompareDoublesOrderedFlags_check_nan_b
CompareDoublesOrderedFlags_compare:
    // both are ordered: a set sign bit takes the other path
    orrs ip, r3, r1
    bmi CompareDoublesOrderedFlags_sign_set
    // both positive: compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    bx lr
CompareDoublesOrderedFlags_sign_set:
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
CompareDoublesOrderedFlags_check_nan_a:
    // a has an all-ones exponent: a nonzero high mantissa is a NaN
    beq CompareDoublesOrderedFlags_check_low_a
    // unordered: set the flags with this add
    mov ip, #-16777216
    adds ip, ip, #268435456
    bx lr
CompareDoublesOrderedFlags_check_low_a:
    // a nonzero low mantissa is a NaN too
    cmp r0, #0
    bls CompareDoublesOrderedFlags_a_infinite
    // unordered: set the flags with this add
    mov ip, #-16777216
    adds ip, ip, #268435456
    bx lr
CompareDoublesOrderedFlags_a_infinite:
    // a is an infinity: compare unless b has an all-ones exponent as well
    cmn ip, r3, lsl #1
    bcc CompareDoublesOrderedFlags_compare
CompareDoublesOrderedFlags_check_nan_b:
    // b has an all-ones exponent: a nonzero high mantissa is a NaN
    beq CompareDoublesOrderedFlags_check_low_b
    // unordered: set the flags with this add
    mov ip, #-16777216
    adds ip, ip, #268435456
    bx lr
CompareDoublesOrderedFlags_check_low_b:
    // a nonzero low mantissa is a NaN too, else b is an infinity: compare
    cmp r2, #0
    bls CompareDoublesOrderedFlags_compare
    // unordered: set the flags with this add
    mov ip, #-16777216
    adds ip, ip, #268435456
    bx lr
    .size CompareDoublesOrderedFlags, . - CompareDoublesOrderedFlags

// Entry into CompareDoublesOrderedFlags past its NaN tests: the same compare into the flags.
    .global CompareDoublesOrderedNoNanCheck
    .type CompareDoublesOrderedNoNanCheck, @function
CompareDoublesOrderedNoNanCheck:
    // compare r1:r0 with r3:r2; the flags are the result
    b CompareDoublesOrderedFlags_compare
    .size CompareDoublesOrderedNoNanCheck, . - CompareDoublesOrderedNoNanCheck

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

// Double unordered test: 1 when either argument is a NaN, else 0.
    .global DoublesAreUnordered
    .type DoublesAreUnordered, @function
DoublesAreUnordered:
    // ip = 0x00200000: cmn ip, hi << 1 carries when the exponent is all ones (infinity or NaN)
    mov ip, #2097152
    // a's exponent all ones?
    cmn ip, r1, lsl #1
    bcs DoublesAreUnordered_check_a_nan
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcs DoublesAreUnordered_check_b_nan
DoublesAreUnordered_ordered:
    mov r0, #0
    bx lr
DoublesAreUnordered_check_a_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #1
    bxne lr
    // a's mantissa low word set: a NaN, not infinity
    cmp r0, #0
    movhi r0, #1
    bxhi lr
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcc DoublesAreUnordered_ordered
DoublesAreUnordered_check_b_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #1
    bxne lr
    // b's mantissa low word set: a NaN, not infinity
    cmp r2, #0
    movhi r0, #1
    bxhi lr
    b DoublesAreUnordered_ordered
    .size DoublesAreUnordered, . - DoublesAreUnordered

// Double ordered test: 0 when either argument is a NaN, else 1.
    .global DoublesAreOrdered
    .type DoublesAreOrdered, @function
DoublesAreOrdered:
    // ip = 0x00200000: cmn ip, hi << 1 carries when the exponent is all ones (infinity or NaN)
    mov ip, #2097152
    // a's exponent all ones?
    cmn ip, r1, lsl #1
    bcs DoublesAreOrdered_check_a_nan
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcs DoublesAreOrdered_check_b_nan
DoublesAreOrdered_ordered:
    mov r0, #1
    bx lr
DoublesAreOrdered_check_a_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // a's mantissa low word set: a NaN, not infinity
    cmp r0, #0
    movhi r0, #0
    bxhi lr
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcc DoublesAreOrdered_ordered
DoublesAreOrdered_check_b_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // b's mantissa low word set: a NaN, not infinity
    cmp r2, #0
    movhi r0, #0
    bxhi lr
    b DoublesAreOrdered_ordered
    .size DoublesAreOrdered, . - DoublesAreOrdered
