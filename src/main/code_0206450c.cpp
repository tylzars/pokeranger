#include "main/code_0206450c.h"

#pragma thumb on

void func_0206450c(UnkStruct_02064648 *a, Unk0206450c *b) {
    Unk0206450c *p;
    u32 c = 4;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_04) {
        if (p == b) {
            u16 d = p->mUnk_50 - 1;
            p->mUnk_50 = d;
            if (p->mUnk_50 == 0) {
                u16 f = p->mUnk_52;
                if ((f & c) != 0) {
                    if ((f & 3) == 0) {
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
                    break;
                }
            }
        }
    }
}
