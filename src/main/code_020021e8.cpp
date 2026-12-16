#include "main/code_020021e8.h"
#include "main/code_020d93b4.h"
#include "main/code_01ff8000.h"

#pragma thumb off

// non-matching: frame, regs, sched: the ldrsh at +0x64 sits before the mov r1 and the first argument move, so the
// parameter in r1 keeps its register; push {r4, r5, r6, lr} with a 16-byte frame, not push {r4, r5, lr} with 20 bytes
s32 func_020021e8(void *a, u32 b, s32 c) {
    Unk020020d4 *x = (Unk020020d4 *) a;
    Unk020021e8 *y = (Unk020021e8 *) b;
    u8 d[8];
    u8 e[8];
    s32 f;
    s16 g;

    if (x->mUnk_01 == c) {
        return 0;
    }
    f = y->mUnk_00->mUnk_04;
    if (f != 0) {
        if (f < c) {
            c = 0;
        }
    }
    x->mUnk_01 = c;
    if (x->mUnk_04 < 0) {
        return 0;
    }
    func_020d93b4(d, 8);
    func_020d93b4(e, 8);
    g = x->mUnk_02;
    func_01ff811c(x, y, d, e);
    x->mUnk_02 = g;
    return 1;
}
