    .text
    .arm

// Returns the bit number of the highest set bit of r0, -1 when r0 is 0.
    .global _Z19func_ov011_020fb024j
    .type _Z19func_ov011_020fb024j, @function
_Z19func_ov011_020fb024j:
    // count the leading zeros (32 for 0)
    clz r0, r0
    // bit number = 31 - leading zeros
    rsb r0, r0, #31
    bx lr
    .size _Z19func_ov011_020fb024j, . - _Z19func_ov011_020fb024j
