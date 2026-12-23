    .text
    .arm
    .extern _fadd

    // swaps r0 and r1 and runs on into _fdiv: b / a
    eor r0, r0, r1
    eor r1, r0, r1
    eor r0, r0, r1

// Float division: a (r0) / b (r1), rounded to nearest with ties to even, result in r0.
    .global _fdiv
    .type _fdiv, @function
_fdiv:
    stmfd sp!, {lr}
    mov ip, #255
    // r3 = exponent of a; 0 (zero, denormal) or 255 (infinity, NaN) is special
    ands r3, ip, r0, lsr #23
    cmpne r3, #255
    beq _fdiv_a_special
    // ip = exponent of b, the same test
    ands ip, ip, r1, lsr #23
    cmpne ip, #255
    beq _fdiv_b_special
    // set the leading 1 of both; r2 = mantissa of a, lr = mantissa of b
    orr r1, r1, #8388608
    orr r0, r0, #8388608
    bic r2, r0, #-16777216
    bic lr, r1, #-16777216
    // make a's mantissa at least b's, so the quotient is in [1, 2)
_fdiv_divide:
    cmp r2, lr
    movcc r2, r2, lsl #1
    subcc r3, r3, #1
    // N = sign of the quotient, kept for later
    teq r0, r1
    // r0 = table base: the index lr >> 15 runs from 256 to 511, so this points 256 bytes before the table
    sub r0, pc, #148
    // r1 = first estimate of 1/b from the table
    ldrb r1, [r0, lr, lsr #15]
    // Newton steps refine the reciprocal with -b
    rsb lr, lr, #0
    mov r0, lr, asr #1
    mul r0, r1, r0
    add r0, r0, #-2147483648
    mov r0, r0, lsr #6
    mul r0, r1, r0
    mov r0, r0, lsr #14
    mul r1, lr, r0
    sub ip, r3, ip
    mov r1, r1, lsr #12
    mul r1, r0, r1
    mov r0, r0, lsl #14
    add r0, r0, r1, lsr #15
    // r0 = a mantissa times reciprocal (high word), r1 = the fraction below it
    umull r1, r0, r2, r0
    // r3 = the quotient before sign and exponent
    mov r3, r0
    orrmi r0, r0, #-2147483648
    // exponent = ea - eb (subtracted above) + bias - 1: the leading 1 adds the last 1
    adds ip, ip, #126
    // below the normal range
    bmi _fdiv_underflow
    // overflow
    cmp ip, #254
    bge _fdiv_overflow
    // pack the exponent
    add r0, r0, ip, lsl #23
    // fraction close to one half from below: the estimate cannot decide, check with a multiply
    mov ip, r1, lsr #28
    cmp ip, #7
    beq _fdiv_check_half
    // otherwise round by the top fraction bit
    add r0, r0, r1, lsr #31
    ldmfd sp!, {lr}
    bx lr
    // reciprocal table: 256 bytes of first estimates of 1/b, one per value of b's top 9 mantissa bits (read above)
    .global ReciprocalEstimates
ReciprocalEstimates:
    .byte 255, 255, 254, 253, 252, 251, 250, 249, 248, 247, 246, 245, 244, 243, 242, 241
    .byte 240, 240, 239, 238, 237, 236, 235, 234, 234, 233, 232, 231, 230, 230, 229, 228
    .byte 227, 226, 226, 225, 224, 223, 223, 222, 221, 220, 220, 219, 218, 217, 217, 216
    .byte 215, 215, 214, 213, 212, 212, 211, 210, 210, 209, 208, 208, 207, 206, 206, 205
    .byte 204, 204, 203, 203, 202, 201, 201, 200, 200, 199, 198, 198, 197, 197, 196, 195
    .byte 195, 194, 194, 193, 192, 192, 191, 191, 190, 190, 189, 189, 188, 188, 187, 186
    .byte 186, 185, 185, 184, 184, 183, 183, 182, 182, 181, 181, 180, 180, 179, 179, 178
    .byte 178, 177, 177, 176, 176, 175, 175, 175, 174, 174, 173, 173, 172, 172, 171, 171
    .byte 170, 170, 170, 169, 169, 168, 168, 167, 167, 167, 166, 166, 165, 165, 164, 164
    .byte 164, 163, 163, 162, 162, 162, 161, 161, 160, 160, 160, 159, 159, 158, 158, 158
    .byte 157, 157, 157, 156, 156, 155, 155, 155, 154, 154, 154, 153, 153, 153, 152, 152
    .byte 152, 151, 151, 150, 150, 150, 149, 149, 149, 148, 148, 148, 147, 147, 147, 146
    .byte 146, 146, 145, 145, 145, 145, 144, 144, 144, 143, 143, 143, 142, 142, 142, 141
    .byte 141, 141, 140, 140, 140, 140, 139, 139, 139, 138, 138, 138, 138, 137, 137, 137
    .byte 136, 136, 136, 136, 135, 135, 135, 134, 134, 134, 134, 133, 133, 133, 133, 132
    .byte 132, 132, 131, 131, 131, 131, 130, 130, 130, 130, 129, 129, 129, 129, 128, 128
    // b times (2q + 1) against a shifted: below means the true quotient is above q + one half, so round up
_fdiv_check_half:
    mov r1, r3, lsl #1
    add r1, r1, #1
    rsb lr, lr, #0
    mul r1, lr, r1
    cmp r1, r2, lsl #24
    addmi r0, r0, #1
    ldmfd sp!, {lr}
    bx lr
    // a has exponent 0 or 255: lr = sign of the quotient
_fdiv_a_special:
    eor lr, r0, r1
    and lr, lr, #-2147483648
    cmp r3, #0
    // exponent 0
    beq _fdiv_a_exponent_zero
    // a infinity or NaN: mantissa bits mean NaN
    movs r0, r0, lsl #9
    bne _fdiv_nan
    // unpack b: finite b gives infinity, infinity / infinity and a NaN b give NaN
    mov ip, r1, lsr #23
    mov r1, r1, lsl #9
    ands ip, ip, #255
    beq _fdiv_infinity
    cmp ip, #255
    blt _fdiv_infinity
    cmp r1, #0
    beq _fdiv_nan_zero_or_inf
    b _fdiv_nan_b
    // b has exponent 0 or 255 (a is normal): lr = sign
_fdiv_b_special:
    eor lr, r0, r1
    and lr, lr, #-2147483648
    cmp ip, #0
    beq _fdiv_b_exponent_zero
    // b mantissa bits mean NaN, else finite / infinity is signed zero
_fdiv_b_not_finite:
    movs r1, r1, lsl #9
    bne _fdiv_nan_b
    b _fdiv_zero
    // a has exponent 0: zero if the mantissa is 0
_fdiv_a_exponent_zero:
    movs r2, r0, lsl #9
    beq _fdiv_a_zero
    // a denormal: normalise it, r3 = minus the shift
    clz r3, r2
    movs r2, r2, lsl r3
    rsb r3, r3, #0
    mov r2, r2, lsr #8
    ands ip, ip, r1, lsr #23
    // b exponent 0, or infinity/NaN
    beq _fdiv_both_denormal
    cmp ip, #255
    beq _fdiv_b_not_finite
    // b normal: set its leading 1 and divide
    orr r1, r1, #8388608
    bic lr, r1, #-16777216
    b _fdiv_divide
    // a is zero: unpack b
_fdiv_a_zero:
    mov ip, r1, lsr #23
    mov r1, r1, lsl #9
    ands ip, ip, #255
    beq _fdiv_zero_over_small
    // 0 / finite is signed zero, 0 / infinity too, 0 / NaN is NaN
    cmp ip, #255
    blt _fdiv_zero
    cmp r1, #0
    beq _fdiv_zero
    b _fdiv_nan_b
    // b has exponent 0: 0/0 is NaN, else signed zero
_fdiv_zero_over_small:
    cmp r1, #0
    beq _fdiv_nan_zero_or_inf
    b _fdiv_zero
    // b has exponent 0 while a is normal: dividing by zero gives infinity
_fdiv_b_exponent_zero:
    movs ip, r1, lsl #9
    beq _fdiv_infinity
    // b denormal: normalise it, ip = minus the shift; restore a's leading 1 and divide
    mov lr, ip
    clz ip, lr
    movs lr, lr, lsl ip
    rsb ip, ip, #0
    mov lr, lr, lsr #8
    orr r0, r0, #8388608
    bic r2, r0, #-16777216
    b _fdiv_divide
    // both denormal (a is already normalised): a zero b gives infinity, else normalise b and divide
_fdiv_both_denormal:
    movs ip, r1, lsl #9
    beq _fdiv_infinity
    mov lr, ip
    clz ip, lr
    movs lr, lr, lsl ip
    rsb ip, ip, #0
    mov lr, lr, lsr #8
    b _fdiv_divide
    // below the normal range: -24 is around half the smallest denormal; lower is signed zero
_fdiv_underflow:
    and r0, r0, #-2147483648
    cmn ip, #24
    beq _fdiv_half_smallest
    bmi _fdiv_zero_underflow
    // shift the quotient down into denormal position, keeping the sign
    add r1, ip, #23
    mov r2, r2, lsl r1
    rsb ip, ip, #0
    mov r3, r3, lsr ip
    orr r0, r0, r3
    rsb lr, lr, #0
    // r1 = b times the truncated quotient, compared with a's mantissa: equal means exact
    mul r1, lr, r3
    cmp r1, r2
    ldmeqfd sp!, {lr}
    bxeq lr
    add r1, r1, lr
    // is the next quotient value still not above the true quotient
    cmp r1, r2
    beq _fdiv_round_up
    // take it if so
    addmi r0, r0, #1
    subpl r1, r1, lr
    // twice the remainder against b decides: above one half rounds up, a tie goes to even
    add r1, lr, r1, lsl #1
    cmp r1, r2, lsl #1
    and r3, r0, #1
    addmi r0, r0, #1
    addeq r0, r0, r3
    ldmfd sp!, {lr}
    bx lr
    // round up
_fdiv_round_up:
    add r0, r0, #1
    ldmfd sp!, {lr}
    bx lr
    // exponent -24: above half the smallest denormal (mantissas differ) rounds up
_fdiv_half_smallest:
    cmn r2, lr
    addne r0, r0, #1
    ldmfd sp!, {lr}
    bx lr
    // NaN (the move into r0 is overwritten)
_fdiv_nan_b:
    mov r0, r1
    b _fdiv_nan
    // infinity with the quotient's sign
_fdiv_infinity:
    mov r0, #-16777216
    orr r0, lr, r0, lsr #1
    ldmfd sp!, {lr}
    bx lr
    // NaN: 0x7fffffff
_fdiv_nan:
    mvn r0, #-2147483648
    ldmfd sp!, {lr}
    bx lr
    // 0/0 or infinity/infinity: NaN
_fdiv_nan_zero_or_inf:
    mvn r0, #-2147483648
    ldmfd sp!, {lr}
    bx lr
    // overflow: infinity with the quotient's sign
_fdiv_overflow:
    tst r0, #-2147483648
    mov r0, #-16777216
    movne r0, r0, asr #1
    moveq r0, r0, lsr #1
    ldmfd sp!, {lr}
    bx lr
    // underflow: r0 is already the signed zero
_fdiv_zero_underflow:
    ldmfd sp!, {lr}
    bx lr
    // signed zero
_fdiv_zero:
    mov r0, lr
    ldmfd sp!, {lr}
    bx lr
    .size _fdiv, . - _fdiv

// Converts the float r0 to a signed 32-bit integer (toward zero); out of range saturates.
    .global _ffix
    .type _ffix, @function
_ffix:
    // r1 = magnitude; r2 = 158 - exponent = right shift of the left-aligned mantissa (158 = 127 + 31)
    bic r1, r0, #-2147483648
    mov r2, #158
    subs r2, r2, r1, lsr #23
    // magnitude 2^31 or more, infinity or NaN
    ble _ffix_saturate
    // mantissa with its leading 1 at bit 31, shifted down (a shift of 32 or more gives 0)
    mov r1, r1, lsl #8
    orr r1, r1, #-2147483648
    cmp r0, #0
    mov r0, r1, lsr r2
    // negate for a negative value
    rsbmi r0, r0, #0
    bx lr
    // 0x7fffffff when the sign bit is clear, 0x80000000 when set
_ffix_saturate:
    mvn r0, r0, asr #31
    add r0, r0, #-2147483648
    bx lr
    .size _ffix, . - _ffix

// Unsigned 32-bit integer r0 to float (round to nearest, ties to even), result in r0.
    .global _ffltu
    .type _ffltu, @function
_ffltu:
    // 0 converts to +0.0 (the same bits)
    cmp r0, #0
    bxeq lr
    // r3 = 158 = 127 + 31: the exponent of a value whose top bit is bit 31
    mov r3, #158
    // top bit already set: no shift needed
    bmi _ffltu_normalised
    // shift the highest set bit up to bit 31 and lower the exponent by the shift
    clz ip, r0
    movs r0, r0, lsl ip
    sub r3, r3, ip
_ffltu_normalised:
    // r2 = the low 8 bits, which do not fit in the 23-bit mantissa
    ands r2, r0, #255
    // drop the leading 1 (implicit in the float) and keep the next 23 bits
    add r0, r0, r0
    mov r0, r0, lsr #9
    // put the exponent in bits 23..30
    orr r0, r0, r3, lsl #23
    // no bits dropped: exact
    bxeq lr
    // dropped part below one half (bit 7 clear): round down
    tst r2, #128
    bxeq lr
    // above one half rounds up; exactly one half rounds up only when the mantissa is odd (ties to even)
    ands r1, r2, #127
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
    .size _ffltu, . - _ffltu

// Signed 32-bit integer r0 to float (round to nearest, ties to even), result in r0.
    .global _fflt
    .type _fflt, @function
_fflt:
    // r2 = the sign bit; work on the magnitude
    ands r2, r0, #-2147483648
    rsbmi r0, r0, #0
    // 0 converts to +0.0 (the same bits)
    cmp r0, #0
    bxeq lr
    // shift the highest set bit up to bit 31; exponent = 158 (127 + 31) - shift
    clz r3, r0
    movs r0, r0, lsl r3
    rsb r3, r3, #158
    // r1 = the low 8 bits, which do not fit in the 23-bit mantissa
    ands r1, r0, #255
    // drop the leading 1 (implicit in the float), keep the next 23 bits, add the sign
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    // put the exponent in bits 23..30
    orr r0, r0, r3, lsl #23
    // no bits dropped: exact
    bxeq lr
    // dropped part below one half (bit 7 clear): round down
    tst r1, #128
    bxeq lr
    // above one half rounds up; exactly one half rounds up only when the mantissa is odd (ties to even)
    ands r3, r1, #127
    andeqs r3, r0, #1
    addne r0, r0, #1
    bx lr
    .size _fflt, . - _fflt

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
