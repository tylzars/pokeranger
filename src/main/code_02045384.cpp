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

// non-matching: frame, regs, order: the counter in r6 and the element pointer in r4 vs r4 and r6; the zero stores at
// sp+20 then sp+16 vs sp+16 then sp+20; the ldr at +0xce loads [r5, #4] vs [r6, r7]; the ldrb at +0xee uses r0 vs r3;
// 28 words differ (first +0x4c)
void func_02045384(Unk02044bd4 *a) {
    u16 t;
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
            Vec3 c = *r6->mUnk_214[0].mUnk_00->vfunc_08();
            if (v.x == c.x && v.y == c.y && v.z == c.z) {
                continue;
            }
            v = c;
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
