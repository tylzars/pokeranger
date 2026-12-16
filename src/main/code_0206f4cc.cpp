#include "main/code_0206f4cc.h"
#include "main/code_0206f614.h"
#include "main/code_02007818.h"

#pragma thumb on

Unk0206f9a0 *func_0206f4cc(Unk0206f4cc *a, u32 b, u8 c, u8 d, Unk02003260A *e) {
    u32 i;
    u8 *r;
    Unk0206f9a0 *p;
    Unk0206f9a0 *f;
    f = a->mUnk_00;
    i = 0;
    while (i < 4) {
        if (f[i].mUnk_00 == 0) {
            r = func_020b4f84(a->mUnk_e0, b);
            p = &f[i];
            p->mUnk_0d = c;
            p->mUnk_0e = d;
            func_02007830(&p->mUnk_30, e);
            func_0206f614(&p->mUnk_00, r);
            func_0206f9a0(p);
            return p;
        }
        i++;
    }

    return 0;
}
