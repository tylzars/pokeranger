    .text
    .extern _fsub
    .arm

// Double addition: a (r1:r0) + b (r3:r2), rounded to nearest with ties to even, result in r1:r0.
    .global _dadd
    .type _dadd, @function
_dadd:
    stmfd sp!, {r4, lr}
    // signs differ: flip b's sign and join _dsub
    eors ip, r1, r3
    eormi r3, r3, #-2147483648
    bmi _dsub_order_operands
_dadd_order_operands:
    // _dsub joins here when the signs differ (b already negated)
    // make a the operand of larger magnitude (both signs are equal here): ip:lr = a - b
    subs ip, r0, r2
    sbcs lr, r1, r3
    bcs _dadd_unpack
    // no carry means b is larger: swap a and b by adding and subtracting that difference
    adds r2, r2, ip
    adc r3, r3, lr
    subs r0, r0, ip
    sbc r1, r1, lr
    // unpack a: ip = sign and exponent, r1:r0 = mantissa left-aligned with the leading 1 at bit 63 (lr = that bit)
_dadd_unpack:
    mov lr, #-2147483648
    mov ip, r1, lsr #20
    orr r1, lr, r1, lsl #11
    orr r1, r1, r0, lsr #21
    mov r0, r0, lsl #11
    // r4 = exponent field of a alone, at the top of the register; exponent 0 (zero, denormal) or 0x7ff (infinity, NaN) is special
    movs r4, ip, lsl #21
    cmnne r4, #2097152
    beq _dadd_a_special
    // unpack b the same way: r4 = sign and exponent, r3:r2 = mantissa
    mov r4, r3, lsr #20
    orr r3, lr, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    // exponent of b is 0 (zero or denormal)
    movs lr, r4, lsl #21
    beq _dadd_b_exponent_zero
    // align b to a: r4 = exponent difference (the equal signs cancel)
_dadd_align:
    subs r4, ip, r4
    beq _dadd_add
    // shifts of 32 or less
    cmp r4, #32
    ble _dadd_align_short
    // shifts over 32 (capped at 63): lr collects the bits that fall off, kept as a sticky bit for rounding
    cmp r4, #56
    movge r4, #63
    sub r4, r4, #32
    rsb lr, r4, #32
    orrs lr, r2, r3, lsl lr
    mov r2, r3, lsr r4
    orrne r2, r2, #1
    // add the aligned high word into the low word
    adds r0, r0, r2
    adcs r1, r1, #0
    bcc _dadd_round_pack
    b _dadd_carry
    // shift b right by r4 (1..32): lr = the bits that fall off, kept as a sticky low bit
_dadd_align_short:
    rsb lr, r4, #32
    movs lr, r2, lsl lr
    rsb lr, r4, #32
    mov r2, r2, lsr r4
    orr r2, r2, r3, lsl lr
    mov r3, r3, lsr r4
    orrne r2, r2, #1
    // add the mantissas; no carry out: the exponent stands
_dadd_add:
    adds r0, r0, r2
    adcs r1, r1, r3
    bcc _dadd_round_pack
    // carry out: shift the sum right one bit (keeping the sticky bit) and raise the exponent
_dadd_carry:
    add ip, ip, #1
    and r4, r0, #1
    movs r1, r1, rrx
    orr r0, r4, r0, rrx
    mov lr, ip, lsl #21
    // exponent reached 0x7ff: overflow
    cmn lr, #2097152
    beq _dadd_overflow
    // r2 = the 11 bits below the result; pack mantissa (leading 1 dropped), sign and exponent
_dadd_round_pack:
    movs r2, r0, lsl #21
    mov r0, r0, lsr #11
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    mov r1, r1, lsr #12
    orr r1, r1, ip, lsl #20
    // highest dropped bit clear: round down, done
    tst r2, #-2147483648
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    // exactly one half and the result even: done (ties to even)
    movs r2, r2, lsl #1
    andeqs r2, r0, #1
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    // round up (a carry goes on into the exponent)
    adds r0, r0, #1
    adc r1, r1, #0
    ldmfd sp!, {r4, lr}
    bx lr
    // a has exponent 0 or 0x7ff: lr = sign of a, then tell the two apart
_dadd_a_special:
    cmp ip, #2048
    movge lr, #-2147483648
    movlt lr, #0
    bics ip, ip, #2048
    // exponent 0
    beq _dadd_a_exponent_zero
    // a is infinity or NaN: any mantissa bit set means NaN
    orrs r4, r0, r1, lsl #1
    bne _dadd_nan_b
    // a is infinity: unpack b; with a finite b the result is infinity
    mov r4, r3, lsr #20
    mov r3, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    movs r4, r4, lsl #21
    beq _dadd_infinity
    cmn r4, #2097152
    bne _dadd_infinity
    // b is infinity or NaN too: a b mantissa of 0 gives infinity, otherwise NaN
    orrs r4, r2, r3, lsl #1
    beq _dadd_infinity
    b _dadd_nan_b
    // b has exponent 0 (or, coming from the denormal path, 0x7ff): lr = sign, strip the sign from both exponents
_dadd_b_exponent_zero:
    cmp r4, #2048
    movge lr, #-2147483648
    movlt lr, #0
    bic ip, ip, #2048
    bics r4, r4, #2048
    // b is zero or denormal
    beq _dadd_b_zero_or_denormal
    // b is infinity or NaN
    orrs r4, r2, r3, lsl #1
    bne _dadd_nan_b
    b _dadd_infinity
    // a has exponent 0: zero if the mantissa is 0
_dadd_a_exponent_zero:
    orrs r4, r0, r1, lsl #1
    beq _dadd_a_zero
    // a is denormal: exponent 1, no leading 1; then unpack b
    mov ip, #1
    bic r1, r1, #-2147483648
    mov r4, r3, lsr #20
    mov r3, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    // b has exponent 0 or 0x7ff: r4 gets the sign back and b is handled above
    movs r4, r4, lsl #21
    cmnne r4, #2097152
    mov r4, r4, lsr #21
    orr r4, r4, lr, lsr #20
    beq _dadd_b_exponent_zero
    // b is normal: set its leading 1, put the sign back in a's exponent and align
    orr r3, r3, #-2147483648
    orr ip, ip, lr, lsr #20
    b _dadd_align
    // a is zero: unpack b
_dadd_a_zero:
    mov ip, r3, lsr #20
    mov r1, r3, lsl #11
    orr r1, r1, r2, lsr #21
    mov r0, r2, lsl #11
    movs r4, ip, lsl #21
    // b is zero or denormal: return b as it is
    beq _dadd_return_b
    cmn r4, #2097152
    // b is finite: return b
    bne _dadd_return_b
    // b is infinity or NaN
    orrs r4, r0, r1, lsl #1
    beq _dadd_infinity
    b _dadd_nan
    // a is normal or denormal, b has exponent 0: b zero returns a
_dadd_b_zero_or_denormal:
    orrs r4, r2, r3, lsl #1
    beq _dadd_return_a
    // b is denormal: exponent 1, no leading 1
    mov r4, #1
    bic r3, r3, #-2147483648
    // a normal (leading 1 set): put the sign back in the exponents and align
    cmp r1, #0
    bpl _dadd_both_denormal
    orr ip, ip, lr, lsr #20
    orr r4, r4, lr, lsr #20
    b _dadd_align
    // both denormal: add the mantissas directly
_dadd_both_denormal:
    adds r0, r0, r2
    adcs r1, r1, r3
    // a carry out raises the exponent
    bcc _dadd_pack_denormal_sum
    add ip, ip, #1
    and r4, r0, #1
    movs r1, r1, rrx
    mov r0, r0, rrx
    orr r0, r0, r4
    // leading bit still clear: the result stays denormal (exponent 0); then pack and round
_dadd_pack_denormal_sum:
    cmp r1, #0
    subges ip, ip, #1
    movs r2, r0, lsl #21
    mov r0, r0, lsr #11
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, ip, lsl #20
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    tst r2, #-2147483648
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    movs r2, r2, lsl #1
    andeqs r2, r0, #1
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    // return b unchanged
_dadd_return_b:
    mov r1, r3
    mov r0, r2
    ldmfd sp!, {r4, lr}
    bx lr
    // b is zero: repack and return a
_dadd_return_a:
    cmp r1, #0
    subges ip, ip, #1
    mov r0, r0, lsr #11
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, ip, lsl #20
    ldmfd sp!, {r4, lr}
    bx lr
    // infinity with the sign in lr
_dadd_infinity:
    ldr r1, _dadd_infinity_high_word
    orr r1, lr, r1
    mov r0, #0
    ldmfd sp!, {r4, lr}
    bx lr
    // NaN result (the move into r1 is overwritten just below)
_dadd_nan_b:
    mov r1, r3
    // NaN: 0x7fffffffffffffff
_dadd_nan:
    mvn r0, #0
    bic r1, r0, #-2147483648
    ldmfd sp!, {r4, lr}
    bx lr
    // a second copy of the NaN return that nothing branches to
    mvn r0, #0
    bic r1, r0, #-2147483648
    ldmfd sp!, {r4, lr}
    bx lr
    // overflow: infinity with the sign of the sum
_dadd_overflow:
    cmp ip, #2048
    movge lr, #-2147483648
    movlt lr, #0
    ldr r1, _dadd_infinity_high_word
    orr r1, lr, r1
    mov r0, #0
    ldmfd sp!, {r4, lr}
    bx lr
    // high word of +infinity
_dadd_infinity_high_word:
    .word 0x7ff00000
    .size _dadd, . - _dadd

// Converts the double r1:r0 to an unsigned 64-bit integer (toward zero), result in r1:r0; out of range gives all ones.
    .global _ll_ufrom_d
    .type _ll_ufrom_d, @function
_ll_ufrom_d:
    // sign bit set
    tst r1, #-2147483648
    bne _ll_ufrom_d_negative
    // r2 = 0x43e - exponent: the right shift that turns the left-aligned mantissa into the integer (0x43e = 1023 + 63)
    ldr r2, _ll_ufrom_d_exponent_base
    subs r2, r2, r1, lsr #20
    // exponent too large (2^64 or more, +infinity, NaN)
    blt _ll_ufrom_d_out_of_range
    // shift of 64 or more: the value is below 1
    cmp r2, #64
    bge _ll_ufrom_d_below_one
    // ip = high part of the mantissa with its leading 1
    mov ip, r1, lsl #11
    orr ip, ip, #-2147483648
    orr ip, ip, r0, lsr #21
    // shift over 32: only the high word of the mantissa reaches the result
    cmp r2, #32
    ble _ll_ufrom_d_shift_short
    sub r2, r2, #32
    mov r1, #0
    mov r0, ip, lsr r2
    bx lr
    // shift of 32 or less: shift the 64-bit mantissa ip:r3 right by r2
_ll_ufrom_d_shift_short:
    mov r3, r0, lsl #11
    mov r1, ip, lsr r2
    mov r0, r3, lsr r2
    rsb r2, r2, #32
    orr r0, r0, ip, lsl r2
    bx lr
    // result 0
_ll_ufrom_d_below_one:
    mov r1, #0
    mov r0, #0
    bx lr
    // negative: a NaN (above the pattern of -infinity) gives all ones, every other value 0
_ll_ufrom_d_negative:
    cmn r1, #1048576
    cmpeq r0, #0
    bhi _ll_ufrom_d_out_of_range
    mov r1, #0
    mov r0, #0
    bx lr
    // all ones
_ll_ufrom_d_out_of_range:
    mvn r1, #0
    mvn r0, #0
    bx lr
    // 0x43e = exponent of 2^63
_ll_ufrom_d_exponent_base:
    .word 0x0000043e
    .size _ll_ufrom_d, . - _ll_ufrom_d

// Double multiplication: a (r1:r0) * b (r3:r2), rounded to nearest with ties to even, result in r1:r0.
    .global _dmul
    .type _dmul, @function
_dmul:
    stmfd sp!, {r4, r5, r6, r7, lr}
    // lr = sign of the product
    eor lr, r1, r3
    and lr, lr, #-2147483648
    // unpack a: ip = sign and exponent, r1:r0 = mantissa left-aligned (leading 1 not yet set)
    mov ip, r1, lsr #20
    mov r1, r1, lsl #11
    orr r1, r1, r0, lsr #21
    mov r0, r0, lsl #11
    // exponent of a is 0 (zero, denormal) or 0x7ff (infinity, NaN)
    movs r6, ip, lsl #21
    cmnne r6, #2097152
    beq _dmul_a_special
    // set a's leading 1 and drop the sign from its exponent
    orr r1, r1, #-2147483648
    bic ip, ip, #2048
    // unpack b the same way into r4 and r3:r2
    mov r4, r3, lsr #20
    mov r3, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    // exponent of b is 0 or 0x7ff
    movs r5, r4, lsl #21
    cmnne r5, #2097152
    beq _dmul_b_special
    orr r3, r3, #-2147483648
    bic r4, r4, #2048
    // sum of the exponents
_dmul_multiply:
    add ip, r4, ip
    // 64 by 64 bit multiply from four 32-bit products: the top 64 bits end up in r1:r0
    umull r5, r4, r0, r2
    umull r7, r6, r0, r3
    adds r4, r7, r4
    adc r6, r6, #0
    umull r7, r0, r1, r2
    adds r4, r7, r4
    adcs r0, r0, r6
    umull r7, r2, r1, r3
    adc r1, r2, #0
    adds r0, r0, r7
    adc r1, r1, #0
    // any bit in the lower half sets a sticky bit for rounding
    orrs r4, r4, r5
    orrne r0, r0, #1
    // bit 63 clear: shift left one and lower the exponent
    cmp r1, #0
    blt _dmul_rebias
    sub ip, ip, #1
    adds r0, r0, r0
    adc r1, r1, r1
    // biased exponent of the product = sum - 1023 (plus the normalisation)
_dmul_rebias:
    add ip, ip, #2
    subs ip, ip, #1024
    // 0 or below: denormal result or underflow
    bmi _dmul_underflow
    beq _dmul_underflow
    // 0x7ff or above: overflow
    mov r6, ip, lsl #20
    cmn r6, #1048576
    bmi _dmul_overflow
    // r2 = the 11 bits below the result; pack mantissa (leading 1 dropped), sign and exponent
    movs r2, r0, lsl #21
    mov r0, r0, lsr #11
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, ip, lsl #20
    // no bits below the result: exact
    ldmeqfd sp!, {r4, r5, r6, r7, lr}
    bxeq lr
    // highest dropped bit clear: round down
    tst r2, #-2147483648
    ldmeqfd sp!, {r4, r5, r6, r7, lr}
    bxeq lr
    // exactly one half and the result even: done (ties to even)
    movs r2, r2, lsl #1
    andeqs r2, r0, #1
    ldmeqfd sp!, {r4, r5, r6, r7, lr}
    bxeq lr
    // round up
    adds r0, r0, #1
    adc r1, r1, #0
    ldmfd sp!, {r4, r5, r6, r7, lr}
    bx lr
    // a has exponent 0 or 0x7ff: tell the two apart
_dmul_a_special:
    bics ip, ip, #2048
    beq _dmul_a_exponent_zero
    // a is infinity or NaN. The mantissa test leaves out the highest mantissa bit: only the other bits make it a NaN
    orrs r6, r0, r1, lsl #1
    bne _dmul_nan_b
    // a is infinity: unpack b
    mov r4, r3, lsr #20
    mov r3, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    movs r5, r4, lsl #21
    // b has exponent 0
    beq _dmul_inf_times_small
    cmn r5, #2097152
    // b finite: infinity
    bne _dmul_infinity
    orrs r5, r2, r3, lsl #1
    // b infinity gives infinity, b NaN gives NaN
    beq _dmul_infinity
    b _dmul_nan_b
    // a infinity, b exponent 0: infinity times zero is NaN, otherwise infinity
_dmul_inf_times_small:
    orrs r5, r3, r2
    beq _dmul_nan
    b _dmul_infinity
    // b has exponent 0 or 0x7ff (a is finite and not zero)
_dmul_b_special:
    bics r4, r4, #2048
    beq _dmul_b_exponent_zero
    // b is NaN or infinity (the same mantissa test as for a)
    orrs r6, r2, r3, lsl #1
    bne _dmul_nan_b
    b _dmul_infinity
    // a has exponent 0: zero (the highest mantissa bit is not tested) or denormal
_dmul_a_exponent_zero:
    orrs r6, r0, r1, lsl #1
    beq _dmul_a_zero
    // denormal a: exponent 1; if the high word is empty take the low word and lower the exponent by 32
    mov ip, #1
    cmp r1, #0
    bne _dmul_a_normalise
    sub ip, ip, #32
    movs r1, r0
    mov r0, #0
    bmi _dmul_a_normalised
    // normalise a: shift the highest set bit up to bit 63, lowering the exponent by the shift
_dmul_a_normalise:
    clz r6, r1
    movs r1, r1, lsl r6
    rsb r6, r6, #32
    orr r1, r1, r0, lsr r6
    rsb r6, r6, #32
    mov r0, r0, lsl r6
    sub ip, ip, r6
    // unpack b and go on as for a normal a
_dmul_a_normalised:
    mov r4, r3, lsr #20
    mov r3, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    movs r5, r4, lsl #21
    cmnne r5, #2097152
    beq _dmul_b_special
    orr r3, r3, #-2147483648
    bic r4, r4, #2048
    b _dmul_multiply
    // a is zero: unpack b
_dmul_a_zero:
    mov r4, r3, lsr #20
    mov r3, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    movs r5, r4, lsl #21
    // b zero or denormal: signed zero
    beq _dmul_zero
    // finite b: signed zero
    cmn r5, #2097152
    bne _dmul_zero
    // b infinity: zero times infinity is NaN; b NaN: NaN
    orrs r6, r2, r3, lsl #1
    beq _dmul_nan
    b _dmul_nan_b
    // b has exponent 0: zero (highest mantissa bit not tested) gives signed zero
_dmul_b_exponent_zero:
    orrs r5, r2, r3, lsl #1
    beq _dmul_zero
    // denormal b: exponent 1; if the high word is empty take the low word and lower the exponent by 32
    mov r4, #1
    cmp r3, #0
    bne _dmul_b_normalise
    sub r4, r4, #32
    movs r3, r2
    mov r2, #0
    bmi _dmul_multiply
    // normalise b, then multiply
_dmul_b_normalise:
    clz r6, r3
    movs r3, r3, lsl r6
    rsb r6, r6, #32
    orr r3, r3, r2, lsr r6
    rsb r6, r6, #32
    mov r2, r2, lsl r6
    sub r4, r4, r6
    b _dmul_multiply
    // exponent 0 or below: -52 is half the smallest denormal or a little more; lower is zero
_dmul_underflow:
    cmn ip, #52
    beq _dmul_half_smallest
    bmi _dmul_zero_underflow
    // r2:r3 = copy of the mantissa, r4 = how far left to shift it so only the bits to be lost remain
    mov r2, r1
    mov r3, r0
    add r4, ip, #52
    cmp r4, #32
    movge r2, r3
    movge r3, #0
    subge r4, r4, #32
    rsb r5, r4, #32
    // r2 = the lost bits, top-aligned, with a sticky bit for the rest
    mov r2, r2, lsl r4
    orr r2, r2, r3, lsr r5
    movs r3, r3, lsl r4
    orrne r2, r2, #1
    // ip = right shift of the mantissa into denormal position
    rsb ip, ip, #12
    cmp ip, #32
    movge r0, r1
    movge r1, #0
    subge ip, ip, #32
    // r1:r0 = shifted mantissa with the sign
    rsb r4, ip, #32
    mov r0, r0, lsr ip
    orr r0, r0, r1, lsl r4
    orr r1, lr, r1, lsr ip
    // no bits lost: exact
    cmp r2, #0
    ldmeqfd sp!, {r4, r5, r6, r7, lr}
    bxeq lr
    // highest lost bit clear: round down
    tst r2, #-2147483648
    ldmeqfd sp!, {r4, r5, r6, r7, lr}
    bxeq lr
    // exactly one half and even: done
    movs r2, r2, lsl #1
    andeqs r2, r0, #1
    ldmeqfd sp!, {r4, r5, r6, r7, lr}
    bxeq lr
    // round up
    adds r0, r0, #1
    adc r1, r1, #0
    ldmfd sp!, {r4, r5, r6, r7, lr}
    bx lr
    // the whole mantissa lies below the smallest denormal: keep a sticky bit for the rest
_dmul_half_smallest:
    orr r0, r0, r1, lsl #1
    b _dmul_round_to_smallest
    // infinity with the product's sign
_dmul_infinity:
    ldr r1, _dmul_infinity_high_word
    orr r1, lr, r1
    mov r0, #0
    ldmfd sp!, {r4, r5, r6, r7, lr}
    bx lr
    // NaN (the move into r1 is overwritten)
_dmul_nan_b:
    mov r1, r3
    mvn r0, #0
    bic r1, r0, #-2147483648
    ldmfd sp!, {r4, r5, r6, r7, lr}
    bx lr
    // NaN: infinity times zero
_dmul_nan:
    mvn r0, #0
    bic r1, r0, #-2147483648
    ldmfd sp!, {r4, r5, r6, r7, lr}
    bx lr
    // above one half rounds up to the smallest denormal, exactly one half to zero
_dmul_round_to_smallest:
    movs r2, r0
    mov r1, lr
    mov r0, #0
    addne r0, r0, #1
    ldmfd sp!, {r4, r5, r6, r7, lr}
    bx lr
    // underflow: signed zero
_dmul_zero_underflow:
    mov r1, lr
    mov r0, #0
    ldmfd sp!, {r4, r5, r6, r7, lr}
    bx lr
    // overflow: infinity with the product's sign
_dmul_overflow:
    ldr r1, _dmul_infinity_high_word
    orr r1, lr, r1
    mov r0, #0
    ldmfd sp!, {r4, r5, r6, r7, lr}
    bx lr
    // signed zero
_dmul_zero:
    mov r1, lr
    mov r0, #0
    ldmfd sp!, {r4, r5, r6, r7, lr}
    bx lr
    // high word of +infinity
_dmul_infinity_high_word:
    .word 0x7ff00000
    .size _dmul, . - _dmul
    // swaps r1:r0 with r3:r2 and runs on into _dsub: b - a
    eor r1, r1, r3
    eor r3, r1, r3
    eor r1, r1, r3
    eor r0, r0, r2
    eor r2, r0, r2
    eor r0, r0, r2

// Double subtraction: a (r1:r0) - b (r3:r2), rounded to nearest with ties to even, result in r1:r0.
    .global _dsub
    .type _dsub, @function
_dsub:
    stmfd sp!, {r4, lr}
    // signs differ: flip b's sign and join _dadd
    eors ip, r1, r3
    eormi r3, r3, #-2147483648
    bmi _dadd_order_operands
_dsub_order_operands:
    // _dadd joins here when the signs differ (b already negated)
    // make a the operand of larger magnitude (both signs are equal here): ip:lr = a - b
    subs ip, r0, r2
    sbcs lr, r1, r3
    bcs _dsub_unpack
    // no carry means b is larger: swap a and b, and flip the result's sign (bit 31 of the difference)
    eor lr, lr, #-2147483648
    adds r2, r2, ip
    adc r3, r3, lr
    subs r0, r0, ip
    sbc r1, r1, lr
    // unpack a: ip = sign and exponent, r1:r0 = mantissa left-aligned with the leading 1 at bit 63 (lr = that bit)
_dsub_unpack:
    mov lr, #-2147483648
    mov ip, r1, lsr #20
    orr r1, lr, r1, lsl #11
    orr r1, r1, r0, lsr #21
    mov r0, r0, lsl #11
    // exponent of a 0 (zero, denormal) or 0x7ff (infinity, NaN) is special
    movs r4, ip, lsl #21
    cmnne r4, #2097152
    beq _dsub_a_special
    // unpack b the same way into r4 and r3:r2
    mov r4, r3, lsr #20
    orr r3, lr, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    // exponent of b is 0
    movs lr, r4, lsl #21
    beq _dsub_b_exponent_zero
    // r4 = exponent difference; equal exponents need no shift
_dsub_align:
    subs r4, ip, r4
    beq _dsub_same_exponent
    // shifts of 32 or less
    cmp r4, #32
    ble _dsub_align_short
    // shifts over 32 (capped at 63): lr collects the bits that fall off, kept as a sticky bit for rounding
    cmp r4, #56
    movge r4, #63
    sub r4, r4, #32
    rsb lr, r4, #32
    orrs lr, r2, r3, lsl lr
    mov r2, r3, lsr r4
    orrne r2, r2, #1
    // subtract; the leading bit still set means no renormalising
    subs r0, r0, r2
    sbcs r1, r1, #0
    bmi _dsub_round_pack
    b _dsub_cancelled
    // shift b right by r4 (1..32) with a sticky low bit, then subtract
_dsub_align_short:
    rsb lr, r4, #32
    movs lr, r2, lsl lr
    rsb lr, r4, #32
    mov r2, r2, lsr r4
    orr r2, r2, r3, lsl lr
    mov r3, r3, lsr r4
    orrne r2, r2, #1
    subs r0, r0, r2
    sbcs r1, r1, r3
    bpl _dsub_cancelled
    // r2 = the 11 bits below the result; pack mantissa (leading 1 dropped), sign and exponent
_dsub_round_pack:
    movs r2, r0, lsl #21
    mov r0, r0, lsr #11
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    mov r1, r1, lsr #12
    orr r1, r1, ip, lsl #20
    // highest dropped bit clear: round down
    tst r2, #-2147483648
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    // exactly one half and even: done (ties to even)
    movs r2, r2, lsl #1
    andeqs r2, r0, #1
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    // round up
    adds r0, r0, #1
    adc r1, r1, #0
    ldmfd sp!, {r4, lr}
    bx lr
    // equal exponents: the difference is exact; 0 gives +0
_dsub_same_exponent:
    subs r0, r0, r2
    sbc r1, r1, r3
    orrs lr, r1, r0
    beq _dsub_zero
    // lr = sign, ip = exponent without it
    mov lr, ip, lsl #20
    and lr, lr, #-2147483648
    bic ip, ip, #2048
    // leading bit still set (denormal operands): pack as it is
    cmp r1, #0
    bmi _dsub_pack_top_set
    // high word empty: take the low word and lower the exponent by 32
    bne _dsub_normalise_exact
    sub ip, ip, #32
    movs r1, r0
    mov r0, #0
    bmi _dsub_pack_exact
    // normalise: shift the highest set bit up to bit 63, lowering the exponent by the shift
_dsub_normalise_exact:
    clz r4, r1
    movs r1, r1, lsl r4
    rsb r4, r4, #32
    orr r1, r1, r0, lsr r4
    rsb r4, r4, #32
    mov r0, r0, lsl r4
    sub ip, ip, r4
    // exponent still positive: a normal number
_dsub_pack_exact:
    cmp ip, #0
    bgt _dsub_pack_normal
    // otherwise a denormal: shift the mantissa down by 12 - exponent and add the sign
    rsb ip, ip, #12
    cmp ip, #32
    movge r0, r1
    movge r1, #0
    subge ip, ip, #32
    rsb r4, ip, #32
    mov r0, r0, lsr ip
    orr r0, r0, r1, lsl r4
    orr r1, lr, r1, lsr ip
    ldmfd sp!, {r4, lr}
    bx lr
    // leading bit clear means denormal: exponent one lower
_dsub_pack_top_set:
    cmp r1, #0
    subges ip, ip, #1
    // pack mantissa, sign and exponent (no rounding needed)
_dsub_pack_normal:
    mov r0, r0, lsr #11
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, ip, lsl #20
    ldmfd sp!, {r4, lr}
    bx lr
    // the leading bit was lost: lr = sign, ip = exponent; renormalise
_dsub_cancelled:
    mov lr, ip, lsl #20
    and lr, lr, #-2147483648
    bic ip, ip, #2048
    cmp r1, #0
    // high word empty: take the low word and lower the exponent by 32
    bne _dsub_normalise
    sub ip, ip, #32
    movs r1, r0
    mov r0, #0
    bmi _dsub_pack_normalised
    // shift the highest set bit up to bit 63
_dsub_normalise:
    clz r4, r1
    movs r1, r1, lsl r4
    rsb r4, r4, #32
    orr r1, r1, r0, lsr r4
    rsb r4, r4, #32
    mov r0, r0, lsl r4
    sub ip, ip, r4
    // exponent positive: add the sign and go on to rounding
_dsub_pack_normalised:
    cmp ip, #0
    orrgt ip, ip, lr, lsr #20
    bgt _dsub_round_pack
    // otherwise a denormal result
    rsb ip, ip, #12
    cmp ip, #32
    movge r0, r1
    movge r1, #0
    subge ip, ip, #32
    rsb r4, ip, #32
    mov r0, r0, lsr ip
    orr r0, r0, r1, lsl r4
    orr r1, lr, r1, lsr ip
    ldmfd sp!, {r4, lr}
    bx lr
    // a has exponent 0 or 0x7ff: lr = sign of a, then tell the two apart
_dsub_a_special:
    cmp ip, #2048
    movge lr, #-2147483648
    movlt lr, #0
    bics ip, ip, #2048
    // exponent 0
    beq _dsub_a_exponent_zero
    // a is infinity or NaN: any mantissa bit set means NaN
    orrs r4, r0, r1, lsl #1
    bne _dsub_nan_b
    // a infinity: unpack b; a finite b gives infinity
    mov r4, r3, lsr #20
    mov r3, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    movs r4, r4, lsl #21
    beq _dsub_infinity
    cmn r4, #2097152
    bne _dsub_infinity
    // b infinity too: infinity minus infinity is NaN; b NaN is NaN
    orrs r4, r2, r3, lsl #1
    beq _dsub_nan_infinities
    b _dsub_nan_b
    // b has exponent 0 (or, coming from the denormal path, 0x7ff): lr = sign, strip the sign from both exponents
_dsub_b_exponent_zero:
    cmp r4, #2048
    movge lr, #-2147483648
    movlt lr, #0
    bic ip, ip, #2048
    bics r4, r4, #2048
    // b zero or denormal
    beq _dsub_b_zero_or_denormal
    // b infinity or NaN
    orrs r4, r2, r3, lsl #1
    bne _dsub_nan_b
    b _dsub_infinity
    // a has exponent 0: zero if the mantissa is 0
_dsub_a_exponent_zero:
    orrs r4, r0, r1, lsl #1
    beq _dsub_a_zero
    // a is denormal: exponent 1, no leading 1; then unpack b
    mov ip, #1
    bic r1, r1, #-2147483648
    mov r4, r3, lsr #20
    mov r3, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    // b has exponent 0 or 0x7ff: r4 gets the sign back and b is handled above
    movs r4, r4, lsl #21
    cmnne r4, #2097152
    mov r4, r4, lsr #21
    orr r4, r4, lr, lsr #20
    beq _dsub_b_exponent_zero
    // b normal: set its leading 1, put the sign back in a's exponent and align
    orr r3, r3, #-2147483648
    orr ip, ip, lr, lsr #20
    b _dsub_align
    // a is zero: unpack b
_dsub_a_zero:
    mov ip, r3, lsr #20
    mov r1, r3, lsl #11
    orr r1, r1, r2, lsr #21
    mov r0, r2, lsl #11
    movs r4, ip, lsl #21
    // b zero or denormal
    beq _dsub_both_exponent_zero
    cmn r4, #2097152
    // b finite: return b
    bne _dsub_return_b
    // b NaN gives NaN, b infinity gives infinity
    orrs r4, r0, r1, lsl #1
    bne _dsub_nan
    b _dsub_infinity
    // a zero, b exponent 0: b zero gives +0, a denormal b is returned
_dsub_both_exponent_zero:
    orrs r4, r0, r1, lsl #1
    beq _dsub_zero
    b _dsub_return_b
    // b has exponent 0: b zero returns a
_dsub_b_zero_or_denormal:
    orrs r4, r2, r3, lsl #1
    beq _dsub_return_a
    // b denormal: exponent 1, no leading 1, put the signs back and align
    mov r4, #1
    bic r3, r3, #-2147483648
    orr ip, ip, lr, lsr #20
    orr r4, r4, lr, lsr #20
    b _dsub_align
    // return b (r3:r2, which carries the result's sign)
_dsub_return_b:
    mov r1, r3
    mov r0, r2
    ldmfd sp!, {r4, lr}
    bx lr
    // b is zero: repack and return a
_dsub_return_a:
    cmp r1, #0
    subges ip, ip, #1
    mov r0, r0, lsr #11
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, ip, lsl #20
    ldmfd sp!, {r4, lr}
    bx lr
    // infinity with the sign in lr
_dsub_infinity:
    ldr r1, _dsub_infinity_high_word
    orr r1, lr, r1
    mov r0, #0
    ldmfd sp!, {r4, lr}
    bx lr
    // NaN (the move into r1 is overwritten)
_dsub_nan_b:
    mov r1, r3
    // NaN: 0x7fffffffffffffff
_dsub_nan:
    mvn r0, #0
    bic r1, r0, #-2147483648
    ldmfd sp!, {r4, lr}
    bx lr
    // infinity minus infinity: NaN
_dsub_nan_infinities:
    mvn r0, #0
    bic r1, r0, #-2147483648
    ldmfd sp!, {r4, lr}
    bx lr
    // +0
_dsub_zero:
    mov r1, #0
    mov r0, #0
    ldmfd sp!, {r4, lr}
    bx lr
    // high word of +infinity
_dsub_infinity_high_word:
    .word 0x7ff00000
    .size _dsub, . - _dsub

// Float addition: a (r0) + b (r1), rounded to nearest with ties to even, result in r0.
    .global _fadd
    .type _fadd, @function
_fadd:
    // signs differ: flip b's sign and join _fsub
    eors r2, r0, r1
    eormi r1, r1, #-2147483648
    bmi _fsub+0xc
    // _fsub joins here when the signs differ (b already negated)
    // put the operand of larger magnitude in r0 (the signs are equal here)
    subs ip, r0, r1
    subcc r0, r0, ip
    addcc r1, r1, ip
    // unpack a: r3 = sign and exponent, r0 = mantissa left-aligned with the leading 1 (r2 = that bit)
    mov r2, #-2147483648
    mov r3, r0, lsr #23
    orr r0, r2, r0, lsl #8
    // exponent of a 0 (zero, denormal) or 255 (infinity, NaN)
    ands ip, r3, #255
    cmpne ip, #255
    beq _fadd_a_special
    // unpack b the same way: ip = sign and exponent
    mov ip, r1, lsr #23
    orr r1, r2, r1, lsl #8
    ands r2, ip, #255
    // exponent of b is 0
    beq _fadd_b_exponent_zero
    // ip = exponent difference; shift b right by it, keeping a sticky bit for what falls off
_fadd_align:
    subs ip, r3, ip
    beq _fadd_add
    rsb r2, ip, #32
    movs r2, r1, lsl r2
    mov r1, r1, lsr ip
    orrne r1, r1, #1
    // add the mantissas; no carry out: the exponent stands
_fadd_add:
    adds r0, r0, r1
    bcc _fadd_round_pack
    // carry out: shift right one bit (keeping the sticky bit) and raise the exponent
    and r1, r0, #1
    orr r0, r1, r0, rrx
    add r3, r3, #1
    and r2, r3, #255
    cmp r2, #255
    // exponent reached 255: overflow
    beq _fadd_overflow
    // r1 = the 8 bits below the result; pack mantissa (leading 1 dropped), sign and exponent
_fadd_round_pack:
    ands r1, r0, #255
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r3, lsl #23
    // highest dropped bit clear: round down
    tst r1, #128
    bxeq lr
    // above one half, or exactly one half with an odd result: round up
    ands r1, r1, #127
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
    // a has exponent 0 or 255: r2 = sign, then tell the two apart
_fadd_a_special:
    cmp r3, #256
    movge r2, #-2147483648
    movlt r2, #0
    ands r3, r3, #255
    beq _fadd_a_exponent_zero
    // a is infinity or NaN: any mantissa bit set means NaN
    movs r0, r0, lsl #1
    bne _fadd_nan
    // unpack b: with a finite b or a second infinity of the same sign the result is infinity, with a NaN b it is NaN
    mov ip, r1, lsr #23
    mov r1, r1, lsl #9
    ands ip, ip, #255
    beq _fadd_infinity
    cmp ip, #255
    blt _fadd_infinity
    cmp r1, #0
    beq _fadd_infinity
    b _fadd_nan
    // b has exponent 0 while a is normal: r2 = sign
_fadd_b_exponent_zero:
    cmp r3, #256
    movge r2, #-2147483648
    movlt r2, #0
    and r3, r3, #255
    ands ip, ip, #255
    beq _fadd_b_zero_or_denormal
    // b infinity or NaN against a denormal a: mantissa bits mean NaN, else infinity
_fadd_b_not_finite:
    movs r1, r1, lsl #1
    bne _fadd_nan
    b _fadd_infinity
    // a has exponent 0: zero if the mantissa is 0
_fadd_a_exponent_zero:
    movs r0, r0, lsl #1
    beq _fadd_a_zero
    // a is denormal: exponent 1, no leading 1; then unpack b
    mov r3, #1
    mov r0, r0, lsr #1
    mov ip, r1, lsr #23
    mov r1, r1, lsl #8
    ands ip, ip, #255
    beq _fadd_b_zero_or_denormal
    cmp ip, #255
    beq _fadd_b_not_finite
    // b normal: set its leading 1, put the sign back in both exponents and align
    orr r1, r1, #-2147483648
    orr r3, r3, r2, lsr #23
    orr ip, ip, r2, lsr #23
    b _fadd_align
    // a is zero: unpack b
_fadd_a_zero:
    mov r3, r1, lsr #23
    mov r0, r1, lsl #9
    ands r3, r3, #255
    // b zero, denormal or finite: return b
    beq _fadd_return_b
    cmp r3, #255
    blt _fadd_return_b
    // b infinity or NaN
    cmp r0, #0
    beq _fadd_infinity
    b _fadd_nan_b
    // b has exponent 0: b zero returns a
_fadd_b_zero_or_denormal:
    movs r1, r1, lsl #1
    beq _fadd_return_a
    // b denormal: exponent 1, no leading 1, signs back into both exponents
    mov r1, r1, lsr #1
    mov ip, #1
    orr r3, r3, r2, lsr #23
    orr ip, ip, r2, lsr #23
    cmp r0, #0
    // a normal: align as usual
    bmi _fadd_align
    // both denormal: add directly; a carry raises the exponent
    adds r0, r0, r1
    bcc _fadd_pack_denormal_sum
    and r1, r0, #1
    orr r0, r1, r0, rrx
    add ip, ip, #1
    // leading bit clear: still denormal (exponent 0); pack and round
_fadd_pack_denormal_sum:
    cmp r0, #0
    subge ip, ip, #1
    ands r1, r0, #255
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, ip, lsl #23
    bxeq lr
    tst r1, #128
    bxeq lr
    ands r1, r1, #127
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
    // return b
_fadd_return_b:
    mov r0, r1
    bx lr
    // b is zero: repack a (a clear leading bit means denormal)
_fadd_return_a:
    cmp r0, #0
    subges r3, r3, #1
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
    // infinity with the sum's sign
_fadd_overflow:
    cmp r3, #256
    movge r2, #-2147483648
    movlt r2, #0
    mov r0, #-16777216
    orr r0, r2, r0, lsr #1
    bx lr
    // NaN: 0x7fffffff
_fadd_nan_b:
    mvn r0, #-2147483648
    bx lr
    // infinity with the sign in r2
_fadd_infinity:
    mov r0, #-16777216
    orr r0, r2, r0, lsr #1
    bx lr
    // NaN: 0x7fffffff
_fadd_nan:
    mvn r0, #-2147483648
    bx lr
    .size _fadd, . - _fadd
