    .text
    .extern rtcWork
    .arm

// Spins while the first word of the work block is 1.
    .global WaitRtcRequestDone
    .type WaitRtcRequestDone, @function
WaitRtcRequestDone:
    // ip = address of the work block
    ldr ip, WaitRtcRequestDone_work
WaitRtcRequestDone_wait:
    // read the word again each pass; 1 means still busy
    ldr r0, [ip]
    cmp r0, #1
    beq WaitRtcRequestDone_wait
    // the word is no longer 1
    bx lr
WaitRtcRequestDone_work:
    // the work block
    .word rtcWork
    .size WaitRtcRequestDone, . - WaitRtcRequestDone
