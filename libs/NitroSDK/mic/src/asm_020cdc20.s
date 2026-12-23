    .text
    .extern micWork
    .arm

// Spins while the first word of the work block is 1.
    .global WaitMicRequestDone
    .type WaitMicRequestDone, @function
WaitMicRequestDone:
    // ip = address of the work block
    ldr ip, WaitMicRequestDone_work
WaitMicRequestDone_wait:
    // read the word again each pass; 1 means still busy
    ldr r0, [ip]
    cmp r0, #1
    beq WaitMicRequestDone_wait
    // the word is no longer 1
    bx lr
WaitMicRequestDone_work:
    // the work block
    .word micWork
    .size WaitMicRequestDone, . - WaitMicRequestDone
