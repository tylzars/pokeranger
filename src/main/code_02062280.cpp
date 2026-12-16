#include "main/code_02062280.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ee4.h"

#pragma thumb on

// non-matching: size, frame: sub sp, #28 instead of sub sp, #36; the quotient plus 1 is kept in r0 and the chain from
// the +0x44 member loads into r1, with the values at [sp, #8] and [sp, #12] stored in the other order; 4 bytes smaller
void func_02062280(Unk02062244 *a, s32 b) {
    s32 c = a->mUnk_110 / 10 + 1;
    s32 d = a->mUnk_44->mUnk_0c->mUnk_00;
    s32 e = *(s32 *) a->mUnk_ec[0]->mUnk_24->mUnk_04->mUnk_00;
    s32 i = a->mUnk_10c - 1;
    s32 g = c * 2;
    s32 h = d;
    s32 k = (16 - c) * 2;
    s32 m = e + g;
    s32 n = d + 0x40 + g;
    s32 j;
    Unk02062244 *p;

    h += 0x20;
    for (; i >= 0; i--) {
        j = i * 4;
        p = (Unk02062244 *) ((u8 *) a + j);
        func_02029f5c(p->mUnk_ec[0], 0);
        if ((a->mUnk_108 & (1 << i)) != 0) {
            func_0202a148(p->mUnk_ec[0], (data_020e7d60 + j)[3]);
        } else if (i < b) {
            func_0202a148(p->mUnk_ec[0], (data_020e7d60 + j)[1]);
        } else if (i == b) {
            func_020b6674(data_020f5008, 55, h, e, g);
            func_020b6674(data_020f5008, 55, n, m, k);
            func_0202a148(p->mUnk_ec[0], data_020e7d60[j]);
        } else {
            func_0202a148(p->mUnk_ec[0], (data_020e7d60 + j)[2]);
        }
    }
    for (; i >= 0; i--) {
        func_02029f5c(a->mUnk_ec[i], 0);
    }
}
