#include "main/code_02040efc.h"
#include "main/code_0203f27c.h"
#include "main/code_020415d8.h"
#include "main/code_02042a5c.h"

#pragma thumb on

// non-matching: regs, order: at +0x34 subs r0, r7, r0 where negs r0, r0 then adds r0, r7, r0 sit; 2 bytes smaller from
// there on
void func_02040efc(UnkStruct_020346f0 *a, s32 b) {
    Vec3 v;
    Vec3 w;
    s32 t;
    s32 x;
    s32 y;
    s32 z;
    s32 d;
    if (b != 0) {
        Unk0203f27cB *p = a->mUnk_4b8;
        x = p->mUnk_05;
        y = p->mUnk_06;
        z = p->mUnk_07;
        if ((u32) func_020415d8(a) >= 2) {
            x = -x;
        }
        x = (x + (a->mUnk_2b2 >> 8)) << 9;
        t = -(a->mUnk_2b4 >> 8);
        y = (y + t) << 9;
        z = z << 9;
        if (a->mUnk_62a != 0) {
            d = a->mUnk_78.x / 16;
            a->mUnk_3e8 = ((d * a->mUnk_4b8->mUnk_04) >> 12) << 9;
            x = (x * d) >> 12;
            y = (y * d) >> 12;
            z = (z * d) >> 12;
        } else {
            a->mUnk_3e8 = a->mUnk_4b8->mUnk_04 << 9;
        }
        func_020b1468(&v, x, y, z);
        a->mUnk_3a8 = v.x;
        a->mUnk_3ac = v.y;
        a->mUnk_3b0 = v.z;
    } else {
        func_020b1468(&w, 0, 0, 0);
        a->mUnk_3a8 = w.x;
        a->mUnk_3ac = w.y;
        a->mUnk_3b0 = w.z;
        a->mUnk_3e8 = func_02042a5c(a);
    }
}
