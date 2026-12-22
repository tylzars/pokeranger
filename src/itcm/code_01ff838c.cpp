#include "itcm/code_01ff838c.h"
#include "registers.h"
#include "main/code_01ff8000.h"
#include "main/code_02006fd0.h"
#include "main/code_020b62ac.h"
#include "code_020c39b8.h"
#include "main/code_02007048.h"
#include "main/code_020a2fb4.h"
#include "main/code_020295fc.h"

#pragma thumb off

enum Unk01ff838cA {
    Unk01ff838cA_0,
    Unk01ff838cA_1,
};

static inline void func_01ff838c_inline(s32 a, s32 b, s32 c) {
    reg_G3_MTX_TRANS = a;
    reg_G3_MTX_TRANS = b;
    reg_G3_MTX_TRANS = c;
}

static inline void func_01ff838c_inline2(s32 a, s32 b, s32 c) {
    reg_G3_MTX_SCALE = a;
    reg_G3_MTX_SCALE = b;
    reg_G3_MTX_SCALE = c;
}

static inline s32 func_01ff838c_inline3(const Billboard *a) {
    return a->mUnk_84 & 0x10;
}

extern "C" void func_01ff838c(Billboard *a) {
    Unk01ff838cA d;
    s32 b, c;
    Unk020295fcJ *q;
    s32 e, f, h, i, k, s, l, t, u, w;

    if (a->mUnk_30 == 0) {
        return;
    }
    if ((a->mUnk_84 & 1) != 0 || (a->mUnk_84 & 0x200) != 0) {
        return;
    }
    if ((a->mUnk_84 & 0x80) == 0) {
        func_01ff8b04(a);
    }
    func_02006fd0(a);
    b = func_020b63b8((Unk020b63a0 *) &a->mUnk_3c);
    c = a->mUnk_48;
    if (c == 0) {
        c = func_020b63a0((Unk020b63a0 *) &a->mUnk_8c);
    }
    if (c == 0) {
        c = func_020b63a0((Unk020b63a0 *) &a->mUnk_3c);
    }
    if (b == 0 || c == 0) {
        return;
    }
    Vec3 v = *(Vec3 *) &a->mUnk_4c;
    d = (a->mUnk_84 & 0x20) ? Unk01ff838cA_0 : Unk01ff838cA_1;
    reg_G3_COLOR = a->mUnk_88;
    q = (Unk020295fcJ *) a->mUnk_38[a->mUnk_2a0.mUnk_00].mUnk_00;
    e = a->mUnk_38[a->mUnk_2a0.mUnk_00].mUnk_04;
    if ((a->mUnk_84 & 4) != 0) {
        f = 0;
        for (i = 0; i < e - 1; i++) {
            if (func_01ff838c_inline3(a) != 0) {
                f += a->mUnk_34[q[i].mUnk_00].mUnk_04;
            }
        }
    }
    h = 0;
    for (i = 0; i < e; i++) {
        s32 j = (a->mUnk_84 & 4) != 0 ? e - i - 1 : i;
        Unk020295fcJ *p;
        if ((a->mUnk_84 & 0x10) != 0) {
            if ((a->mUnk_84 & 4) != 0) {
                h = f;
                if (j > 0) {
                    f -= a->mUnk_34[q[j - 1].mUnk_00].mUnk_04;
                }
            }
            p = &q[j];
            reg_G3_TEXIMAGE_PARAM =
                (d << 29) | (((u32) (b + h) >> 3) | 0x4c000000 | (p->mUnk_02 << 20) | (p->mUnk_03 << 23) | 0xf0000);
            h += a->mUnk_34[p->mUnk_00].mUnk_04;
        } else {
            p = &q[j];
            h = a->mUnk_34[p->mUnk_00].mUnk_06;
            reg_G3_TEXIMAGE_PARAM =
                (d << 29) | (((u32) (b + h) >> 3) | 0x4c000000 | (p->mUnk_02 << 20) | (p->mUnk_03 << 23) | 0xf0000);
        }
        reg_G3_TEXPLTT_BASE = (u32) (c + p->mUnk_04 + (a->mUnk_87 << 5)) >> 4;
        k = 0;
        l = 0;
        s32 m = (a->mUnk_80 & 0xffff) >> 4;
        s16 *x = data_020df688;
        s32 n = x[m * 2 + 1];
        s32 o = x[m * 2];
        s = (8 << p->mUnk_02) << 12;
        t = (8 << p->mUnk_03) << 12;
        s32 r = (p->mUnk_06 & 2) ? 0 : 1;
        if ((p->mUnk_06 & 1) == 0) {
            k = s;
            s <<= 1;
            if (n <= o) {
                k += 0x1000;
                s += 0x1000;
            }
        }
        if (r != 0) {
            l = t;
            t <<= 1;
            if (n <= -o) {
                l += 0x1000;
                t += 0x1000;
            }
        }
        u = ((0x1000 << p->mUnk_02) << 12) >> 16;
        w = (-(0x1000 << p->mUnk_03) << 12) >> 16;
        l -= 0x1000;
        t -= 0x1000;
        s32 y8 = (p->mUnk_08 + (a->mUnk_2a0.mUnk_0a >> 8)) << 5;
        s32 z = (p->mUnk_0a + (a->mUnk_2a0.mUnk_0c >> 8)) << 5;
        if ((a->mUnk_84 & 2) != 0) {
            s32 y1 = a->mUnk_82;
            if ((z >> 5) >= -y1) {
                continue;
            }
            if (((w - z) >> 5) < y1) {
                l += (-(z + w) << 7) - (y1 << 12) + 0x1000;
                w = (s16) (z + (y1 << 5));
                t += 0x1000;
            }
        }
        reg_G3_MTX_PUSH = 0;
        reg_G3_MTX_MODE = 2;
        s32 z1 = MUL_FIXED12_ROUNDED(y8, a->mUnk_70);
        s32 z2 = MUL_FIXED12_ROUNDED(z, a->mUnk_74);
        if (a->mUnk_80 == 0) {
            func_01ff838c_inline(v.x + z1, v.y - z2, v.z);
        } else {
            func_01ff838c_inline(a->mUnk_4c + a->mUnk_7c, a->mUnk_50 - a->mUnk_7e, a->mUnk_54);
            G3_RotZ(o, n);
            func_01ff838c_inline(z1 - a->mUnk_7c, a->mUnk_7e - z2, 0);
        }
        s32 y2 = (t << 8) >> 16;
        s32 y3 = ((s - 0x1000) << 8) >> 16;
        s32 y4 = (l << 8) >> 16;
        s32 y5 = (s16) (w - 8);
        s32 y6 = ((k - 0x1000) << 8) >> 16;
        reg_G3_MTX_MODE = 1;
        func_01ff838c_inline(-16, 16, 0);
        func_01ff838c_inline2(a->mUnk_70, a->mUnk_74, a->mUnk_78);
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_TEXCOORD = (u16) y3 | ((u16) y2 << 16);
        reg_G3_VTX_10 = 0;
        reg_G3_TEXCOORD = (u16) y3 | ((u16) y4 << 16);
        reg_G3_VTX_XY = (u16) y5 << 16;
        reg_G3_TEXCOORD = (u16) y6 | ((u16) y4 << 16);
        reg_G3_VTX_XY = (u16) u | ((u16) y5 << 16);
        reg_G3_TEXCOORD = (u16) y6 | ((u16) y2 << 16);
        reg_G3_VTX_XY = (u16) u;
        reg_G3_END_VTXS = 0;
        reg_G3_MTX_POP = 1;
    }
}
