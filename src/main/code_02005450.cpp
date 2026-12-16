#include "main/code_02005450.h"
#include "main/code_02006fb8.h"
#include "main/code_020b62ac.h"

#pragma thumb on

void func_02005450(Unk02005450 *a, Unk02005450B **b, s32 c, s32 d) {
    u32 e = 0;
    u32 f = 0;
    s32 g;
    if (d != 0) {
        for (g = 0; g < c; g++) {
            Unk02005450B *h = b[g];
            if (h != 0) {
                u32 i = h->mUnk_04->mUnk_04 << 5;
                u32 j = h->mUnk_0c->mUnk_04;
                if (e < i) {
                    e = i;
                }
                if (f < j) {
                    f = j;
                }
            }
        }
        func_020b62ac((Unk020b62ac *) func_02006fb8((Unk02006fb8 *) a), e, f);
        a->mUnk_84 |= 0x10;
    } else {
        for (g = 0; g < c; g++) {
            Unk02005450B *h = b[g];
            if (h != 0) {
                u32 i = h->mUnk_08->mUnk_04;
                u32 j = h->mUnk_0c->mUnk_04;
                if (e < i) {
                    e = i;
                }
                if (f < j) {
                    f = j;
                }
            }
        }
        func_020b62ac((Unk020b62ac *) func_02006fb8((Unk02006fb8 *) a), e, f);
    }
}
