#include "main/code_02045384.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02005c60.h"
#include "main/code_02006fc0.h"
#include "main/code_02006fc8.h"
#include "main/code_02007048.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "registers.h"
#include "code_020c39b8.h"

#pragma thumb on

static inline Unk02044bd4 *func_02045384_inline(Unk02044bd4 *a, u32 i) {
    return (Unk02044bd4 *) ((u8 *) a + i * 40);
}

void func_02045384(Unk02044bd4 *a) {
    u16 t;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    u32 i;
    u32 j;
    s32 k = (a->mUnk_65 & 1) != 0;
    if (k) {
        reg_G3_POLYGON_ATTR = 0x101e00c0;
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
        Vec3 v = *a->mUnk_04->vfunc_76();
        t = func_02006fc0((Unk02006fc8 *) ((u8 *) a->mUnk_04 + 8));
        g = h = f = e = i = 0;
        for (; i < a->mUnk_00->mUnk_00; i++) {
            if (a->mUnk_00 != 0 && i <= a->mUnk_00->mUnk_00) {
                j = ((func_02045384_inline(a, i)->mUnk_214[0].mUnk_00->mUnk_84 & 1) == 0) ? e : 1;
            } else {
                j = f;
            }
            if (j > 0) {
                continue;
            }
            Vec3 c = *func_02045384_inline(a, i)->mUnk_214[0].mUnk_00->vfunc_08();
            if (v.x == c.x && v.y == c.y && v.z == c.z) {
                continue;
            }
            v = c;
            func_02006fc8((Unk02006fc8 *) func_02045384_inline(a, i)->mUnk_214[0].mUnk_00, t);
            Billboard *p = func_02045384_inline(a, i)->mUnk_214[0].mUnk_00;
            p->mUnk_8c.mUnk_0e = a->mUnk_04->mUnk_40c;
            p->mUnk_84 |= 0x100;
            u8 w = a->mUnk_04->mUnk_412;
            p = func_02045384_inline(a, i)->mUnk_214[0].mUnk_00;
            p->mUnk_8c.mUnk_10 = a->mUnk_04->mUnk_410;
            p->mUnk_8c.mUnk_0c = w;
            p->mUnk_84 |= 0x100;
            if (a->mUnk_04->vfunc_2() != 5 && a->mUnk_04->vfunc_2() != 3 && a->mUnk_04->mUnk_62b != 0) {
                reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
                G3X_SetToonTable((const u16 *) func_02005c60());
                func_020071f8((Unk020071f8 *) func_02045384_inline(a, i)->mUnk_214[0].mUnk_00, g, 2, 3, 16,
                              a->mUnk_04->mUnk_41f, g);
            } else {
                func_020071f8((Unk020071f8 *) func_02045384_inline(a, i)->mUnk_214[0].mUnk_00, h, h, 3, 16,
                              a->mUnk_04->mUnk_41f, h);
            }
            func_02007484(func_02045384_inline(a, i)->mUnk_214[0].mUnk_00, c.z + (i - a->mUnk_00->mUnk_00 - 1) * 100,
                          3);
        }
    }
}
