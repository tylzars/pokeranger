#include "main/code_02040018.h"
#include "main/code_02005008.h"
#include "main/code_020050cc.h"
#include "main/code_0206a390.h"
#include "main/code_020b132c.h"
#include "main/code_02047210.h"

#pragma thumb on

void func_02005008(Unk02003260A *a, int b) {
    if (b) {
        if ((*(const u16 *) &a->mUnk_41c & 0xc) <= 0) {
            Vec3 c;
            Vec3 d;
            Vec3 *p;
            Unk0206a318C q;
            a->mUnk_41c |= 4;
            a->mUnk_448 = 0;
            c = a->vfunc_124();
            p = a->vfunc_130();
            d = *p;
            AddToVec(&d, &c);
            SetEffectHandle(
                &q, SpawnEffect(&a->mUnk_2f8->mUnk_19b0, 0x7d, (UnkStruct_020346f0 *) a, &d, 0, 0, 0xffff, 0, 0, 6));
            a->mUnk_44c.mUnk_00 = q.mUnk_00;
            a->mUnk_44c.mUnk_04 = q.mUnk_04;
        }
    } else {
        func_020050cc(a, 0);
    }
}
