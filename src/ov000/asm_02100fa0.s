    .text
    .arm

// Returns the bit number of the highest set bit of r0, -1 when r0 is 0.
    .global func_ov000_02100fa0
    .type func_ov000_02100fa0, @function
func_ov000_02100fa0:
    // count the leading zeros (32 for 0)
    clz r0, r0
    // bit number = 31 - leading zeros
    rsb r0, r0, #31
    bx lr
    .size func_ov000_02100fa0, . - func_ov000_02100fa0
