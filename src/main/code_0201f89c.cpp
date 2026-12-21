#include "main/code_0201f89c.h"
#include "main/code_0201dba4.h"

#pragma thumb off

extern "C" void _ZN7ModeMgrD0Ev(ModeMgr *a);

void func_0201f8c8(ModeMgr *a) {
    a->ModeMgr::~ModeMgr();
}

// non-matching: order: sub r0, r0, #8 at +0x4 vs add r0, r0, ip; bx ip at +0x8 vs b; the literal at +0xc: the callee
// address vs -0x8
void func_0201f8b8(void *a) {
    func_0201f8c8((ModeMgr *) ((u8 *) a - 8));
}

void func_0201f8ac(ModeMgr *a) {
    _ZN7ModeMgrD0Ev(a);
}

// non-matching: order: sub r0, r0, #8 at +0x4 vs add r0, r0, ip; bx ip at +0x8 vs b; the literal at +0xc: the callee
// address vs -0x8
void func_0201f89c(void *a) {
    func_0201f8ac((ModeMgr *) ((u8 *) a - 8));
}
