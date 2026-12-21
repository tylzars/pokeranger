#include "main/code_020140c8.h"
#include "main/code_0201233c.h"
#include "main/code_0200f410.h"
#include "main/code_02007bc4.h"

#pragma thumb off

// non-matching: order: the sub at +0x4: sub r0, r0, #836 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at
// +0xc: the callee address vs -0x344
Unk02003260A *func_02014148(Unk02003260A *a) {
    return func_02012db0((Unk02003260A *) ((u8 *) a - 0x344));
}

// non-matching: order: the sub at +0x4: sub r0, r0, #836 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at
// +0xc: the callee address vs -0x344
Unk02003260A *func_02014138(Unk02003260A *a) {
    return func_02012c6c((Unk02003260A *) ((u8 *) a - 0x344));
}

// non-matching: order: the sub at +0x4: sub r0, r0, #836 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at
// +0xc: the callee address vs -0x344
void func_02014128(UnkStruct_02007bc4 *a) {
    func_02010564((UnkStruct_02007bc4 *) ((u8 *) a - 0x344));
}

// non-matching: order: the sub at +0x4: sub r0, r0, #836 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at
// +0xc: the callee address vs -0x344
s32 func_02014118(void *a, s32 b, s32 c) {
    return func_02010700((UnkStruct_02007bc4 *) ((u8 *) a - 0x344), b, c);
}

// non-matching: order: the sub at +0x4: sub r0, r0, #696 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at
// +0xc: the callee address vs -0x2b8
Unk02003260A *func_02014108(Unk02003260A *a) {
    return func_02012db0((Unk02003260A *) ((u8 *) a - 0x2b8));
}

// non-matching: order: the sub at +0x4: sub r0, r0, #696 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at
// +0xc: the callee address vs -0x2b8
void func_020140f8(UnkStruct_02007bc4 *a, UnkStruct_B *b) {
    ((UnkStruct_02007bc4 *) ((u8 *) a - 0x2b8))->func_02007bc4(b);
}

// non-matching: order: the sub at +0x4: sub r0, r0, #696 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at
// +0xc: the callee address vs -0x2b8
Unk02003260A *func_020140e8(Unk02003260A *a) {
    return func_02012c6c((Unk02003260A *) ((u8 *) a - 0x2b8));
}

// non-matching: order: the sub at +0x4: sub r0, r0, #8 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at
// +0xc: the callee address vs -0x8
Unk02003260A *func_020140d8(Unk02003260A *a) {
    return func_02012db0((Unk02003260A *) ((u8 *) a - 0x8));
}

// non-matching: order: the sub at +0x4: sub r0, r0, #8 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at
// +0xc: the callee address vs -0x8
Unk02003260A *func_020140c8(Unk02003260A *a) {
    return func_02012c6c((Unk02003260A *) ((u8 *) a - 0x8));
}
