#include "main/code_0205e7f4.h"
#include "main/code_0205b6a0.h"
#include "main/code_0205a898.h"
#include "main/code_02007bc4.h"
#include "main/code_02017b34.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b5bec.h"
#include "main/code_020b62ac.h"
#include "main/code_02007558.h"
#include "registers.h"
#include "main/code_02047210.h"
#include "main/code_020147d4.h"
#include "main/code_020346f0.h"
#include "main/code_02001afc.h"
#include "main/code_0205e7e0.h"

#pragma thumb on

static const u8 data_020ddcfc[256] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x90, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xa4, 0x1a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xa9, 0x6a,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xaa, 0xaa, 0x01, 0x00, 0x00, 0x00, 0x00, 0x90, 0xaa, 0xaa, 0x06, 0x00, 0x00,
    0x00, 0x00, 0xa4, 0xaa, 0xaa, 0x1a, 0x00, 0x00, 0x00, 0x00, 0xa9, 0xaa, 0xaa, 0x6a, 0x00, 0x00, 0x00, 0x40, 0xaa,
    0xaa, 0xaa, 0xaa, 0x01, 0x00, 0x00, 0x90, 0xaa, 0xaa, 0xaa, 0xaa, 0x06, 0x00, 0x00, 0x00, 0x80, 0xaa, 0xaa, 0x02,
    0x00, 0x00, 0x00, 0x00, 0x80, 0xaa, 0xaa, 0x02, 0x00, 0x00, 0x00, 0x00, 0x80, 0xaa, 0xaa, 0x02, 0x00, 0x00, 0x00,
    0x00, 0x80, 0xaa, 0xaa, 0x02, 0x00, 0x00, 0x00, 0x00, 0x80, 0xaa, 0xaa, 0x02, 0x00, 0x00, 0x00, 0x00, 0x80, 0xaa,
    0xaa, 0x02, 0x00, 0x00, 0x00, 0x00, 0x80, 0xaa, 0xaa, 0x02, 0x00, 0x00, 0x00, 0x00, 0x80, 0xaa, 0xaa, 0x02, 0x00,
    0x00, 0x00, 0x00, 0x80, 0xaa, 0xaa, 0x02, 0x00, 0x00,
};

static const u8 data_020ddcf4[8] = {
    0x00, 0x00, 0x5a, 0x6b, 0xff, 0x7f, 0x00, 0x00,
};

Unk0205e7f4 *func_0205ed54(Unk0205e7f4 *a, Map *b) {
    a->mUnk_00 = b;
    a->mUnk_04 = 0;
    a->mUnk_06 = 0;
    a->mUnk_08 = 0;
    func_020b6494(&a->mUnk_0c);
    a->mUnk_1c = 0;
    a->mUnk_18 = a->mUnk_00->mUnk_0358;
    func_0205ebf0(a);
    return a;
}

Unk0205e7f4 *func_0205ed34(Unk0205e7f4 *a) {
    func_020b6468((Unk02007558 *) &a->mUnk_0c);
    if (a->mUnk_1c != 0) {
        func_020b20b0(a->mUnk_1c);
    }
    func_020b6480((Unk02007558 *) &a->mUnk_0c);
    return a;
}

void func_0205ebf0(Unk0205e7f4 *a) {
    s32 i;
    s32 n = a->mUnk_18;
    Unk0205e7f4C *r;
    Unk0205e7f4B *p;
    s32 v1;
    s32 z1;
    s32 z2;

    if (n == 0) {
        return;
    }
    Map *c = a->mUnk_00;
    Vec3 v = c->mUnk_19ec;
    r = (Unk0205e7f4C *) c->mUnk_0354;
    a->mUnk_1c = (Unk0205e7f4B *) func_020b20e8(n * 28);
    p = a->mUnk_1c;
    i = 0;
    v1 = v.z;
    z1 = 0;
    z2 = 0;
    for (; i < a->mUnk_18; i++, r++, p++) {
        Unk020519ccM *m = a->mUnk_00->func_020568dc(r->mUnk_00);
        p->mUnk_00 = v.x + (m->mUnk_14 << 12);
        p->mUnk_04 = v1 + (m->mUnk_16 << 12);
        p->mUnk_08 = v.x + ((m->mUnk_18 + 1) << 12);
        p->mUnk_0c = v1 + ((m->mUnk_1a + 1) << 12);
        p->mUnk_18 = 1;
        p->mUnk_19 = z1;
        p->mUnk_1b = z1;
        switch (m->mUnk_09) {
            case 0:
                p->mUnk_1a = 1;
                p->mUnk_0c += 0x4000;
                p->mUnk_10 = (p->mUnk_00 + p->mUnk_08) >> 1;
                p->mUnk_14 = p->mUnk_04 - 0x5000;
                break;
            case 4:
                p->mUnk_1a = 2;
                p->mUnk_04 -= 0x4000;
                p->mUnk_10 = (p->mUnk_00 + p->mUnk_08) >> 1;
                p->mUnk_14 = p->mUnk_0c + 0x5000;
                break;
            case 6:
                p->mUnk_1a = 3;
                p->mUnk_08 += 0x4000;
                p->mUnk_10 = p->mUnk_00 - 0x5000;
                p->mUnk_14 = (p->mUnk_04 + p->mUnk_0c) >> 1;
                break;
            case 2:
                p->mUnk_1a = 4;
                p->mUnk_00 -= 0x4000;
                p->mUnk_10 = p->mUnk_08 + 0x5000;
                p->mUnk_14 = (p->mUnk_04 + p->mUnk_0c) >> 1;
                break;
            default:
                p->mUnk_18 = z2;
                break;
        }
    }
}

void func_0205eab0(Unk0205e7f4 *a) {
    UnkStruct_02007bc4 *p = func_02017b34(&data_020f18ac->mUnk_60dc[data_020f18ac->mUnk_56e4]);
    Vec3 v = *p->vfunc_130();
    s32 i = 0;
    s32 z1 = 0;
    s32 z3 = 0;
    s32 z2 = 0;
    s32 z4 = 0;
    s32 v1;
    for (i = 0; i < a->mUnk_18; i++) {
        Unk0205e7f4B *q = &a->mUnk_1c[i];
        s32 g;
        s32 d;
        s32 t;
        s32 f;
        if (q->mUnk_18 == 0) {
            continue;
        }
        if (q->mUnk_00 <= v.x && q->mUnk_08 >= v.x && q->mUnk_04 <= (v1 = v.z) && q->mUnk_0c >= v1) {
            g = p->vfunc_138();
            switch (q->mUnk_1a) {
                case 1:
                    t = z1;
                    break;

                case 2:
                    t = -0x3244;
                    break;

                case 3:
                    t = -0x1922;
                    break;

                case 4:
                    t = 0x1922;
                    break;

                default:
                    f = z2;
                    goto done;
            }

            d = t - g;
            if (d > 0x3244) {
                d -= (d + 0x3244) / 0x6488 * 0x6488;
            } else if (d < -0x3244) {
                d += (((d < 0) ? (-d) : (d)) + 0x3244) / 0x6488 * 0x6488;
            }
            if (d < 0) {
                d = -d;
            }
            if (d < 0xc91) {
                f = 1;
            } else {
                f = z3;
            }
        done:
            if (f != 0) {
                q->mUnk_19 = 1;
                continue;
            }
        }
        q->mUnk_19 = z4;
    }
}

void func_0205e9fc(Unk0205e7f4 *a) {
    s32 i;

    a->mUnk_05 = 0;
    a->mUnk_06++;
    if (a->mUnk_06 == 30) {
        a->mUnk_06 = 0;
    }
    a->mUnk_08 = a->mUnk_06 * 68;
    for (i = 0; i < a->mUnk_18; i++) {
        Unk0205e7f4B *p = &a->mUnk_1c[i];
        if (p->mUnk_18 == 0) {
            continue;
        }
        if (p->mUnk_19 != 0) {
            if (p->mUnk_1b < 10) {
                p->mUnk_1b++;
            }
        } else if (p->mUnk_1b != 0) {
            p->mUnk_1b--;
        }
        if (p->mUnk_19 != 0 || p->mUnk_1b != 0) {
            a->mUnk_05 = 1;
        }
    }
    if (a->mUnk_05 != 0) {
        if (func_020b63b8(&a->mUnk_0c) == 0) {
            func_020b5fcc((Unk020b60f8 *) &a->mUnk_0c, 2, (s32) data_020ddcfc, 0x100, 0, 0);
            func_020b5f7c((Unk020b60f8 *) &a->mUnk_0c, (s32) data_020ddcf4, 8);
        }
    } else {
        func_020b6468((Unk02007558 *) &a->mUnk_0c);
    }
}

void func_0205e7f4(Unk0205e7f4 *a) {
    s32 i = 0;
    s32 k = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u32 t1;
    u32 t2;
    s32 p1;
    s32 p2;
    s32 p3;
    s32 p4;
    s32 q;
    s32 r;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 n;
    s32 b;
    if (func_0205e7ec(a) != 0) {
        return;
    }
    if (a->mUnk_05 == 0) {
        return;
    }
    t1 = func_020b63b8(&a->mUnk_0c);
    t2 = func_020b63a0(&a->mUnk_0c);
    if (t1 == 0) {
        return;
    }
    reg_G3_COLOR = 0x7fff;
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff7fff;
    reg_G3_TEXIMAGE_PARAM = (t1 >> 3) | 0x69200000;
    reg_G3_TEXPLTT_BASE = t2 >> 3;
    for (i = 0; i < a->mUnk_18; i++) {
        Unk0205e7f4B *p = &a->mUnk_1c[i];
        if (p->mUnk_18 == 0) {
            continue;
        }
        if (p->mUnk_19 == 0 && p->mUnk_1b == 0) {
            continue;
        }
        n = p->mUnk_1b * 0x3000 >> 12;
        if (n <= 0) {
            continue;
        }
        reg_G3_POLYGON_ATTR = 0x150000c0 | (n << 16);
        if (p->mUnk_1a == 1) {
            p1 = v8;
            p2 = v8;
            p3 = 0x20000;
            p4 = 0x20000;
            q = v8;
            r = -a->mUnk_08;
        } else if (p->mUnk_1a == 2) {
            p1 = 0x20000;
            p2 = 0x20000;
            p3 = v7;
            p4 = v7;
            q = v7;
            r = a->mUnk_08;
        } else if (p->mUnk_1a == 3) {
            p1 = 0x20000;
            p2 = v6;
            p3 = v6;
            p4 = 0x20000;
            q = -a->mUnk_08;
            r = v6;
        } else if (p->mUnk_1a == 4) {
            p1 = v5;
            p2 = 0x20000;
            p3 = 0x20000;
            p4 = v5;
            q = a->mUnk_08;
            r = v5;
        }
        reg_G3_MTX_PUSH = k;
        reg_G3_MTX_MODE = 2;
        b = p->mUnk_14 + r;
        reg_G3_MTX_TRANS = p->mUnk_10 + q;
        reg_G3_MTX_TRANS = k;
        reg_G3_MTX_TRANS = b;
        reg_G3_BEGIN_VTXS = 1;
        v2 = (u16) (p2 << 8 >> 16) << 16;
        reg_G3_TEXCOORD = (u16) (p1 << 8 >> 16) | v2;
        reg_G3_VTX_16 = 0x2000e000;
        reg_G3_VTX_16 = k;
        v3 = (u16) (p4 << 8 >> 16) << 16;
        reg_G3_TEXCOORD = (u16) (p1 << 8 >> 16) | v3;
        reg_G3_VTX_XY = 0xe000e000;
        v4 = (u16) (p3 << 8 >> 16);
        reg_G3_TEXCOORD = v4 | v3;
        reg_G3_VTX_XY = 0xe0002000;
        reg_G3_TEXCOORD = v4 | v2;
        reg_G3_VTX_XY = 0x20002000;
        reg_G3_END_VTXS = k;
        reg_G3_MTX_POP = 1;
    }
}
