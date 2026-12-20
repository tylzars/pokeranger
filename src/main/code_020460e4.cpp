#include "main/code_020460e4.h"
#include "main/code_02003260.h"
#include "main/code_02045bc0.h"
#include "main/code_02045a9c.h"
#include "main/code_020b132c.h"
#include "main/code_02007818.h"
#include "main/code_020147d4.h"
#include "main/code_02046e3c.h"
#include "main/code_02001afc.h"

#pragma thumb off

// non-matching: size, frame: 0x28 bytes smaller, frame 0x30 not 0x4c and r10 is pushed; the 8-byte locals copied
// through stack slots (+16..+36 and +8..+28) are folded into registers; the pointer result is in r10 and the index
// product in r9, not r9 and r8
int func_020460e4(UnkStruct_02045bc0 *a, s32 b, Unk020346f0D *c, u32 d, u32 e, u32 f, u8 g, u8 h) {
    s32 r4 = 0;
    Unk020f18ac *p = data_020f18ac;
    s32 i = 0;
    s32 n = p->mUnk_56e2;
    s32 r8;
    for (; i < n; i++) {
        if (b == (p->mUnk_56e6 + 1)[i]) {
            break;
        }
    }
    if (d != 0) {
        Unk02003260A *x = func_020468f0(a, c, 0, b, g, h);
        s32 t = a->vfunc_12(b, c, x);
        r4 = (t & 2) != 0;
        if ((t & 1) != 0 && func_02045b08(a, b) != 0) {
            Vec3 v;
            r8 = b * 0x8c;
            *(Unk02003260A **) ((u8 *) a + r8 + 0x7c) = x;
            if (x != 0) {
                Unk020346f0D t1;
                Unk020346f0D t2;
                func_02007830((Unk02003260G *) ((u8 *) a + 0x80 + r8), (Unk02003260A *) x->vfunc_0c());
                t1.mUnk_00 = *(s32 *) ((u8 *) x + 0x18);
                t1.mUnk_04 = *(s32 *) ((u8 *) x + 0x1c);
                t2 = t1;
                c->mUnk_00 = t2.mUnk_00;
                c->mUnk_04 = t2.mUnk_04;
            }
            func_020b1468(&v, c->mUnk_00 << 12, c->mUnk_04 << 12, 0);
            a->vfunc_6(b, 0);
            a->vfunc_7(b, &v);
            a->vfunc_8(b, &v);
            *((u8 *) a + r8 + 9) = 0;
        }
    } else if (e != 0) {
        Unk02003260A *x = func_020468f0(a, c, 2, b, g, h);
        s32 t;
        Vec3 w;
        r4 = x != 0;
        func_020b1468(&w, c->mUnk_00 << 12, c->mUnk_04 << 12, 0);
        a->vfunc_8(b, &w);
        t = a->vfunc_14(b, x);
        if (func_02045b08(a, b) != 0) {
            if (t != 0 && x != *(Unk02003260A **) ((u8 *) a + b * 0x8c + 0x7c)) {
                u8 *q = (u8 *) a + 9 + b * 0x8c;
                if (*q == 0) {
                    a->vfunc_2(b);
                    *q = 1;
                }
            }
            Unk02003260G *v1 = (Unk02003260G *) ((u8 *) a + 0x80 + b * 0x8c);
            if (func_02007818(v1) != 0) {
                Unk02003260A *y = func_02007818(v1) != 0 ? v1->mUnk_00 : 0;
                Unk020346f0D t1;
                Unk020346f0D t2;
                Vec3 v;
                t1.mUnk_00 = y->mUnk_35c;
                t1.mUnk_04 = y->mUnk_360;
                t2 = t1;
                func_020b1468(&v, t2.mUnk_00 << 12, t2.mUnk_04 << 12, 0);
                a->vfunc_7(b, &v);
            }
        }
        if (t == 0) {
            u8 *q = (u8 *) a + 9 + b * 0x8c;
            if (*q != 0) {
                *q = 0;
                a->vfunc_4(b);
            }
        }
    } else if (f != 0) {
        Unk02003260A *x = func_020468f0(a, c, 1, b, g, h);
        r4 = x != 0;
        if (a->vfunc_13(b) != 0) {
            if (func_02045b08(a, b) != 0 && *((u8 *) a + b * 0x8c + 9) != 0) {
                a->vfunc_5(b);
            }
        } else {
            if (func_02045b08(a, b) != 0 && *((u8 *) a + b * 0x8c + 9) != 0) {
                a->vfunc_4(b);
            }
        }
        func_02007830((Unk02003260G *) ((u8 *) a + 0x80 + b * 0x8c), 0);
    }
    return r4;
}
