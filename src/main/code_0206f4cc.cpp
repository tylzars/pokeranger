#include "main/code_0206f4cc.h"
#include "main/code_0206f614.h"
#include "main/code_02007818.h"

#pragma thumb on

// non-matching: size: the argument moves at +0x4 start with r2 into r5, not r0 into r5; the word at +0x0 of each
// 56-byte element is loaded through the add at +0x12 (adds r4, r0, r3), not ldr from [r5, r4]; r5 and r6 hold c and d,
// not a and c; the result of the call at +0x1e is kept in r7, not stored to [sp]; 4 bytes smaller
Unk0206f9a0 *func_0206f4cc(Unk0206f4cc *a, u32 b, u8 c, u8 d, Unk02003260A *e) {
    u32 i;
    u8 *r;
    Unk0206f9a0 *p;
    for (i = 0; i < 4; i++) {
        if (a->mUnk_00[i].mUnk_00 == 0) {
            r = func_020b4f84(a->mUnk_e0, b);
            p = &a->mUnk_00[i];
            p->mUnk_0d = c;
            p->mUnk_0e = d;
            func_02007830(&p->mUnk_30, e);
            func_0206f614(&p->mUnk_00, r);
            func_0206f9a0(p);
            return p;
        }
    }
    return 0;
}
