#include "main/code_02005008.h"
#include "main/code_020050cc.h"
#include "main/code_0206a390.h"
#include "main/code_020b132c.h"

#pragma thumb on

// non-matching: order: the mask at +0x12 is ands r2, r0 on the loaded register, not adds r3, r2, #0 then ands r3, r0
void func_02005008(Unk02003260A *a, int b) {
    if (b) {
        if ((a->mUnk_41c & 0xc) <= 0) {
            Vec3 c;
            Vec3 d;
            Vec3 *p;
            Unk0206a318C q;
            a->mUnk_41c |= 4;
            a->mUnk_448 = 0;
            c = a->vfunc_124();
            p = a->vfunc_130();
            d = *p;
            func_020b1434(&d, &c);
            func_0206f048(&q, func_0206a390((u8 *) a->mUnk_2f8 + 0x19b0, 0x7d, (UnkStruct_020346f0 *) a, &d, 0, 0,
                                            0xffff, 0, 0, 6));
            a->mUnk_44c = (s32) q.mUnk_00;
            a->mUnk_450 = q.mUnk_04;
        }
    } else {
        func_020050cc(a, 0);
    }
}
