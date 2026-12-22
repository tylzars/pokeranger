#include "main/code_020b5bec.h"
#include "main/code_020b5504.h"
#include "main/code_020b603c.h"

#pragma thumb off

u32 func_020b5bec(Unk020b60f8 *a, s32 b, u32 c) {
    if ((a->mUnk_00 & 0x20) == 0) {
        if (c > 0x80) {
            c = 0x80;
        }
    }
    Unk020b5504B *d = a->mUnk_08;
    if (d == 0) {
        return 0;
    }
    func_020b603c(a, d, b, c);
    return d->mUnk_04->mUnk_00;
}
