#include "main/code_02006fd0.h"
#include "itcm/code_01ff8a34.h"

#pragma thumb off

// non-matching: size: one ldrh at +0x84 reused by the mask and the bic vs mov r2, r0 first, ldrh before the mask and
// again before the bic; 8 bytes smaller; 9 words differ (first +0x8)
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
