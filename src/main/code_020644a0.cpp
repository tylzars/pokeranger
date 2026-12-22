#include "main/code_020644a0.h"
#include "main/code_0206450c.h"
#include "main/code_020b20b0.h"

#pragma thumb on

void func_020644a0(UnkStruct_02064648 *a, s32 b) {
    if (b != 0) {
        a->mUnk_04 |= 4;
    } else {
        a->mUnk_04 &= ~4;
    }
}

void func_020644b8(UnkStruct_02064648 *a) {
    Unk0206450c *p;
    u32 c = 3;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_04) {
        if (p->mUnk_50 == 0 && (p->mUnk_52 & c) == 0) {
            if (p->mUnk_00 != 0) {
                p->mUnk_00->mUnk_04 = p->mUnk_04;
            } else {
                a->mUnk_00 = p->mUnk_04;
            }
            if (p->mUnk_04 != 0) {
                p->mUnk_04->mUnk_00 = p->mUnk_00;
            }
            if (p != 0) {
                func_020646a0((Unk020646a0 *) p);
                ::operator delete(p);
            }
        }
    }
}

#pragma thumb off
