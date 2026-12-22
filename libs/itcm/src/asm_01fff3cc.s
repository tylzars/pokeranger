    .text
    .arm

// Fills r2 bytes from r1 upwards with the word in r0.
    .global func_01fff3cc
    .type func_01fff3cc, @function
func_01fff3cc:
    // ip = end of the destination
    add ip, r1, r2
func_01fff3cc_next_word:
    // store words while r1 is below the end (signed compare)
    cmp r1, ip
    stmltia r1!, {r0}
    blt func_01fff3cc_next_word
    // done
    bx lr
    .size func_01fff3cc, . - func_01fff3cc
