#include "main/code_0202b89c.h"
#include "main/code_0201c968.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201ce4c.h"

#pragma thumb off

void func_0202b89c(Unk0202b89c *a, u32 b) {
    u16 c = a->mUnk_14;
    if ((c & 0x400) == 0) {
        u16 d = a->mUnk_1a;
        u16 e = d != 0 ? d : a->mUnk_04->mUnk_04->mUnk_04;
        if (a->mUnk_04 != 0 && (c & 0x40) == 0 && a->mUnk_08 != 0 && d != e) {
            func_0201c970((Unk0201c9c4 *) data_020f18bc, (Unk020b5214B **) a->mUnk_08);
            a->mUnk_08 = 0;
        }
        if (a->mUnk_08 == 0) {
            if ((a->mUnk_14 & 2) != 0) {
                a->mUnk_08 = func_0201c9a8((Unk0201c9c4 *) data_020f18bc, b, e, 0x20);
            } else if (b >= 4) {
                a->mUnk_08 = func_0201c9a8((Unk0201c9c4 *) data_020f18bc, b - 4, e, 0x20);
            } else {
                a->mUnk_08 = func_0201c9b8((Unk0201c9c4 *) data_020f18bc, b, e, 0x20);
            }
        }
        a->mUnk_1a = e;
    }
}
