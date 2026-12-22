    .text
    .arm

// Fills r2 bytes from r1 upwards with the word in r0.
    .global func_020c87c4
    .type func_020c87c4, @function
func_020c87c4:
    // ip = end of the destination
    add ip, r1, r2
func_020c87c4_next_word:
    // store words while r1 is below the end (signed compare)
    cmp r1, ip
    stmltia r1!, {r0}
    blt func_020c87c4_next_word
    // done
    bx lr
    .size func_020c87c4, . - func_020c87c4
