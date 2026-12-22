    .text
    .extern _fadd
    .arm

// Float multiplication: a (r0) * b (r1), rounded to nearest with ties to even, result in r0.
    .global _fmul
    .type _fmul, @function
_fmul:
    // r2 = sign of the product
    eor r2, r0, r1
    and r2, r2, #-2147483648
    // unpack a: r3 = exponent, r0 = mantissa left-aligned
    mov ip, #255
    ands r3, ip, r0, lsr #23
    mov r0, r0, lsl #8
    // exponent of a 0 (zero, denormal) or 255 (infinity, NaN)
    cmpne r3, #255
    beq _fmul_a_special
    // set a's leading 1; unpack b into ip and r1
    orr r0, r0, #-2147483648
    ands ip, ip, r1, lsr #23
    mov r1, r1, lsl #8
    // exponent of b is 0 or 255
    cmpne ip, #255
    beq _fmul_b_special
    // set b's leading 1
    orr r1, r1, #-2147483648
    // sum of the exponents; 64-bit product of the mantissas, the low word in r1
_fmul_multiply:
    add ip, r3, ip
    umull r1, r3, r0, r1
    // bit 63 clear: shift left one and lower the exponent
    movs r0, r3
    addpl r0, r0, r0
    subpl ip, ip, #1
    // subtract the bias: below 0 is a denormal result or underflow, 254 or more overflows
    subs ip, ip, #127
    bmi _fmul_underflow
    cmp ip, #254
    bge _fmul_overflow
    // r3 = the 8 bits below the result; pack sign, mantissa and exponent (the leading 1 adds the last 1 to the exponent)
    ands r3, r0, #255
    orr r0, r2, r0, lsr #8
    add r0, r0, ip, lsl #23
    // highest dropped bit clear: round down
    tst r3, #128
    bxeq lr
    // round up if anything else was dropped or the result is odd (ties to even)
    orrs r1, r1, r3, lsl #25
    andeqs r3, r0, #1
    addne r0, r0, #1
    bx lr
    // a has exponent 0 or 255
_fmul_a_special:
    cmp r3, #0
    beq _fmul_a_exponent_zero
    // a infinity or NaN: any mantissa bit set means NaN
    movs r0, r0, lsl #1
    bne _fmul_nan
    // a infinity: unpack b
    mov ip, r1, lsr #23
    mov r1, r1, lsl #9
    ands ip, ip, #255
    beq _fmul_inf_times_small
    cmp ip, #255
    blt _fmul_infinity
    // b infinity gives infinity, b NaN gives NaN
    cmp r1, #0
    beq _fmul_infinity
    b _fmul_nan
    // a infinity, b exponent 0: infinity times zero is NaN, otherwise infinity
_fmul_inf_times_small:
    cmp r1, #0
    beq _fmul_nan_inf_zero
    b _fmul_infinity
    // b has exponent 0 or 255 (a is normal)
_fmul_b_special:
    cmp ip, #0
    beq _fmul_b_exponent_zero
    // b mantissa bits mean NaN, else infinity
_fmul_b_not_finite:
    movs r1, r1, lsl #1
    bne _fmul_nan
    b _fmul_infinity
    // a has exponent 0: zero if the mantissa is 0
_fmul_a_exponent_zero:
    movs r0, r0, lsl #1
    beq _fmul_a_zero
    // denormal a: normalise it, the exponent becomes 1 - shift
    mov r0, r0, lsr #1
    clz r3, r0
    movs r0, r0, lsl r3
    rsb r3, r3, #1
    // unpack b
    mov ip, r1, lsr #23
    mov r1, r1, lsl #8
    ands ip, ip, #255
    beq _fmul_b_exponent_zero
    cmp ip, #255
    beq _fmul_b_not_finite
    orr r1, r1, #-2147483648
    b _fmul_multiply
    // a is zero: unpack b
_fmul_a_zero:
    mov ip, r1, lsr #23
    mov r1, r1, lsl #9
    ands ip, ip, #255
    // b finite (zero, denormal or normal): signed zero
    beq _fmul_zero
    cmp ip, #255
    blt _fmul_zero
    // b infinity: zero times infinity is NaN; b NaN: NaN
    cmp r1, #0
    beq _fmul_nan_inf_zero
    b _fmul_nan
    // b has exponent 0: zero gives signed zero, a denormal is normalised
_fmul_b_exponent_zero:
    movs r1, r1, lsl #1
    beq _fmul_zero
    mov r1, r1, lsr #1
    clz ip, r1
    movs r1, r1, lsl ip
    rsb ip, ip, #1
    b _fmul_multiply
    // below the normal range: -24 is around half the smallest denormal; lower is zero
_fmul_underflow:
    cmn ip, #24
    beq _fmul_half_smallest
    bmi _fmul_zero_underflow
    // keep a sticky bit from the low word, r3 = mantissa before shifting
    cmp r1, #0
    orrne r0, r0, #1
    mov r3, r0
    // shift into denormal position and add the sign
    mov r0, r0, lsr #8
    rsb ip, ip, #0
    orr r0, r2, r0, lsr ip
    rsb ip, ip, #24
    // r1 = the bits shifted out, top-aligned
    movs r1, r3, lsl ip
    // exact, or below one half: done
    bxeq lr
    tst r1, #-2147483648
    bxeq lr
    // round up if above one half or the result is odd
    movs r1, r1, lsl #1
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
    // exponent -24: the mantissa without its leading bit says whether it is above one half
_fmul_half_smallest:
    mov r0, r0, lsl #1
    b _fmul_round_to_smallest
    // infinity with the product's sign
_fmul_infinity:
    mov r0, #-16777216
    orr r0, r2, r0, lsr #1
    bx lr
    // NaN: 0x7fffffff
_fmul_nan:
    mvn r0, #-2147483648
    bx lr
    // infinity times zero: NaN
_fmul_nan_inf_zero:
    mvn r0, #-2147483648
    bx lr
    // overflow: infinity
_fmul_overflow:
    mov r0, #-16777216
    orr r0, r2, r0, lsr #1
    bx lr
    // above one half rounds up to the smallest denormal, exactly one half to zero
_fmul_round_to_smallest:
    movs r1, r0
    mov r0, r2
    addne r0, r0, #1
    bx lr
    // underflow: signed zero
_fmul_zero_underflow:
    mov r0, r2
    bx lr
    // signed zero
_fmul_zero:
    mov r0, r2
    bx lr
    .size _fmul, . - _fmul
    // swaps r0 and r1 and runs on into _fsub: b - a
    eor r0, r0, r1
    eor r1, r0, r1
    eor r0, r0, r1

// Float subtraction: a (r0) - b (r1), rounded to nearest with ties to even, result in r0.
    .global _fsub
    .type _fsub, @function
_fsub:
    // signs differ: flip b's sign and join _fadd
    eors r2, r0, r1
    eormi r1, r1, #-2147483648
    bmi _fadd+0xc
    // _fadd joins here when the signs differ (b already negated)
    // put the operand of larger magnitude in r0; swapping also flips the result's sign (bit 31 of the difference)
    subs ip, r0, r1
    eorcc ip, ip, #-2147483648
    subcc r0, r0, ip
    addcc r1, r1, ip
    // unpack a: r3 = sign and exponent, r0 = mantissa left-aligned with the leading 1 (r2 = that bit)
    mov r2, #-2147483648
    mov r3, r0, lsr #23
    orr r0, r2, r0, lsl #8
    // exponent of a 0 (zero, denormal) or 255 (infinity, NaN)
    ands ip, r3, #255
    cmpne ip, #255
    beq _fsub_a_special
    // unpack b the same way: ip = sign and exponent
    mov ip, r1, lsr #23
    orr r1, r2, r1, lsl #8
    // exponent of b is 0
    ands r2, ip, #255
    beq _fsub_b_exponent_zero
    // ip = exponent difference; equal exponents need no shift
_fsub_align:
    subs ip, r3, ip
    beq _fsub_same_exponent
    // shift b right with a sticky bit and subtract; a lost leading bit needs renormalising
    rsb r2, ip, #32
    movs r2, r1, lsl r2
    mov r1, r1, lsr ip
    orrne r1, r1, #1
    subs r0, r0, r1
    bpl _fsub_cancelled
    // leading bit kept: pack and round at the same exponent
    ands r1, r0, #255
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r3, lsl #23
    tst r1, #128
    bxeq lr
    ands r1, r1, #127
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
    // equal exponents: the difference is exact; 0 gives +0
_fsub_same_exponent:
    subs r0, r0, r1
    beq _fsub_zero
    // r2 = sign, r3 = exponent without it
    mov r2, r3, lsl #23
    and r2, r2, #-2147483648
    bic r3, r3, #256
    // normalise, lowering the exponent by the shift
    clz ip, r0
    movs r0, r0, lsl ip
    sub r3, r3, ip
    // exponent not positive: denormal result
    cmp r3, #0
    bgt _fsub_pack_exact
    rsb r3, r3, #9
    orr r0, r2, r0, lsr r3
    bx lr
    // pack sign, mantissa and exponent
_fsub_pack_exact:
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
    // leading bit lost: r2 = sign, normalise and lower the exponent
_fsub_cancelled:
    mov r2, r3, lsl #23
    and r2, r2, #-2147483648
    bic r3, r3, #256
    clz ip, r0
    movs r0, r0, lsl ip
    sub r3, r3, ip
    // exponent not positive: denormal result
    cmp r3, #0
    bgt _fsub_round_pack
    rsb r3, r3, #9
    orr r0, r2, r0, lsr r3
    bx lr
    // r1 = the 8 bits below the result; pack sign, mantissa and exponent
_fsub_round_pack:
    ands r1, r0, #255
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bxeq lr
    // highest dropped bit clear: round down
    tst r1, #128
    bxeq lr
    // above one half, or exactly one half with an odd result: round up
    ands r1, r1, #127
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
    // a has exponent 0 or 255: r2 = sign, then tell the two apart
_fsub_a_special:
    cmp r3, #256
    movge r2, #-2147483648
    movlt r2, #0
    ands r3, r3, #255
    beq _fsub_a_exponent_zero
    // a infinity or NaN: any mantissa bit set means NaN
    movs r0, r0, lsl #1
    bne _fsub_nan
    // unpack b: finite b gives infinity, infinity minus infinity or a NaN b gives NaN
    mov ip, r1, lsr #23
    mov r1, r1, lsl #9
    ands ip, ip, #255
    beq _fsub_infinity
    cmp ip, #255
    blt _fsub_infinity
    cmp r1, #0
    beq _fsub_nan_infinities
    b _fsub_nan
    // b has exponent 0 while a is normal: r2 = sign
_fsub_b_exponent_zero:
    cmp ip, #256
    movge r2, #-2147483648
    movlt r2, #0
    and r3, r3, #255
    ands ip, ip, #255
    beq _fsub_b_zero_or_denormal
    // b infinity or NaN against a denormal a: mantissa bits mean NaN, else infinity of the other sign
_fsub_b_not_finite:
    eor r2, r2, #-2147483648
    movs r1, r1, lsl #1
    bne _fsub_nan
    b _fsub_infinity
    // a has exponent 0: zero if the mantissa is 0
_fsub_a_exponent_zero:
    movs r0, r0, lsl #1
    beq _fsub_a_zero
    // a denormal: exponent 1, no leading 1; then unpack b
    mov r0, r0, lsr #1
    mov r3, #1
    mov ip, r1, lsr #23
    mov r1, r1, lsl #8
    ands ip, ip, #255
    beq _fsub_b_zero_or_denormal
    cmp ip, #255
    beq _fsub_b_not_finite
    // b normal: set its leading 1, put the sign back in both exponents and align
    orr r1, r1, #-2147483648
    orr r3, r3, r2, lsr #23
    orr ip, ip, r2, lsr #23
    b _fsub_align
    // a is zero: unpack b
_fsub_a_zero:
    mov r3, r1, lsr #23
    mov r0, r1, lsl #9
    ands r2, r3, #255
    // b zero or denormal
    beq _fsub_a_zero_b_small
    // b finite: return b
    cmp r2, #255
    blt _fsub_return_b
    // b NaN gives NaN, b infinity gives infinity
    cmp r0, #0
    bne _fsub_nan_b
    b _fsub_infinity
    // a zero, b exponent 0: both zero gives +0, else return b
_fsub_a_zero_b_small:
    cmp r0, #0
    beq _fsub_zero
    b _fsub_return_b
    // b has exponent 0: b zero returns a
_fsub_b_zero_or_denormal:
    movs r1, r1, lsl #1
    beq _fsub_return_a
    // b denormal: exponent 1, no leading 1, signs back into both exponents
    mov r1, r1, lsr #1
    mov ip, #1
    orr ip, ip, r2, lsr #23
    orr r3, r3, r2, lsr #23
    b _fsub_align
    // return b
_fsub_return_b:
    mov r0, r1
    bx lr
    // b is zero: repack a (a clear leading bit means denormal)
_fsub_return_a:
    cmp r0, #0
    subges r3, r3, #1
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
    // +0
_fsub_zero:
    mov r0, #0
    bx lr
    // never reached: no branch leads here
    cmp r0, #0
    subges r3, r3, #1
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
    // NaN: 0x7fffffff
_fsub_nan_b:
    mvn r0, #-2147483648
    bx lr
    // infinity with the sign in r2
_fsub_infinity:
    mov r0, #-16777216
    orr r0, r2, r0, lsr #1
    bx lr
    // NaN: 0x7fffffff
_fsub_nan:
    mvn r0, #-2147483648
    bx lr
    // infinity minus infinity: NaN
_fsub_nan_infinities:
    mvn r0, #-2147483648
    bx lr
    .size _fsub, . - _fsub
