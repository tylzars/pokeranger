    .text
    .arm

// Fills r2 bytes from r1 upwards with the word in r0.
    .global FillBootWords
    .type FillBootWords, @function
FillBootWords:
    // ip = end of the destination
    add ip, r1, r2
FillBootWords_next_word:
    // store words while r1 is below the end (signed compare)
    cmp r1, ip
    stmltia r1!, {r0}
    blt FillBootWords_next_word
    // done
    bx lr
    .size FillBootWords, . - FillBootWords
