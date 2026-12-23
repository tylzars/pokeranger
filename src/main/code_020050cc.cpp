#include "main/code_02040018.h"
#include "main/code_020050cc.h"
#include "main/code_0206efd8.h"
#include "main/code_0206e858.h"
#include "main/code_0206a390.h"
#include "main/code_020b132c.h"
#include "main/code_02047210.h"

#pragma thumb on

void func_020050cc(Unk02003260A *a, int b) {
    if (b) {
        if ((a->mUnk_41c & 8) == 0) {
            Vec3 c;
            Vec3 d;
            Vec3 *p;
            Unk0206a318C q;
            a->mUnk_41c |= 8;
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
        a->mUnk_41c &= ~0xc;
        if (IsEffectAlive(&a->mUnk_44c) != 0) {
            StopEffect(&a->mUnk_44c);
        }
    }
}
