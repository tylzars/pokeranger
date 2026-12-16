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

static inline s32 func_02045384_inline(Vec3 *p, Vec3 *q) {
    return p->x == q->x && p->y == q->y && p->z == q->z;
}

// non-matching: size, frame: 4 bytes larger, frame 0x34 not 0x3c; the four zero words are stored at other stack offsets
// and in another order; the byte load at +0x412 comes after the halfword load at +0x410, not before
void func_02045384(Unk02044bd4 *a) {
    s32 t;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    u32 i;
    s32 j;
    s32 k = (a->mUnk_65 & 1) != 0;
    if (k) {
        reg_G3_POLYGON_ATTR = 0x101e00c0;
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
        Vec3 v = *a->mUnk_04->vfunc_76();
        t = func_02006fc0((Unk02006fc8 *) ((u8 *) a->mUnk_04 + 8));
        g = h = f = e = i = 0;
        for (; i < a->mUnk_00->mUnk_00; i++) {
            Unk02044bd4 *r6;
            Vec3 c;
            if (a->mUnk_00 != 0 && i <= a->mUnk_00->mUnk_00) {
                if ((((Unk02044bd4 *) ((u8 *) a + i * 40))->mUnk_214[0].mUnk_00->mUnk_84 & 1) == 0) {
                    j = e;
                } else {
                    j = 1;
                }
            } else {
                j = f;
            }
            if (j != 0) {
                continue;
            }
            r6 = (Unk02044bd4 *) ((u8 *) a + i * 40);
            c = *(Vec3 *) r6->mUnk_214[0].mUnk_00->vfunc_08();
            if (func_02045384_inline(&v, &c)) {
                continue;
            }
            v.x = c.x;
            v.y = c.y;
            v.z = c.z;
            func_02006fc8((Unk02006fc8 *) r6->mUnk_214[0].mUnk_00, t);
            r6->mUnk_214[0].mUnk_00->mUnk_8c.mUnk_0e = a->mUnk_04->mUnk_40c;
            r6->mUnk_214[0].mUnk_00->mUnk_84 |= 0x100;
            u8 w = a->mUnk_04->mUnk_412;
            r6->mUnk_214[0].mUnk_00->mUnk_8c.mUnk_10 = a->mUnk_04->mUnk_410;
            r6->mUnk_214[0].mUnk_00->mUnk_8c.mUnk_0c = w;
            r6->mUnk_214[0].mUnk_00->mUnk_84 |= 0x100;
            if (a->mUnk_04->vfunc_2() != 5 && a->mUnk_04->vfunc_2() != 3 && a->mUnk_04->mUnk_62b != 0) {
                reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
                G3X_SetToonTable((const u16 *) func_02005c60());
                func_020071f8((Unk020071f8 *) r6->mUnk_214[0].mUnk_00, g, 2, 3, 16, a->mUnk_04->mUnk_41f, g);
            } else {
                func_020071f8((Unk020071f8 *) r6->mUnk_214[0].mUnk_00, h, h, 3, 16, a->mUnk_04->mUnk_41f, h);
            }
            func_02007484(r6->mUnk_214[0].mUnk_00, c.z + (i - a->mUnk_00->mUnk_00 - 1) * 100, 3);
        }
    }
}
