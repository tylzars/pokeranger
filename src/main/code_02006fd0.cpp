#include "main/code_02006fd0.h"
#include "itcm/code_01ff8a34.h"

#pragma thumb off

// non-matching: size: the halfword at +0x84 is loaded once, mask and bic reuse it vs two loads (r0 copied to r2 first,
// ldrh before the mask and again before the bic); 8 bytes smaller; a volatile read in the test vs a plain read matches
s32 func_02006fd0(Unk02007048 *a) {
    s32 r;
    if ((a->mUnk_84 & 0x100) > 0) {
        a->mUnk_84 &= ~0x100;
        r = func_01ff8cf0((Unk01ff8cf0 *) &a->mUnk_8c, a->mUnk_30);
    } else {
        r = 0;
    }
    return r;
}
