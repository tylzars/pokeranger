#include "main/code_02044cc0.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_0204307c.h"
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
        HitArea *p;
        v1 += r6->mUnk_04;
        Unk02044bd4 *v3 = (Unk02044bd4 *) ((u8 *) a + i * 4);
        p = FindHitArea(&data_020f44bc->mUnk_6f2c->mUnk_798, v3->mUnk_6c[0]);
        if (p == 0) {
            v3->mUnk_6c[0] = AddHitArea(&data_020f44bc->mUnk_6f2c->mUnk_798, a->mUnk_04, 0, 0, r6->mUnk_00, 0x1000, r7);
            p = FindHitArea(&data_020f44bc->mUnk_6f2c->mUnk_798, v3->mUnk_6c[0]);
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
                p->mStrength = r7;
                p->mPosX = v.x;
                p->mPosY = v.y;
                p->mPosZ = v.z;
                p->mFlags |= 1;
                p->mKindBits = a->mUnk_68;
                p->mTargetMask = a->mUnk_67;
            } else {
                p->mFlags &= ~1;
            }
        }
    }
}
