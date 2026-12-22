#include "main/code_02044cc0.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02044264.h"
#include "main/code_02065328.h"
#include "main/code_0206549c.h"
#include "main/code_02047210.h"

#pragma thumb on

void func_02044cc0(Unk02044bd4 *a) {
    if (a->mUnk_04->vfunc_2() == 5) {
        return;
    }
    Unk02044bd4E *r6 = a->mUnk_00->mUnk_0c;
    s32 i = 0;
    s32 v1 = 0;
    s32 v2 = a->mUnk_04->func_020444cc();
    s32 r7;
    if (a->mUnk_04->mUnk_2be == 2) {
        r7 = ~0;
    } else {
        r7 = 0;
    }
    for (; r6 != 0 && r6->mUnk_00 != 0; r6++, i++) {
        Unk0206549c *p;
        v1 += r6->mUnk_04;
        Unk02044bd4 *v3 = (Unk02044bd4 *) ((u8 *) a + i * 4);
        p = func_0206549c(&data_020f44bc->mUnk_6f2c->mUnk_798, v3->mUnk_6c[0]);
        if (p == 0) {
            v3->mUnk_6c[0] =
                func_02065328(&data_020f44bc->mUnk_6f2c->mUnk_798, a->mUnk_04, 0, 0, r6->mUnk_00, 0x1000, r7);
            p = func_0206549c(&data_020f44bc->mUnk_6f2c->mUnk_798, v3->mUnk_6c[0]);
        }
        if (p != 0) {
            if ((a->mUnk_65 & 0x10) != 0 && v2 != 0) {
                Vec3 v = *func_02044bf0(a, (v1 - a->mUnk_60) >> 11);
                if (r7 == ~0) {
                    if (a->mUnk_04->vfunc_2() != 3) {
                        r7 = a->mUnk_04->mUnk_6a0;
                    } else {
                        r7 = 0;
                    }
                }
                p->mUnk_46 = r7;
                p->mUnk_00 = v.x;
                p->mUnk_04 = v.y;
                p->mUnk_08 = v.z;
                p->mUnk_44 |= 1;
                p->mUnk_48 = a->mUnk_68;
                p->mUnk_45 = a->mUnk_67;
            } else {
                p->mUnk_44 &= ~1;
            }
        }
    }
}
