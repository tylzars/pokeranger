    .text
    .arm

// Atomic exchange: stores r0 at the word [r1] and returns the word that was there, in one bus operation.
    .global MI_SwapWord
    .type MI_SwapWord, @function
MI_SwapWord:
    // r0 = old [r1], [r1] = r0
    swp r0, r0, [r1]
    bx lr
    .size MI_SwapWord, . - MI_SwapWord
