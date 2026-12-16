#include "main/code_0202b5c8.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b89c.h"
#include "main/code_0202b7d4.h"
#include "main/code_0202b750.h"

#pragma thumb off

// non-matching: order: the load of the stack argument at +0x24 is ldrh r1, [sp, #16], not ldr
void func_0202b5c8(Unk0202ba08 *a, u32 b, u16 c, u16 d, u16 e) {
    func_0202b6e0(a, c);
    func_0202b6cc(a, d);
    func_0202b6f4(a, e);
    a->mUnk_16 = b;
    func_0202b89c(a, b);
    func_0202b7d4(a);
    func_0202b750(a);
}
