#include "main/code_02095138.h"
#include "main/code_0209442c.h"
#include "main/code_02090d04.h"
#include "main/code_02091280.h"
#include "main/code_02092d04.h"

#pragma thumb off

// non-matching: order: the sub at +0x4: sub r0 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at +0xc: the
// callee address vs -0x344
Unk02092d04 *func_020951c8(void *a) {
    return func_020946d8(((Unk02092d04 *) ((u8 *) a - 0x344)));
}

// non-matching: order: the sub at +0x4: sub r0 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at +0xc: the
// callee address vs -0x344
Unk02092d04 *func_020951b8(void *a) {
    return func_02094528(((Unk02092d04 *) ((u8 *) a - 0x344)));
}

// non-matching: order: the sub at +0x4: sub r0 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at +0xc: the
// callee address vs -0x344
void func_020951a8(void *a) {
    func_02091b6c(((Unk02092d04 *) ((u8 *) a - 0x344)));
}

// non-matching: order: the sub at +0x4: sub r0 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at +0xc: the
// callee address vs -0x344
s32 func_02095198(void *a, s32 b, s32 c) {
    return ((Unk02092d04 *) ((u8 *) a - 0x344))->Unk02092d04::vfunc_72(b, c);
}

// non-matching: order: the sub at +0x4: sub r0 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at +0xc: the
// callee address vs -0x2b8
Unk02092d04 *func_02095188(void *a) {
    return func_020946d8(((Unk02092d04 *) ((u8 *) a - 0x2b8)));
}

// non-matching: order: the sub at +0x4: sub r0 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at +0xc: the
// callee address vs -0x2b8
void func_02095178(void *a, UnkStruct_02064f60 *b) {
    func_0209115c((Unk02092d04 *) ((u8 *) a - 0x2b8), b);
}

// non-matching: order: the sub at +0x4: sub r0 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at +0xc: the
// callee address vs -0x2b8
Unk02092d04 *func_02095168(void *a) {
    return func_02094528(((Unk02092d04 *) ((u8 *) a - 0x2b8)));
}

// non-matching: order: the sub at +0x4: sub r0 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at +0xc: the
// callee address vs -0x8
void func_02095158(void *a) {
    ((Unk02092d04 *) ((u8 *) a - 0x8))->Unk02092d04::vfunc_71();
}

// non-matching: order: the sub at +0x4: sub r0 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at +0xc: the
// callee address vs -0x8
Unk02092d04 *func_02095148(void *a) {
    return func_020946d8(((Unk02092d04 *) ((u8 *) a - 0x8)));
}

// non-matching: order: the sub at +0x4: sub r0 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at +0xc: the
// callee address vs -0x8
Unk02092d04 *func_02095138(void *a) {
    return func_02094528(((Unk02092d04 *) ((u8 *) a - 0x8)));
}
