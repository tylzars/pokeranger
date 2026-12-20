#include "main/code_0201b174.h"
#include "main/code_020878ac.h"
#include "main/code_020b45b8.h"
#include "main/code_020b20e8.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020d579c.h"
#include "main/code_020d59ac.h"
#include "main/code_02001fb0.h"
#include "main/code_02002000.h"
#include "code_020cbe2c.h"
#include "main/code_02001afc.h"
#include "main/code_02001418.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 func_0201b174_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_0201b174_inline2(FSFile *f, s32 n) {
    return func_020b4554(f) * n;
}

// non-matching: regs: in the first loop the pointer stepped by 0x5c is in r2 and the counter in r3 (r3 and r2 in the
// other order); in the second and third loops that pointer is in r2, the outer counter in r1 and the inner counter in
// r3 (r3, r2 and r1 in the other order); 50 words differ, same size
s32 func_0201b174(Unk0201b174 *a) {
    FSFile f;
    FSFile h;
    u8 n[48];
    Unk020b4f84 g;
    s32 r = 0;
    s32 f0;
    s32 v1;
    u8 *d = 0;
    u32 e = 0;
    s32 n16;
    s32 m1;
    s32 j1;
    s32 k1;
    s32 m2;
    s32 j2;
    s32 m3;
    s32 j3;
    s32 c;
    s32 k2;
    s32 k3;
    s32 v;
    u8 *q;
    u8 *s;
    u32 *p;
    s32 r6;
    s32 i;

    if (a->mUnk_000 < 0x1039 || a->mUnk_000 > 0x103f) {
        func_020cbe2c(&f);
        if (func_020b45b8(&f, a->mUnk_164)) {
            r = 1;
            e = func_020b4554(&f);
            a->mUnk_138 = (u32 *) func_020b20e8(e);
            func_020b44a0(&f, a->mUnk_138, 0);
            DC_FlushRange(a->mUnk_138, e);
            d = (u8 *) a->mUnk_138;
            a->mUnk_14c = 0;
            a->mUnk_150 = 0;
            a->mUnk_154 = 0;
            a->mUnk_158 = 0;
            a->mUnk_15c = 0;
            v1 = r;
        } else {
            v1 = 2;
        }
        if (func_0201b174_inline(&f)) {
            FS_CloseFile(&f);
        }
    } else {
        func_020cbe2c(&h);
        if (func_020b45b8(&h, a->mUnk_164)) {
            a->mUnk_138 = (u32 *) func_020b20e8(func_0201b174_inline2(&h, 1));
            if (func_020b44a0(&h, a->mUnk_138, 0)) {
                DC_FlushRange(a->mUnk_138, func_020b4554(&h));
                r = 1;
                v1 = r;
            } else {
                v1 = 2;
            }
        } else {
            v1 = 2;
        }
        if (func_0201b174_inline(&h)) {
            FS_CloseFile(&h);
        }
        if (r == 0) {
            q = func_020d579c(a->mUnk_164, 0x2f);
            func_020d59ac(n, q != 0 ? q + 1 : a->mUnk_164);
            r6 = func_02001fb0(data_020f187c, (const char *) n);
            if (r6 == 0) {
                a->mUnk_138 = (u32 *) func_020b20e8(0x20);
            } else {
                a->mUnk_138 = (u32 *) func_020b20e8(r6);
            }
            switch (func_02002000(data_020f187c, a->mUnk_138, r6, (const char *) n)) {
                case 0:
                    if (r6 > 0) {
                        DC_FlushRange(a->mUnk_138, r6);
                        r = 1;
                        v1 = r;
                    } else {
                        v1 = 2;
                    }
                    break;
                case 1:
                case 3:
                case 4:
                    v1 = 2;
                    break;
                case 2:
                case 5:
                    v1 = 3;
                    break;
            }
        }
        if (r != 0) {
            p = a->mUnk_138;
            a->mUnk_14c = (u8 *) a->mUnk_138 + p[0];
            a->mUnk_150 = (u8 *) a->mUnk_138 + p[2];
            d = (u8 *) a->mUnk_138 + p[4];
            a->mUnk_154 = (u8 *) a->mUnk_138 + p[6];
            a->mUnk_158 = p[1];
            a->mUnk_15c = p[3];
            e = p[5];
        }
    }
    if (r != 0) {
        func_020b5124(&g);
        func_020b5148(&g, d, e);
        a->mUnk_104 = func_020b4fb0(&g, data_020e5250);
        a->mUnk_118 = func_020b4fb0(&g, data_020e525c);
        a->mUnk_11c = func_020b4fb0(&g, data_020e5268);
        q = func_020b4fb0(&g, data_020e5274);
        a->mUnk_12c = q != 0 ? (q - a->mUnk_11c) / 0x58 : 0;
        a->mUnk_120 = func_020b4fb0(&g, data_020e5284);
        q = func_020b4fb0(&g, data_020e528c);
        a->mUnk_132 = q != 0 ? (q - a->mUnk_120) / 0x5c : 0;
        c = a->mUnk_132;
        if (c != 0) {
            s = a->mUnk_120;
            n16 = q - s;
            if (((Unk0201b174D *) s)->mUnk_0c == 0 || ((Unk0201b174D *) s)->mUnk_0e == 0) {
                v = 0;
            } else {
                s32 f1;
                s32 f2;
                f0 = (u32) n16 % 0x50 == 0 ? 1 : 0;
                f1 = (u32) n16 % 0x54 == 0 ? 1 : 0;
                f2 = (u32) n16 % 0x5c == 0 ? 1 : 0;
                if (f0 && f1 && f2) {
                } else if (f0 && !f1 && !f2) {
                    v = 1;
                } else if (!f0 && f1 && !f2) {
                    v = 2;
                } else if (!f0 && !f1 && f2) {
                    v = 3;
                } else if (f0 && f1) {
                    v = 2;
                    s32 m = (u32) n16 / 0x50;
                    for (i = 0; i < m; i++) {
                        if (((Unk0201b174D *) (s + i * 0x50))->mUnk_0c == 0 ||
                            ((Unk0201b174D *) (s + i * 0x50))->mUnk_0e == 0) {
                            v = 1;
                            break;
                        }
                    }
                } else if (f0 && f2) {
                    v = 3;
                    for (i = 0; i < c; i++) {
                        if (((Unk0201b174D *) (s + i * 0x5c))->mUnk_0c == 0 ||
                            ((Unk0201b174D *) (s + i * 0x5c))->mUnk_0e == 0) {
                            v = 1;
                            break;
                        }
                    }
                } else if (f1 && f2) {
                    v = 3;
                    for (i = 0; i < c; i++) {
                        if (((Unk0201b174D *) (s + i * 0x5c))->mUnk_0c == 0 ||
                            ((Unk0201b174D *) (s + i * 0x5c))->mUnk_0e == 0) {
                            v = 2;
                            break;
                        }
                    }
                }
            }
            if (v == 0) {
                k1 = 0;
                m1 = (u32) n16 / 0x50;
                a->mUnk_13c = (Unk0201b174B *) func_020b20e8(m1 * 0x5c);
                {
                    Unk0201b174B *w = a->mUnk_13c;
                    Unk0201b174C *x = (Unk0201b174C *) s;
                    s32 i;
                    for (i = 0; i < m1;
                         i++, w = (Unk0201b174B *) ((u8 *) w + 0x5c), x = (Unk0201b174C *) ((u8 *) x + 0x50)) {
                        w->mUnk_00 = x->mUnk_00;
                        w->mUnk_02 = k1;
                        w->mUnk_04 = k1;
                        w->mUnk_06 = k1;
                        w->mUnk_08 = k1;
                        w->mUnk_0a = x->mUnk_04;
                        w->mUnk_0c = x->mUnk_08;
                        w->mUnk_0e = x->mUnk_0c;
                        w->mUnk_10 = x->mUnk_10;
                        w->mUnk_12 = k1;
                        w->mUnk_14 = x->mUnk_14;
                        w->mUnk_18 = k1;
                        w->mUnk_24 = k1;
                        w->mUnk_28 = x->mUnk_1c;
                        for (j1 = k1; j1 < 4; j1++) {
                            w->mUnk_2c[j1][0] = x->mUnk_20[j1][0];
                            w->mUnk_2c[j1][1] = x->mUnk_20[j1][1];
                            w->mUnk_2c[j1][2] = x->mUnk_20[j1][2];
                        }
                    }
                }
                a->mUnk_120 = (u8 *) a->mUnk_13c;
                a->mUnk_132 = m1;
            } else if (v == 1) {
                k2 = 0;
                m2 = (u32) n16 / 0x50;
                a->mUnk_13c = (Unk0201b174B *) func_020b20e8(m2 * 0x5c);
                {
                    Unk0201b174B *w = a->mUnk_13c;
                    Unk0201b174D *x = (Unk0201b174D *) s;
                    s32 i;
                    for (i = 0; i < m2;
                         i++, w = (Unk0201b174B *) ((u8 *) w + 0x5c), x = (Unk0201b174D *) ((u8 *) x + 0x50)) {
                        w->mUnk_00 = x->mUnk_00;
                        w->mUnk_02 = x->mUnk_02;
                        w->mUnk_04 = x->mUnk_04;
                        w->mUnk_06 = x->mUnk_06;
                        w->mUnk_08 = x->mUnk_08;
                        w->mUnk_0a = x->mUnk_0a;
                        w->mUnk_0c = x->mUnk_0c;
                        w->mUnk_0e = x->mUnk_0e;
                        w->mUnk_10 = x->mUnk_10;
                        w->mUnk_12 = x->mUnk_12;
                        w->mUnk_14 = x->mUnk_14;
                        w->mUnk_18 = k2;
                        w->mUnk_24 = x->mUnk_18;
                        w->mUnk_28 = x->mUnk_1c;
                        for (j2 = k2; j2 < 4; j2++) {
                            w->mUnk_2c[j2][0] = x->mUnk_20[j2][0];
                            w->mUnk_2c[j2][1] = x->mUnk_20[j2][1];
                            w->mUnk_2c[j2][2] = x->mUnk_20[j2][2];
                        }
                    }
                }
                a->mUnk_120 = (u8 *) a->mUnk_13c;
                a->mUnk_132 = m2;
            } else if (v == 2) {
                k3 = 0;
                m3 = (u32) n16 / 0x54;
                a->mUnk_13c = (Unk0201b174B *) func_020b20e8(m3 * 0x5c);
                {
                    Unk0201b174B *w = a->mUnk_13c;
                    Unk0201b174E *x = (Unk0201b174E *) s;
                    s32 i;
                    for (i = 0; i < m3;
                         i++, w = (Unk0201b174B *) ((u8 *) w + 0x5c), x = (Unk0201b174E *) ((u8 *) x + 0x54)) {
                        w->mUnk_00 = x->mUnk_00;
                        w->mUnk_02 = x->mUnk_02;
                        w->mUnk_04 = x->mUnk_04;
                        w->mUnk_06 = x->mUnk_06;
                        w->mUnk_08 = x->mUnk_08;
                        w->mUnk_0a = x->mUnk_0a;
                        w->mUnk_0c = x->mUnk_0c;
                        w->mUnk_0e = x->mUnk_0e;
                        w->mUnk_10 = x->mUnk_10;
                        w->mUnk_12 = x->mUnk_12;
                        w->mUnk_14 = x->mUnk_14;
                        w->mUnk_18 = x->mUnk_18;
                        w->mUnk_1c = k3;
                        w->mUnk_20 = k3;
                        w->mUnk_24 = x->mUnk_1c;
                        w->mUnk_28 = x->mUnk_20;
                        for (j3 = k3; j3 < 4; j3++) {
                            w->mUnk_2c[j3][0] = x->mUnk_24[j3][0];
                            w->mUnk_2c[j3][1] = x->mUnk_24[j3][1];
                            w->mUnk_2c[j3][2] = x->mUnk_24[j3][2];
                        }
                    }
                }
                a->mUnk_120 = (u8 *) a->mUnk_13c;
                a->mUnk_132 = m3;
            }
        }
        a->mUnk_124 = func_020b4fb0(&g, data_020e5298);
        a->mUnk_110 = func_020b4fb0(&g, data_020e52a4);
        q = func_020b4fb0(&g, data_020e52b4);
        a->mUnk_128 = q != 0 ? (q - a->mUnk_110) / 0x30 : 0;
        a->mUnk_114 = func_020b4fb0(&g, data_020e52c4);
        q = func_020b4fb0(&g, data_020e52d4);
        a->mUnk_12a = q != 0 ? (q - a->mUnk_114) / 0x10 : 0;
        a->mUnk_108 = func_020b4fb0(&g, data_020e52e4);
        q = func_020b4fb0(&g, data_020e52f0);
        a->mUnk_12e = q != 0 ? (q - a->mUnk_108) / 0x3c : 0;
        a->mUnk_10c = func_020b4fb0(&g, data_020e52fc);
        q = func_020b4fb0(&g, data_020e5304);
        a->mUnk_130 = q != 0 ? (q - a->mUnk_10c) / 0x40 : 0;
        a->mUnk_134 = &a->mUnk_104;
    }
    return v1;
}

#pragma thumb off
