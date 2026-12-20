#include "itcm/code_01ff838c.h"
#include "registers.h"
#include "main/code_01ff8000.h"
#include "main/code_02006fd0.h"
#include "main/code_020b63a0.h"
#include "code_020c39b8.h"
#include "main/code_02007048.h"
#include "main/code_020a2fb4.h"

#pragma thumb off

// non-matching: size, frame: sub sp #124 vs #108; 0x6e8 vs 0x6a8; mov r9, r0 vs mov sl, r0; ldr fp, [r9, #72] vs ldr
// r9, [sl, #72]; the 12-byte copy at +0x8c: ldr r0, [r9, #76] vs add r0, sl, #76 and ldm
extern "C" void func_01ff838c(Unk02007048 *a) {
    Unk02007048E *p, *q;
    Vec3 v, *pv;
    s32 b, c, d, e, f, g, h, i, j, k, l, m, n, o, r, s, t, u, w;
    s16 *x;
    s32 y, z, y1, z1, z2, y2, y3, y4, y5, y6, y7;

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
    pv = (Vec3 *) &a->mUnk_4c;
    v = *pv;
    reg_G3_COLOR = a->mUnk_88;
    d = (a->mUnk_84 & 0x20) == 0;
    q = (Unk02007048E *) a->mUnk_38[a->mUnk_2a0.mUnk_00].mUnk_00;
    e = a->mUnk_38[a->mUnk_2a0.mUnk_00].mUnk_04;
    f = 0;
    if ((a->mUnk_84 & 4) != 0) {
        f = 0;
        for (g = 0; g < e - 1; g++) {
            if ((a->mUnk_84 & 0x10) != 0) {
                f += a->mUnk_34[q[g].mUnk_00].mUnk_04;
            }
        }
    }
    h = 0;
    for (i = 0; i < e; i++) {
        j = i;
        if ((a->mUnk_84 & 4) != 0) {
            j = e - i - 1;
        }
        if ((a->mUnk_84 & 0x10) != 0) {
            if ((a->mUnk_84 & 4) != 0) {
                h = f;
                if (j > 0) {
                    f -= a->mUnk_34[q[j - 1].mUnk_00].mUnk_04;
                }
            }
            p = &q[j];
            reg_G3_TEXIMAGE_PARAM =
                (d << 29) | (((b + h) >> 3) | 0x4c000000 | (p->mUnk_02 << 20) | (p->mUnk_03 << 23) | 0xf0000);
            h += a->mUnk_34[p->mUnk_00].mUnk_04;
        } else {
            p = &q[j];
            h = a->mUnk_34[p->mUnk_00].mUnk_06;
            reg_G3_TEXIMAGE_PARAM =
                (d << 29) | (((b + h) >> 3) | 0x4c000000 | (p->mUnk_02 << 20) | (p->mUnk_03 << 23) | 0xf0000);
        }
        reg_G3_TEXPLTT_BASE = (u32) (c + p->mUnk_04 + (a->mUnk_87 << 5)) >> 4;
        k = 0;
        l = 0;
        m = (a->mUnk_80 & 0xffff) >> 4;
        x = data_020df688;
        n = x[m * 2 + 1];
        o = x[m * 2];
        r = (p->mUnk_06 & 2) ? 0 : 1;
        s = 8 << p->mUnk_02;
        s <<= 12;
        t = 8 << p->mUnk_03;
        t <<= 12;
        if ((p->mUnk_06 & 1) == 0) {
            k = s;
            if (n <= o) {
                k += 0x1000;
            }
            s <<= 1;
            if (n <= o) {
                s += 0x1000;
            }
        }
        if (r != 0) {
            l = t;
            if (n <= -o) {
                l += 0x1000;
            }
            t <<= 1;
            if (n <= -o) {
                t += 0x1000;
            }
        }
        u = ((0x1000 << p->mUnk_02) << 12) >> 16;
        w = (-(0x1000 << p->mUnk_03) << 12) >> 16;
        l -= 0x1000;
        t -= 0x1000;
        y = (p->mUnk_08 + (a->mUnk_2a0.mUnk_0a >> 8)) << 5;
        z = (p->mUnk_0a + (a->mUnk_2a0.mUnk_0c >> 8)) << 5;
        if ((a->mUnk_84 & 2) != 0) {
            y1 = a->mUnk_82;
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
        z1 = MUL_FIXED12_ROUNDED(y, a->mUnk_70);
        z2 = MUL_FIXED12_ROUNDED(z, a->mUnk_74);
        if (a->mUnk_80 == 0) {
            reg_G3_MTX_TRANS = v.x + z1;
            reg_G3_MTX_TRANS = v.y - z2;
            reg_G3_MTX_TRANS = v.z;
        } else {
            reg_G3_MTX_TRANS = a->mUnk_4c + a->mUnk_7c;
            reg_G3_MTX_TRANS = a->mUnk_50 - a->mUnk_7e;
            reg_G3_MTX_TRANS = a->mUnk_54;
            G3_RotZ(o, n);
            reg_G3_MTX_TRANS = z1 - a->mUnk_7c;
            reg_G3_MTX_TRANS = a->mUnk_7e - z2;
            reg_G3_MTX_TRANS = 0;
        }
        y2 = (u16) ((t << 8) >> 16);
        y3 = (u16) (((s - 0x1000) << 8) >> 16);
        y4 = (u16) ((l << 8) >> 16);
        y5 = (u16) (s16) (w - 8);
        y6 = (u16) (((k - 0x1000) << 8) >> 16);
        y7 = (u16) u;
        reg_G3_MTX_MODE = 1;
        reg_G3_MTX_TRANS = -16;
        reg_G3_MTX_TRANS = 16;
        reg_G3_MTX_TRANS = 0;
        reg_G3_MTX_SCALE = a->mUnk_70;
        reg_G3_MTX_SCALE = a->mUnk_74;
        reg_G3_MTX_SCALE = a->mUnk_78;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_TEXCOORD = y3 | (y2 << 16);
        reg_G3_VTX_10 = 0;
        reg_G3_TEXCOORD = y3 | (y4 << 16);
        reg_G3_VTX_XY = y5 << 16;
        reg_G3_TEXCOORD = y6 | (y4 << 16);
        reg_G3_VTX_XY = y7 | (y5 << 16);
        reg_G3_TEXCOORD = y6 | (y2 << 16);
        reg_G3_VTX_XY = y7;
        reg_G3_END_VTXS = 0;
        reg_G3_MTX_POP = 1;
    }
}
