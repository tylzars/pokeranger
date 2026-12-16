#include "main/code_0202b708.h"
#include "main/code_0202b89c.h"
#include "main/code_0202b7d4.h"
#include "main/code_0202b750.h"
#include "main/code_0202b9a8.h"

#pragma thumb off

void func_0202b708(Unk0202ba08 *a, Unk0202ba08B *b, u32 c, s32 d, s32 e) {
    a->mUnk_04 = b;
    a->mUnk_16 = c;
    func_0202b89c(a, c);
    func_0202b7d4(a);
    func_0202b750(a);
    func_0202b9a8(a, c, d, e);
}
