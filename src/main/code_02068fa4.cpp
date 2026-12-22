#include "main/code_02068fa4.h"
#include "main/code_02067a20.h"
#include "main/code_02067d10.h"
#include "main/code_02066ef0.h"
#include "main/code_020d580c.h"
#include "main/code_020d59ac.h"
#include "main/code_02003260.h"
#include "matrix_3x3_basic_3.h"
#include "main/code_020346f0.h"
#include "code_020c1750.h"
#include "main/code_0206ec18.h"
#include "main/code_020b2bb8.h"

#pragma thumb off

static inline s32 func_02068fa4_inline(s32 a, s32 b) {
    return (((s64) a * b) + 0x800) >> 12;
}

// non-matching: regs, sched: ldr r3, [r7] and ldr sl, [r7, #4] at +0x19c vs ldr sl, [r7] and ldr r9, [r7, #4]; ldr
// r9, [r7, #8] before the first smull vs ldr r2, [r7, #8] after the second smull; 21 words differ (first +0x19c)
void func_02068fa4(Unk02068fa4 *p) {
    Unk02068fa4_B *q = &p->mUnk_3c;
    Unk020b2bfc *r = &data_020f44bc->mUnk_04;
    u16 n;
    s32 t;
    s32 i;

    q->mUnk_10 = func_020b2bfc(r) | 1;
    q->mUnk_16 = 0x1000;
    if (!(q->mUnk_0d & 1)) {
        q->mUnk_16 += (func_020b2bb8(r, 16) << 23) >> 16;
    }
    q->mUnk_16 = ((s64) q->mUnk_16 * q->mUnk_18 + 0x800) >> 12;
    q->mUnk_c_4 = 0;
    if (func_020b2bd4(r, 16) == 0) {
        q->mUnk_c_4 = 1;
    }
    if (q->mUnk_1c < 0x30000) {
        q->mUnk_1c += q->mUnk_14;
    }
    q->mUnk_1a = 30;
    n = p->mUnk_38;
    if (n != 0 && n < 16) {
        switch (q->mUnk_c_0) {
            case 1:
                q->mUnk_1a = n * 2;
                break;
            default:
                q->mUnk_16 = (q->mUnk_16 * n) >> 4;
                break;
        }
    }
    func_020691d4(p);
    if (q->mUnk_1b != 0 && data_020f44bc->mUnk_6f2c != 0) {
        t = (q->mUnk_0d & 7) << 12;
        for (i = 0; i < 4; i++) {
            Unk0206549c *e = func_0206549c(&data_020f44bc->mUnk_6f2c->mUnk_798, q->mUnk_20[i]);
            if (e != 0) {
                if (t >= q->mUnk_1c) {
                    e->mUnk_44 &= ~1;
                } else {
                    e->mUnk_44 |= 1;
                    s32 a = q->mUnk_00;
                    s32 b = q->mUnk_04;
                    s32 k = (q->mUnk_12 >> 4) * 2;
                    s32 c = data_020df688[k + 1];
                    s32 d = data_020df688[k];
                    s32 x = a + func_02068fa4_inline(c, t);
                    s32 z = q->mUnk_08 + func_02068fa4_inline(d, t);
                    e->mUnk_00 = x;
                    e->mUnk_04 = b;
                    e->mUnk_08 = z;
                    t += 0x8000;
                }
            }
        }
    }
    q->mUnk_0d++;
}

void func_020691d4(Unk02068fa4 *p) {
    Unk02068fa4_B *q = &p->mUnk_3c;
    if (q->mUnk_0e == 0) {
        return;
    }
    if (q->mUnk_1c >= 0x30000) {
        q->mUnk_12 += q->mUnk_0e;
    }
}

void func_020691fc(Unk020691fc *p) {
    Unk02067cf4 r;
    u16 *q = &p->mUnk_3c;

    p->mUnk_3c += 1;
    if (p->mUnk_3c == 20) {
        *q = 0;
        func_02067418(&r, data_020f46b0, (Unk02003260A *) (func_02007818(&p->mUnk_138) ? p->mUnk_138 : 0), 300);
    }
}

void func_02069260(Unk02068fa4_F *p) {
    Unk02068fa4_C *q = &p->mUnk_3c;
    s32 i;
    Unk020b2bfc *r = &data_020f44bc->mUnk_04;
    s32 a;
    s32 b;

    q->mUnk_0c += func_020b2bd4(r, 0x100) + 0x300;
    q->mUnk_0e += func_020b2bd4(r, 0x200) + 0x400;
    q->mUnk_10 += func_020b2bd4(r, 0x300) + 0x500;
    q->mUnk_12 += func_020b2bd4(r, 0x400) + 0x700;
    for (i = 0; i < 16; i++) {
        Unk02068fa4_E *e = (Unk02068fa4_E *) ((u8 *) q + i * 14);
        e->mUnk_14 += e->mUnk_18;
        e->mUnk_16 -= e->mUnk_1a;
        if (e->mUnk_20 != 0) {
            if (e->mUnk_20 == 1) {
                e->mUnk_16 -= 16;
            }
        } else {
            a = data_020df688[(q->mUnk_10 >> 4) * 2];
            e->mUnk_14 += a >> 8;
            b = data_020df688[(q->mUnk_12 >> 4) * 2 + 1];
            e->mUnk_16 -= ((b + 0x1800 + func_020b2bb8(r, 0x800)) << 8) >> 16;
        }
    }
}

void func_020693b8(Unk02068fa4_H *p) {
    Unk02068fa4_G *q;
    Unk02068fa4_G *q2;
    MtxFx33 m;
    Vec3 v24;
    Vec3 v30;
    Vec3 v1;
    s32 x;
    s32 y;
    s32 z;
    s32 w;
    s32 i;

    u32 c = p->mUnk_3c;
    if (c < 70) {
        p->mUnk_3c = c + 1;
    }
    q = (Unk02068fa4_G *) &p->mUnk_3c;
    y = q->mUnk_2c.y - q->mUnk_14.y;
    z = q->mUnk_2c.z - q->mUnk_14.z;
    w = -y;
    x = q->mUnk_2c.x - q->mUnk_14.x;
    v24.y = w;
    v24.z = z;
    v24.x = x;
    m.mElements[6] = x;
    m.mElements[8] = w + z;
    v24.y = 0;
    VEC_Normalize(&v24, &v24);
    m.mElements[0] = -v24.z;
    m.mElements[7] = 0;
    m.mElements[4] = 0;
    m.mElements[3] = 0;
    m.mElements[2] = 0;
    m.mElements[1] = 0;
    m.mElements[5] = 0x1000;
    func_020695b0(_u32_div_f(p->mUnk_3c << 12, 69), 0x1000, &v30);
    MTX_MultVec33(&v30, &m, &v30);
    VEC_Add(&v30, &q->mUnk_14, &v30);
    func_0206ec18(&p->mUnk_130, &v30);
    q2 = (Unk02068fa4_G *) &p->mUnk_3c;
    if (q2->mUnk_74 != 0 && data_020f44bc->mUnk_6f2c != 0) {
        for (i = 0; i < 4; i++) {
            Unk0206549c *e = func_0206549c(&data_020f44bc->mUnk_6f2c->mUnk_798, q2->mUnk_78[i]);
            if (e != 0) {
                e->mUnk_44 |= 1;
                VEC_Subtract(&v30, &q->mUnk_14, &v1);
                VEC_MultAdd((((i << 12) / 4) + (p->mUnk_3c << 8)) & 0xfff, &v1, &q->mUnk_14, &v1);
                e->mUnk_00 = v1.x;
                e->mUnk_04 = v1.y;
                e->mUnk_08 = v1.z;
            }
        }
    }
}

void func_0206957c(Unk02068fa4 *p) {
    if (p->mUnk_38 != 0) {
        p->mUnk_38 -= 1;
        if (p->mUnk_38 == 0) {
            func_02067d10(p);
        }
    }
}

void func_020695b0(s32 a, s32 b, Vec3 *c) {
    s32 t;
    s32 m;
    s32 i;
    s16 d;
    s16 e;
    s16 h;
    s64 j;
    if (a < 0x800) {
        t = (s64) b * (a << 1) + 0x800 >> 12;
        m = data_020df688[(t << 3 >> 4) * 2];
        i = ((t << 6 & 0xffff) >> 4) * 2;
        e = data_020df688[i + 1];
        j = (s64) data_020df688[i];
        c->x = j * m + 0x800 >> 12;
        c->y = (s64) e * m + 0x800 >> 12;
        c->z = t;
        return;
    }
    if (a < 0xc00) {
        s32 u = 0x1000 - (a - 0x800 << 2);
        s32 f = ((s64) u << 18) + 0x800 >> 12;
        s32 g = (s64) f * b + 0x800 >> 12;
        m = data_020df688[(b << 3 >> 4) * 2];
        i = ((0x40000 - f + g & 0xffff) >> 4) * 2;
        d = data_020df688[i];
        h = data_020df688[i + 1];
        c->x = (s64) d * m + 0x800 >> 12;
        c->y = (s64) h * m + 0x800 >> 12;
        c->z = b;
        return;
    }
    {
        s32 u = a - 0x3000 & ~3;
        s32 f;
        i = ((u << 6 & 0xffff) >> 4) * 2;
        m = data_020df688[(b << 3 >> 4) * 2];
        f = (s64) m * data_020df688[i] + 0x800 >> 12;
        c->x = (s64) f * (0x1000 - u) + 0x800 >> 12;
        c->y = 0;
        c->z = b;
    }
}

char *func_02069788(char *p, const char *q) {
    func_020d59ac(p, "/pe/pe_");
    func_020d5918(p, q);
    return p;
}
