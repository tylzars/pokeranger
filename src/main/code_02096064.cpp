#include "main/code_02096064.h"
#include "main/code_020b51f8.h"

#pragma thumb off

extern u8 data_020e6194[];

Unk02096064 *func_02096064(Unk02096064 *a) {
    a->mUnk_0000 = data_020e6194;
    a->mUnk_000c.mUnk_00 = 0;
    a->mUnk_000c.mUnk_04 = 0;
    a->mUnk_000c.mUnk_08 = 0;
    a->mUnk_000c.mUnk_0c = 0;
    a->mUnk_001c.mUnk_00 = 0;
    a->mUnk_001c.mUnk_04 = 0;
    a->mUnk_001c.mUnk_08 = 0;
    a->mUnk_001c.mUnk_0c = 0;
    a->mUnk_002c.mUnk_00 = 0;
    a->mUnk_002c.mUnk_04 = 0;
    a->mUnk_002c.mUnk_08 = 0;
    a->mUnk_002c.mUnk_0c = 0;
    if (a->mUnk_000c.mUnk_08 != 0) {
        func_020b51f8((Unk020b51f8 *) &a->mUnk_000c);
    }
    a->mUnk_000c.mUnk_00 = 0;
    a->mUnk_000c.mUnk_04 = 512;
    if (a->mUnk_001c.mUnk_08 != 0) {
        func_020b51f8((Unk020b51f8 *) &a->mUnk_001c);
    }
    a->mUnk_001c.mUnk_00 = 0;
    a->mUnk_001c.mUnk_04 = 0x2000;
    a->mUnk_0004 = 0;
    a->mUnk_0008 = 0;
    if (a->mUnk_002c.mUnk_08 != 0) {
        func_020b51f8((Unk020b51f8 *) &a->mUnk_002c);
    }
    a->mUnk_002c.mUnk_00 = 0;
    a->mUnk_002c.mUnk_04 = 128;
    Unk020b5214B *q = a->mUnk_003c;
    for (s32 i = 0; i < 128; i++, q++) {
        func_020b5354(&a->mUnk_002c, q, 1, 1);
    }
    Unk02096064B *p = a->mUnk_0a3c;
    for (s32 i = 0; i < 128; i++, p++) {
        if (p != 0) {
            p->mUnk_00 = 0;
            p->mUnk_0c = 0;
            p->mUnk_14 = a;
        }
    }
    Unk02096064C *r = a->mUnk_1a3c;
    for (s32 i = 0; i < 128; i++, r++) {
        if (r != 0) {
            r->mUnk_00 = a;
            r->mUnk_04 = 0;
        }
    }
    return a;
}
