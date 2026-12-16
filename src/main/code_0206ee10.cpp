#include "main/code_0206a318.h"

#pragma thumb off

// non-matching: regs: the movne at +0x24 and cmp at +0x28 use ip, not r3; the moveq at +0x3c and cmp at +0x40 use r3,
// not ip
void func_0206ee10(Unk0206a318C *p, s32 q) {
    Unk0206a318B *e = p->mUnk_00;
    s32 a = 0;
    s32 b = 0;
    if (e != 0 && e->mUnk_00 != 0) {
        a = 1;
    }
    if (a) {
        if (e->mUnk_4c == p->mUnk_04) {
            b = 1;
        }
    }
    if (!b) {
        e = 0;
    }
    if (e != 0) {
        e->mUnk_34 = q;
        e->mUnk_36 = q;
        e->mUnk_38 = q;
    }
}
