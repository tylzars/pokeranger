    .text
    .arm


// Copies r2 bytes from r0 to r1, a word at a time.
    .global MIi_CpuCopy32
    .type MIi_CpuCopy32, @function
MIi_CpuCopy32:
    // ip = end of the output
    add ip, r1, r2
MIi_CpuCopy32_loop:
    // below the end: move one word, step both pointers
    cmp r1, ip
    ldmltia r0!, {r2}
    stmltia r1!, {r2}
    blt MIi_CpuCopy32_loop
    bx lr
    .size MIi_CpuCopy32, . - MIi_CpuCopy32

// Fills r2 bytes at r1 with the word r0, 32 bytes at a time, then the rest a word at a time.
    .global MIi_CpuClearFast
    .type MIi_CpuClearFast, @function
MIi_CpuClearFast:
    // save the registers that hold the copies of the word
    stmfd sp!, {r4, r5, r6, r7, r8, r9}
    // r9 = end; ip = end of the whole 32-byte blocks
    add r9, r1, r2
    mov ip, r2, lsr #5
    add ip, r1, ip, lsl #5
    // eight copies of the word: r0 and r2 to r8
    mov r2, r0
    mov r3, r2
    mov r4, r2
    mov r5, r2
    mov r6, r2
    mov r7, r2
    mov r8, r2
MIi_CpuClearFast_blocks:
    // whole blocks: eight words at a time
    cmp r1, ip
    stmltia r1!, {r0, r2, r3, r4, r5, r6, r7, r8}
    blt MIi_CpuClearFast_blocks
MIi_CpuClearFast_words:
    // rest: one word at a time
    cmp r1, r9
    stmltia r1!, {r0}
    blt MIi_CpuClearFast_words
    // done
    ldmfd sp!, {r4, r5, r6, r7, r8, r9}
    bx lr
    .size MIi_CpuClearFast, . - MIi_CpuClearFast
