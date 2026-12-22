    .text
    .arm

// Returns the bit number of the highest set bit of r0, -1 when r0 is 0.
    .global func_ov011_020fb024
    .type func_ov011_020fb024, @function
func_ov011_020fb024:
    // count the leading zeros (32 for 0)
    clz r0, r0
    // bit number = 31 - leading zeros
    rsb r0, r0, #31
    bx lr
    .size func_ov011_020fb024, . - func_ov011_020fb024
