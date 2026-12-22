    .text
    .extern rtcWork
    .arm

// Spins while the first word of the work block is 1.
    .global func_020cebe4
    .type func_020cebe4, @function
func_020cebe4:
    // ip = address of the work block
    ldr ip, func_020cebe4_work
func_020cebe4_wait:
    // read the word again each pass; 1 means still busy
    ldr r0, [ip]
    cmp r0, #1
    beq func_020cebe4_wait
    // the word is no longer 1
    bx lr
func_020cebe4_work:
    // the work block
    .word rtcWork
    .size func_020cebe4, . - func_020cebe4
