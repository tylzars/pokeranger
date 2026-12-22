#include "main/code_02062280.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ee4.h"
#include "main/code_0206fd84.h"

#pragma thumb on

static signed char data_020e7d60[20] = {0, 4, 8, 12, 0, 4, 8, 12, 1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15};

enum Unk02062280A { Unk02062280A_0 };

void func_02062280(Unk02062244 *a, u16 b) {
    Unk02062280A g;
    Unk02062280A e;
    Unk02062280A h;
    Unk02062280A k;
    Unk02062280A m;
    Unk02062280A n;
    s32 c = a->mUnk_110 / 10 + 1;
    s32 d = a->mUnk_44->mUnk_0c->mUnk_00;
    e = (Unk02062280A) * (s32 *) a->mUnk_ec[0]->mUnk_24->mUnk_04->mUnk_00;
    s32 i = a->mUnk_10c - 1;
    g = (Unk02062280A) (c * 2);
    h = (Unk02062280A) d;
    h = (Unk02062280A) (h + 0x20);
    k = (Unk02062280A) ((16 - c) * 2);
    m = (Unk02062280A) (e + g);
    n = (Unk02062280A) (d + 0x40 + g);
    s32 j;
    Unk02062244 *p;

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
