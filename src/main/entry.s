    .text
    .extern MIi_UncompressBackward
    .extern OS_IrqHandler
    .extern _Z14NopGameStartupv
    .extern _Z26__call_static_initializersv
    .extern OSi_IrqThreadQueue
    .extern do_autoload
    .extern NopStartup
    .extern init_cp15
    .extern main
    .arm

// Program entry: interrupts off, CP15 setup, the mode stacks, memory clears, decompression and autoload, the
//   bss clear, the interrupt handler address, then main.
    .global Entry
    .type Entry, @function
Entry:
    // 0x04000208 (interrupt master enable) = 0x04000000, bit 0 clear: interrupts off
    mov ip, #67108864
    str ip, [ip, #520]
    // protection unit, caches and TCMs
    bl init_cp15
    // supervisor mode (0x13): sp = data TCM base + 0x3fc0
    mov r0, #19
    msr cpsr_c, r0
    ldr r0, Entry_dtcm_base
    add r0, r0, #16320
    mov sp, r0
    // IRQ mode (0x12): sp = data TCM base + 0x3f80
    mov r0, #18
    msr cpsr_c, r0
    ldr r0, Entry_dtcm_base
    add r0, r0, #16320
    sub r0, r0, #64
    mov sp, r0
    // r1 = bottom of the IRQ stack, 0x400 bytes below its top
    ldr r1, Entry_irq_stack_size
    sub r1, r0, r1
    // system mode (0x1f): sp starts 4 bytes under the IRQ stack
    mov r0, #31
    msr cpsr_fsxc, r0
    sub sp, r1, #4
    // clear the 16 KB of data TCM
    mov r0, #0
    ldr r1, Entry_dtcm_base
    mov r2, #16384
    bl FillStartupWords
    // clear 0x400 bytes at 0x05000000 (palette memory)
    mov r0, #0
    ldr r1, Entry_palette
    mov r2, #1024
    bl FillStartupWords
    // fill 0x400 bytes at 0x07000000 (object attribute memory) with 0x200
    mov r0, #512
    ldr r1, Entry_oam
    mov r2, #1024
    bl FillStartupWords
    // decompress backwards from the end address in word 5 of the start-up parameters
    ldr r1, Entry_parameters
    ldr r0, [r1, #20]
    bl MIi_UncompressBackward
    // copy the autoload blocks into place
    bl do_autoload
    // clear the bss: words 3 and 4 of the start-up parameters are its start and end
    ldr r0, Entry_parameters
    ldr r1, [r0, #12]
    ldr r2, [r0, #16]
    mov r3, r1
    mov r0, #0
Entry_clear_bss:
    cmp r1, r2
    strcc r0, [r1], #4
    bcc Entry_clear_bss
    // from the 32-byte line holding the bss start to its end
    bic r1, r3, #31
Entry_flush_line:
    // drain the write buffer, invalidate the instruction cache line, clean and invalidate the data
    // cache line
    mcr p15, 0, r0, c7, c10, 4
    mcr p15, 0, r1, c7, c5, 1
    mcr p15, 0, r1, c7, c14, 1
    add r1, r1, #32
    cmp r1, r2
    blt Entry_flush_line
    // clear one word near the end of main memory
    ldr r1, Entry_cleared_word
    str r0, [r1]
    // data TCM base + 0x3ffc = address of the interrupt handler
    ldr r1, Entry_dtcm_base
    add r1, r1, #16320
    add r1, r1, #60
    ldr r0, Entry_irq_handler
    str r0, [r1]
    // three start-up calls
    bl NopStartup
    bl _Z14NopGameStartupv
    bl _Z26__call_static_initializersv
    // jump to main (Thumb) with lr = the return-address word
    ldr r1, Entry_main
    ldr lr, Entry_return_address
    bx r1
Entry_dtcm_base:
    .word OSi_IrqThreadQueue
Entry_irq_stack_size:
    .word 0x00000400
Entry_palette:
    .word 0x05000000
Entry_oam:
    .word 0x07000000
Entry_parameters:
    .word 0x02000b4c
Entry_cleared_word:
    .word 0x027fff9c
Entry_irq_handler:
    .word OS_IrqHandler
Entry_main:
    .word main
Entry_return_address:
    .word 0xffff0000
    .size Entry, . - Entry

// Fills r2 bytes from r1 upwards with the word in r0.
    .global FillStartupWords
    .type FillStartupWords, @function
FillStartupWords:
    // ip = end of the destination
    add ip, r1, r2
FillStartupWords_next_word:
    // store words while r1 is below the end (signed compare)
    cmp r1, ip
    stmltia r1!, {r0}
    blt FillStartupWords_next_word
    // done
    bx lr
    .size FillStartupWords, . - FillStartupWords
