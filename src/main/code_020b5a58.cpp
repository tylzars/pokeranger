#include "main/code_020b5a58.h"
#include "main/code_020b20b0.h"
#include "main/code_020b54bc.h"
#include "main/code_020b5504.h"
#include "main/code_020b6508.h"
#include "main/code_020b567c.h"
#include "main/code_020b6494.h"
#include "main/code_02001184.h"

#pragma thumb off

void func_020b5bdc(Unk020b5504B *a) {
    func_020b64ec((Unk020b6494 *) a, 0);
}

Unk020b5504B *func_020b5ba8(Unk020b5504B *a) {
    Unk020b5214B *p = a->mUnk_04;
    if (p != 0) {
        func_020b54bc((Unk020b54bc *) p);
        func_020b20cc(p);
    }
    return a;
}

Unk020b5504 *func_020b5a58(Unk020b5504 *a) {
    Unk020b5504B *q;
    Unk020b5214B *p;
    s32 i;
    a->mUnk_0000 = 0;
    a->mUnk_0004 = 0;
    a->mUnk_0008 = 0;
    a->mUnk_000c = 0;
    a->mUnk_0010 = 0;
    a->mUnk_2814.mUnk_00 = 0;
    a->mUnk_2814.mUnk_04 = 0;
    a->mUnk_2814.mUnk_08 = 0;
    a->mUnk_2814.mUnk_0c = 0;
    a->mUnk_2824.mUnk_00 = 0;
    a->mUnk_2824.mUnk_04 = 0;
    a->mUnk_2824.mUnk_08 = 0;
    a->mUnk_2830 = 0;
    a->mUnk_2834.mUnk_00 = 0;
    a->mUnk_2834.mUnk_04 = 0;
    a->mUnk_2834.mUnk_08 = 0;
    a->mUnk_2840 = 0;
    data_020f5004 = (Unk020b567c *) a;
    if (a->mUnk_2814.mUnk_08 != 0) {
        func_020b51f8((Unk020b51f8 *) &a->mUnk_2814);
    }
    a->mUnk_2814.mUnk_00 = 0;
    a->mUnk_2814.mUnk_04 = 0x200;
    p = (Unk020b5214B *) ((u8 *) a + 0x14);
    for (i = 0; i < 0x200; i++) {
        func_020b5354(&a->mUnk_2814, p, 1, 1);
        p++;
    }
    q = (Unk020b5504B *) func_020dabc8((u8 *) func_020b6508(0x2808, 0), 0x200, 0x14, 8,
                                       (void (*)(void *)) func_020b5bdc, (void (*)(void *)) func_020b5ba8);
    for (i = 0; i < 0x200; i++) {
        q->mUnk_0c = a->mUnk_0008;
        if (q->mUnk_0c != 0) {
            q->mUnk_0c->mUnk_08 = q;
        }
        q->mUnk_08 = 0;
        a->mUnk_0008 = q;
        q++;
    }
    func_020b5600(a, 0x40000, 0x10000);
    return a;
}
