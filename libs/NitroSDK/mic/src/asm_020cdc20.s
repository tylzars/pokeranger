    .text
    .extern micWork
    .arm

// Spins while the first word of the work block is 1.
    .global func_020cdc20
    .type func_020cdc20, @function
func_020cdc20:
    // ip = address of the work block
    ldr ip, func_020cdc20_work
func_020cdc20_wait:
    // read the word again each pass; 1 means still busy
    ldr r0, [ip]
    cmp r0, #1
    beq func_020cdc20_wait
    // the word is no longer 1
    bx lr
func_020cdc20_work:
    // the work block
    .word micWork
    .size func_020cdc20, . - func_020cdc20
