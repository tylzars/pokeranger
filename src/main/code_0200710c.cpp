#include "main/code_0200710c.h"
#include "main/code_020b5fcc.h"
#include "main/code_020b5f7c.h"

#pragma thumb off

void func_0200710c(Unk02007048 *a, Unk02007048B *b) {
    a->mUnk_30 = b;
    a->mUnk_34 = a->mUnk_30->mUnk_08->mUnk_00;
    a->mUnk_38 = a->mUnk_30->mUnk_04->mUnk_00;
    a->mUnk_84 |= 0x40;
    a->mUnk_84 &= ~0x80;
    if ((a->mUnk_84 & 0x10) == 0) {
        Unk02007048C *c = a->mUnk_30->mUnk_08;
        func_020b5fcc(&a->mUnk_3c, 3, a->mUnk_34->mUnk_00, c->mUnk_04, c->mUnk_00, 0);
    }
    func_020b5f7c(&a->mUnk_3c, a->mUnk_30->mUnk_0c->mUnk_00, a->mUnk_30->mUnk_0c->mUnk_04);
}
