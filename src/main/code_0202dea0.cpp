#include "main/code_0202dea0.h"
#include "main/code_0202dc08.h"
#include "main/code_0202df28.h"
#include "main/code_020346f0.h"

#pragma thumb off

// non-matching: order: the sub at +0x4: sub r0, r0, #836 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at
// +0xc: the callee address vs -0x344
void func_0202deb0(UnkStruct_020346f0 *a) {
    func_0202dec0((UnkStruct_020346f0 *) ((u8 *) a - 0x344));
}

// non-matching: order: the sub at +0x4: sub r0, r0, #696 vs add r0, r0, ip; the bx at +0x8: bx ip vs b; the literal at
// +0xc: the callee address vs -0x2b8
void func_0202dea0(UnkStruct_020346f0 *a) {
    func_0202de30((UnkStruct_020346f0 *) ((u8 *) a - 0x2b8));
}
