#include "main/code_0201f89c.h"
#include "main/code_0201dba4.h"

#pragma thumb off

extern "C" void _ZN18UnkStruct_0201ea2cD0Ev(UnkStruct_0201ea2c *a);

void func_0201f8c8(UnkStruct_0201ea2c *a) {
    a->UnkStruct_0201ea2c::~UnkStruct_0201ea2c();
}

// non-matching: order: sub r0, r0, #8 at +0x4 vs add r0, r0, ip; bx ip at +0x8 vs b; the literal at +0xc: the callee
// address vs -0x8
void func_0201f8b8(void *a) {
    func_0201f8c8((UnkStruct_0201ea2c *) ((u8 *) a - 8));
}

void func_0201f8ac(UnkStruct_0201ea2c *a) {
    _ZN18UnkStruct_0201ea2cD0Ev(a);
}

// non-matching: order: sub r0, r0, #8 at +0x4 vs add r0, r0, ip; bx ip at +0x8 vs b; the literal at +0xc: the callee
// address vs -0x8
void func_0201f89c(void *a) {
    func_0201f8ac((UnkStruct_0201ea2c *) ((u8 *) a - 8));
}
