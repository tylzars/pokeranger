    .text
    .incbin "extract/usa/arm9/arm9.bin", 0x0, 0x64
    .thumb

// Square root through the BIOS: swi 13.
    .global Sqrt
    .type Sqrt, @function
Sqrt:
    // BIOS call 13; the arguments are already in the registers it reads
    swi 13
    bx lr
    .size Sqrt, . - Sqrt
    .incbin "extract/usa/arm9/arm9.bin", 0x68, 0x62

// LZ77 decompression with 8-bit writes through the BIOS: swi 17.
    .global LZ77UnCompReadNormalWrite8bit
    .type LZ77UnCompReadNormalWrite8bit, @function
LZ77UnCompReadNormalWrite8bit:
    // BIOS call 17; the arguments are already in the registers it reads
    swi 17
    bx lr
    .size LZ77UnCompReadNormalWrite8bit, . - LZ77UnCompReadNormalWrite8bit
    .incbin "extract/usa/arm9/arm9.bin", 0xce, 0x64

// Run-length decompression with callback reads and 16-bit writes through the BIOS: swi 21.
    .global RLUnCompReadByCallbackWrite16bit
    .type RLUnCompReadByCallbackWrite16bit, @function
RLUnCompReadByCallbackWrite16bit:
    // BIOS call 21; the arguments are already in the registers it reads
    swi 21
    bx lr
    .size RLUnCompReadByCallbackWrite16bit, . - RLUnCompReadByCallbackWrite16bit
    .incbin "extract/usa/arm9/arm9.bin", 0x136, 0x72

// CRC-16 through the BIOS: swi 14.
    .global GetCRC16
    .type GetCRC16, @function
GetCRC16:
    // BIOS call 14; the arguments are already in the registers it reads
    swi 14
    bx lr
    .size GetCRC16, . - GetCRC16
    .incbin "extract/usa/arm9/arm9.bin", 0x1ac, 0x5e

// LZ77 decompression with callback reads and 16-bit writes through the BIOS: swi 18.
    .global LZ77UnCompReadByCallbackWrite16bit
    .type LZ77UnCompReadByCallbackWrite16bit, @function
LZ77UnCompReadByCallbackWrite16bit:
    // BIOS call 18; the arguments are already in the registers it reads
    swi 18
    bx lr
    .size LZ77UnCompReadByCallbackWrite16bit, . - LZ77UnCompReadByCallbackWrite16bit
    .incbin "extract/usa/arm9/arm9.bin", 0x20e, 0x72

// Busy-wait loop in the BIOS: swi 3.
    .global WaitByLoop
    .type WaitByLoop, @function
WaitByLoop:
    // BIOS call 3; the arguments are already in the registers it reads
    swi 3
    bx lr
    .size WaitByLoop, . - WaitByLoop
    .incbin "extract/usa/arm9/arm9.bin", 0x284, 0x80

// Waits for the vertical blank interrupt through the BIOS: swi 5.
    .global VBlankIntrWait
    .type VBlankIntrWait, @function
VBlankIntrWait:
    // r2 = 0, then BIOS call 5
    mov r2, #0
    swi 5
    bx lr
    .size VBlankIntrWait, . - VBlankIntrWait
    .incbin "extract/usa/arm9/arm9.bin", 0x30a, 0x54

// Signed division through the BIOS: swi 9.
    .global Div
    .type Div, @function
Div:
    // BIOS call 9; the arguments are already in the registers it reads
    swi 9
    bx lr
    .size Div, . - Div
    .incbin "extract/usa/arm9/arm9.bin", 0x362, 0x5e

// Huffman decompression with callback reads through the BIOS: swi 19.
    .global HuffUnCompReadByCallback
    .type HuffUnCompReadByCallback, @function
HuffUnCompReadByCallback:
    // BIOS call 19; the arguments are already in the registers it reads
    swi 19
    bx lr
    .size HuffUnCompReadByCallback, . - HuffUnCompReadByCallback
    .incbin "extract/usa/arm9/arm9.bin", 0x3c4, 0x66

// Waits for chosen interrupts through the BIOS: swi 4.
    .global IntrWait
    .type IntrWait, @function
IntrWait:
    // BIOS call 4; the arguments are already in the registers it reads
    swi 4
    bx lr
    .size IntrWait, . - IntrWait
    .incbin "extract/usa/arm9/arm9.bin", 0x42e, 0x56

// Software reset through the BIOS: swi 0.
    .global SoftReset
    .type SoftReset, @function
SoftReset:
    // BIOS call 0; the arguments are already in the registers it reads
    swi 0
    bx lr
    .size SoftReset, . - SoftReset
    .incbin "extract/usa/arm9/arm9.bin", 0x488, 0x68

// Fast memory copy or fill through the BIOS: swi 12.
    .global CpuFastSet
    .type CpuFastSet, @function
CpuFastSet:
    // BIOS call 12; the arguments are already in the registers it reads
    swi 12
    bx lr
    .size CpuFastSet, . - CpuFastSet
    .incbin "extract/usa/arm9/arm9.bin", 0x4f4, 0x7a

// Run-length decompression with 8-bit writes through the BIOS: swi 20.
    .global RLUnCompReadNormalWrite8bit
    .type RLUnCompReadNormalWrite8bit, @function
RLUnCompReadNormalWrite8bit:
    // BIOS call 20; the arguments are already in the registers it reads
    swi 20
    bx lr
    .size RLUnCompReadNormalWrite8bit, . - RLUnCompReadNormalWrite8bit
    .incbin "extract/usa/arm9/arm9.bin", 0x572, 0x66

// Asks the BIOS whether a debugger unit is in use: swi 15.
    .global IsDebugger
    .type IsDebugger, @function
IsDebugger:
    // BIOS call 15; the arguments are already in the registers it reads
    swi 15
    bx lr
    .size IsDebugger, . - IsDebugger
    .incbin "extract/usa/arm9/arm9.bin", 0x5dc, 0x6c

// Halts the processor until an interrupt through the BIOS: swi 6.
    .global Halt
    .type Halt, @function
Halt:
    // BIOS call 6; the arguments are already in the registers it reads
    swi 6
    bx lr
    .size Halt, . - Halt
    .incbin "extract/usa/arm9/arm9.bin", 0x64c, 0x66

// Memory copy or fill through the BIOS: swi 11.
    .global CpuSet
    .type CpuSet, @function
CpuSet:
    // BIOS call 11; the arguments are already in the registers it reads
    swi 11
    bx lr
    .size CpuSet, . - CpuSet
    .incbin "extract/usa/arm9/arm9.bin", 0x6b6, 0x78

// Signed remainder through the BIOS division: swi 9.
    .global Mod
    .type Mod, @function
Mod:
    // BIOS call 9; the arguments are already in the registers it reads
    swi 9
    // return the remainder, which the call leaves in r1
    add r0, r1, #0
    bx lr
    .size Mod, . - Mod
    .incbin "extract/usa/arm9/arm9.bin", 0x734, 0x68

// Widens packed bit fields through the BIOS: swi 16.
    .global BitUnPack
    .type BitUnPack, @function
BitUnPack:
    // BIOS call 16; the arguments are already in the registers it reads
    swi 16
    bx lr
    .size BitUnPack, . - BitUnPack
    .incbin "extract/usa/arm9/arm9.bin", 0x7a0, 0x60
