#include "main/code_02053f70.h"
#include "main/code_020b20e8.h"
#include "main/code_02006e80.h"
#include "main/code_0201d69c.h"
#include "main/code_020878ac.h"
#include "cpu_copy_fill_2.h"
#include "code_020c833c.h"
#include "main/code_0201c968.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201cf50.h"
#include "main/code_0201d5c4.h"
#include "main/code_02065b34.h"
#include "main/code_020b20b0.h"
#include "main/code_020b6508.h"
#include "main/code_0201dba4.h"
#include "main/code_0201ce4c.h"
#include "main/code_02055b0c.h"
#include "main/code_02065d68.h"
#include "main/code_02050400.h"
#include "main/code_020b11c4.h"
#include "fixed_vector_math.h"
#include "registers.h"
#include "itcm/code_01ffb4f0.h"

#pragma thumb on

enum Unk020555a8A { Unk020555a8A_0 };

MapBg::MapBg(Unk02096248C *b) {
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    s32 i;
    s32 j;
    s32 k;
    Unk02096248D t;
    mUnk_0c = 0;
    mUnk_10 = *b;
    mUnk_40 = 0;
    mUnk_41 = 1;
    mUnk_42 = 1;
    mUnk_43 = 1;
    mUnk_44 = 0;
    mUnk_58 = 0;
    mUnk_5a = 0;
    mUnk_60 = 0;
    mUnk_64 = 0;
    mUnk_68 = 0;
    mUnk_74 = 0;
    mUnk_78 = 0;
    mUnk_7c = 0;
    mUnk_80 = 0;
    mUnk_8c = 0;
    mUnk_90 = 0;
    mUnk_94 = 0;
    mUnk_d8 = 0x7fff;
    mUnk_dc = 0;
    mUnk_e0 = 0x1000;
    Unk02096248E *p = mUnk_f8;
    do {
        p->mUnk_34 = 0;
        p->mUnk_30 = p->mUnk_34;
        p->mUnk_38 = 0;
        p++;
    } while (p != &mUnk_f8[16]);
    func_0205539c(this, b->mUnk_02, 0x40, 0x40, 0x10000);
    if (mUnk_10.mUnk_01 != 0) {
        mUnk_64 = func_020b20e8(2);
        *(s16 *) mUnk_64 = 0;
        DC_FlushRange(mUnk_64, 1);
        mUnk_68 = func_020b20e8(0x80);
        for (c = 0; c < 32; c++) {
            ((s16 *) mUnk_68)[c] = 0;
        }
        DC_FlushRange(mUnk_68, 32);
        mUnk_88 = mUnk_64;
        mUnk_70 = mUnk_68;
    } else if (((const Unk02096248C *) &mUnk_10)->mUnk_28 == 0) {
        mUnk_e4.mUnk_00 = 0;
        mUnk_e4.mUnk_02 = 0xff;
        mUnk_e4.mUnk_0c[1] = 0;
        mUnk_e4.mUnk_0c[0] = mUnk_e4.mUnk_0c[1];
        mUnk_e4.mUnk_0c[2] = 15;
        mUnk_e4.mUnk_0c[3] = 31;
        mUnk_e4.mUnk_04[1] = 0;
        mUnk_e4.mUnk_04[0] = mUnk_e4.mUnk_04[1];
        mUnk_e4.mUnk_04[2] = mUnk_10.mUnk_20 - 1;
        mUnk_e4.mUnk_04[3] = mUnk_10.mUnk_22 - 1;
        if (mUnk_10.mUnk_00 != 0) {
            t = mUnk_e4;
        } else {
            t = func_02055b20(mUnk_10.mUnk_2c, mUnk_10.mUnk_20, mUnk_10.mUnk_10);
        }
        if (((const Unk02096248D *) &t)->mUnk_0c[0] != -1) {
            mUnk_e4.mUnk_0c[0] = t.mUnk_0c[0];
            mUnk_e4.mUnk_0c[1] = t.mUnk_0c[1];
            mUnk_e4.mUnk_0c[2] = t.mUnk_0c[2];
            mUnk_e4.mUnk_0c[3] = t.mUnk_0c[3];
            d = mUnk_e4.mUnk_0c[2] - mUnk_e4.mUnk_0c[0] + 1;
            e = mUnk_e4.mUnk_0c[3] - mUnk_e4.mUnk_0c[1] + 1;
            f = mUnk_10.mUnk_10;
            f = f * (d * e);
            mUnk_60 = func_020b20e8(f);
            if (d == 16) {
                MI_CpuCopy8((u8 *) mUnk_10.mUnk_08 + mUnk_10.mUnk_10 * (mUnk_e4.mUnk_0c[0] + mUnk_e4.mUnk_0c[1] * 16),
                            mUnk_60, f);
            } else {
                for (c = 0; c < e; c++) {
                    MI_CpuCopy8((u8 *) mUnk_10.mUnk_08 +
                                    mUnk_10.mUnk_10 * (mUnk_e4.mUnk_0c[0] + (mUnk_e4.mUnk_0c[1] + c) * 16),
                                (u8 *) mUnk_60 + mUnk_10.mUnk_10 * (c * d), d * mUnk_10.mUnk_10);
                }
            }
            DC_FlushRange(mUnk_60, f);
        } else {
            mUnk_60 = 0;
        }
        if (((const Unk02096248D *) &t)->mUnk_00 != -1) {
            mUnk_e4.mUnk_00 = t.mUnk_00;
            mUnk_e4.mUnk_02 = t.mUnk_02;
            g = (mUnk_e4.mUnk_02 - mUnk_e4.mUnk_00 + 1) * 2;
            mUnk_64 = func_020b20e8(g * 2);
            MI_CpuCopy8((u8 *) mUnk_10.mUnk_14 + mUnk_e4.mUnk_00, mUnk_64, g);
            DC_FlushRange(mUnk_64, g);
        } else {
            mUnk_64 = 0;
        }
        if (((const Unk02096248D *) &t)->mUnk_04[0] != -1) {
            mUnk_e4.mUnk_04[0] = t.mUnk_04[0];
            mUnk_e4.mUnk_04[1] = t.mUnk_04[1];
            mUnk_e4.mUnk_04[2] = t.mUnk_04[2];
            mUnk_e4.mUnk_04[3] = t.mUnk_04[3];
            h = mUnk_e4.mUnk_04[2] - mUnk_e4.mUnk_04[0] + 1;
            i = mUnk_e4.mUnk_04[3] - mUnk_e4.mUnk_04[1] + 1;
            j = h * i * 2;
            mUnk_68 = func_020b20e8(j * 2);
            if (h == mUnk_10.mUnk_20) {
                MI_CpuCopy8((u8 *) mUnk_10.mUnk_1c + (mUnk_e4.mUnk_04[0] + mUnk_e4.mUnk_04[1] * mUnk_10.mUnk_20) * 2,
                            mUnk_68, j);
            } else {
                for (c = 0; c < i; c++) {
                    MI_CpuCopy8((u8 *) mUnk_10.mUnk_1c +
                                    (mUnk_e4.mUnk_04[0] + mUnk_10.mUnk_20 * (mUnk_e4.mUnk_04[1] + c)) * 2,
                                (u8 *) mUnk_68 + c * h * 2, h * 2);
                }
            }
            DC_FlushRange(mUnk_68, j);
        } else {
            mUnk_68 = 0;
        }
        if (mUnk_10.mUnk_00 != 0) {
            mUnk_6c = mUnk_60;
            mUnk_88 = mUnk_64;
            mUnk_70 = mUnk_68;
        } else {
            mUnk_6c = (void *) mUnk_10.mUnk_08;
            mUnk_88 = (void *) mUnk_10.mUnk_14;
            mUnk_70 = (void *) mUnk_10.mUnk_1c;
        }
    } else {
        c = mUnk_10.mUnk_28 * 8;
        mUnk_84 = 256 / c;
        mUnk_86 = 192 / c;
        while (mUnk_10.mUnk_28 * (mUnk_10.mUnk_28 * ((mUnk_84 + 1) * (mUnk_86 + 1))) < 0x400) {
            mUnk_84++;
            mUnk_86++;
        }
        c = (mUnk_84 * mUnk_86) * 2;
        mUnk_78 = func_020b20e8(c);
        mUnk_7c = func_020b20e8(c);
        c = mUnk_10.mUnk_24 * mUnk_10.mUnk_26;
        mUnk_80 = (s16 *) func_020b20e8(c * 2);
        for (d = 0; d < c; d++) {
            mUnk_80[d] = -1;
        }
        c = c * mUnk_10.mUnk_28;
        mUnk_74 = func_020b20e8(mUnk_10.mUnk_28 * c * 2);
        mUnk_88 = (void *) mUnk_10.mUnk_14;
    }
    k = 0;
    if (mUnk_10.mUnk_01 == 0) {
        if (mUnk_10.mUnk_28 == 0 || mUnk_10.mUnk_28 > 0) {
            s32 m;
            s32 v;
            s32 u;
            s32 r;
            s32 w;
            u16 *q;
            s32 n;
            m = 31;
            q = (u16 *) ((u8 *) mUnk_10.mUnk_14 + 2);
            n = (u32) mUnk_10.mUnk_18 >> 1;
            s32 x = 31;
            s32 y = 31;
            s32 z = 31;
            for (c = 1; c < n; c++, q++) {
                u = *q;
                v = u & x;
                w = (u >> 5) & y;
                r = (u >> 10) & z;
                if (v > w) {
                    if (v <= r) {
                        v = r;
                    }
                } else {
                    if (w <= r) {
                        w = r;
                    }
                    v = w;
                }
                if (m > v) {
                    m = v;
                    k = c;
                }
            }
        }
    }
    u8 *o = mUnk_98;
    for (Unk020555a8A l = Unk020555a8A_0; (u32) l < 0x40; l = (Unk020555a8A) (l + 1)) {
        *o = k;
        o++;
    }
    mUnk_dc = func_020b20e8(mUnk_10.mUnk_18 & ~1);
    MIi_CpuCopy16((u8 *) mUnk_10.mUnk_14, mUnk_dc, mUnk_10.mUnk_18);
}

#pragma thumb off

MapBg::~MapBg() {
    if (mUnk_78 != 0) {
        func_020b20b0(mUnk_78);
    }
    if (mUnk_7c != 0) {
        func_020b20b0(mUnk_7c);
    }
    if (mUnk_80 != 0) {
        func_020b20b0(mUnk_80);
    }
    if (mUnk_74 != 0) {
        func_020b20b0(mUnk_74);
    }
    if (mUnk_60 != 0) {
        func_020b20b0(mUnk_60);
    }
    if (mUnk_64 != 0) {
        func_020b20b0(mUnk_64);
    }
    if (mUnk_68 != 0) {
        func_020b20b0(mUnk_68);
    }
    if (mUnk_dc != 0) {
        func_020b20b0(mUnk_dc);
    }
    if (mUnk_0c != 0) {
        func_0201c970(data_020f18bc, (Unk020b5214B **) mUnk_0c);
        mUnk_0c = 0;
    }
    Unk020f458c *d = data_020f458c;
    func_02065bc8(d, func_02055b0c(mUnk_46));
}

void func_0205539c(MapBg *a, s32 b, s32 c, s32 d, s32 e) {
    a->mUnk_46 = b;
    a->mUnk_48 = c;
    a->mUnk_4a = d;
    a->mUnk_4c = e;
    func_0201d5e0(*a, a->mUnk_46);
}

s32 func_020552dc(MapBg *a) {
    u32 b = a->mUnk_4c;
    u32 c = a->mUnk_10.mUnk_0c;
    if (c >= b) {
        c = b;
    }
    if (a->mUnk_0c == 0) {
        a->mUnk_0c = (s32) func_0201c9b8(data_020f18bc, a->mUnk_46, b, 64);
    }
    if (a->mUnk_0c != 0) {
        if (a->mUnk_46 == 2) {
            func_020b6674(data_020f5008, 64, (s32) a->mUnk_6c, func_0201cf50((Unk0201cf50 *) a->mUnk_0c), c);
        } else if (a->mUnk_46 == 3) {
            func_020b6674(data_020f5008, 65, (s32) a->mUnk_6c, func_0201cf50((Unk0201cf50 *) a->mUnk_0c), c);
        }
        return 1;
    }
    return 0;
}

s32 func_02055080(MapBg *a, s32 b) {
    void (*f)(s32, s32, s32);
    s32 m = a->mUnk_46;
    s32 i;
    s32 o;
    s32 n;
    s32 j;
    s32 p;
    s32 q;
    s32 r;
    s32 c;
    s32 d;
    if (m == 2) {
        f = func_02055050;
    } else if (m == 3) {
        f = func_02055020;
    } else {
        return 0;
    }
    q = a->mUnk_10.mUnk_28;
    o = (q * q) << 6;
    n = a->mUnk_84 * a->mUnk_86;
    p = a->mUnk_4c;
    if (n * o + 64 > p) {
        n = p / o;
    }
    if (a->mUnk_0c == 0) {
        a->mUnk_0c = (s32) func_0201c9b8(data_020f18bc, m, p, 64);
    }
    if (a->mUnk_0c == 0) {
        return 0;
    }
    r = func_0201cf50((Unk0201cf50 *) a->mUnk_0c);
    f((s32) a->mUnk_98, 0, 64);
    if (b != 0) {
        for (i = 0; i < n; i++) {
            s32 x = a->mUnk_10.mUnk_08 + o * ((s16 *) a->mUnk_7c)[i];
            s32 y = r + 64 + i * o;
            s32 z = o;
            j = i;
            while (j < n - 1 && ((s16 *) a->mUnk_7c)[j] + 1 == ((s16 *) a->mUnk_7c)[j + 1]) {
                z += o;
                i++;
                j++;
            }
            f(x, y, z);
        }
    } else {
        for (c = 0; c < n; c++) {
            if (((s16 *) a->mUnk_7c)[c] != -1 && ((s16 *) a->mUnk_78)[c] != ((s16 *) a->mUnk_7c)[c]) {
                s32 x = a->mUnk_10.mUnk_08 + o * ((s16 *) a->mUnk_7c)[c];
                s32 y = r + 64 + c * o;
                s32 z = o;
                d = c;
                while (d < n - 1 && ((s16 *) a->mUnk_7c)[d] + 1 == ((s16 *) a->mUnk_7c)[d + 1]) {
                    if (((s16 *) a->mUnk_78)[c] == ((s16 *) a->mUnk_7c)[c]) {
                        break;
                    }
                    z += o;
                    c++;
                    d++;
                }
                f(x, y, z);
            }
        }
    }
    for (i = 0; i < n; i++) {
        if (((s16 *) a->mUnk_7c)[i] != -1) {
            if (((s16 *) a->mUnk_78)[i] != ((s16 *) a->mUnk_7c)[i]) {
                a->mUnk_80[((s16 *) a->mUnk_78)[i]] = -1;
            }
            ((s16 *) a->mUnk_78)[i] = ((s16 *) a->mUnk_7c)[i];
        }
    }
    return 1;
}

void func_02055050(s32 a, s32 b, s32 c) {
    func_020b6674(data_020f5008, 64, a, b, c);
}

void func_02055020(s32 a, s32 b, s32 c) {
    func_020b6674(data_020f5008, 65, a, b, c);
}

s32 func_02054fd0(MapBg *a) {
    void (*f)(s32, s32, s32);
    if (a->mUnk_46 == 2) {
        f = func_02055050;
    } else if (a->mUnk_46 == 3) {
        f = func_02055020;
    } else {
        return 0;
    }
    f((s32) a->mUnk_98, 0, 0x40);
    return 1;
}

s32 func_02054f8c(MapBg *a) {
    if (a->mUnk_10.mUnk_01 != 0) {
        return func_02054fd0(a);
    }
    if (a->mUnk_10.mUnk_28 == 0) {
        return func_020552dc(a);
    }
    return func_02055080(a, func_02054d94(a));
}

void func_02054efc(MapBg *a) {
    func_020b6750(data_020f5008, 66);
    if (a->mUnk_46 == 2) {
        func_020b6674(data_020f5008, 67, (s32) a->mUnk_dc, 0x4000, a->mUnk_10.mUnk_18);
    } else if (a->mUnk_46 == 3) {
        func_020b6674(data_020f5008, 67, (s32) a->mUnk_dc, 0x6000, a->mUnk_10.mUnk_18);
    }
    func_020b6750(data_020f5008, 68);
}

void func_02054e6c(MapBg *a) {
    func_020b6750(data_020f5008, 66);
    if (a->mUnk_46 == 2) {
        func_020b6674(data_020f5008, 67, (s32) a->mUnk_dc, 0x4000, a->mUnk_10.mUnk_18);
    } else if (a->mUnk_46 == 3) {
        func_020b6674(data_020f5008, 67, (s32) a->mUnk_dc, 0x6000, a->mUnk_10.mUnk_18);
    }
    func_020b6750(data_020f5008, 68);
}

void func_02054ddc(MapBg *a) {
    func_020b6750(data_020f5008, 66);
    if (a->mUnk_46 == 2) {
        func_020b6674(data_020f5008, 67, (s32) a->mUnk_dc, 0x4000, a->mUnk_10.mUnk_18);
    } else if (a->mUnk_46 == 3) {
        func_020b6674(data_020f5008, 67, (s32) a->mUnk_dc, 0x6000, a->mUnk_10.mUnk_18);
    }
    func_020b6750(data_020f5008, 68);
}

s32 func_02054d9c(MapBg *a) {
    if (a->mUnk_10.mUnk_01 != 0) {
        func_02054ddc(a);
    } else if (a->mUnk_10.mUnk_28 == 0) {
        func_02054efc(a);
    } else {
        func_02054e6c(a);
    }
    return 1;
}
#pragma thumb on

#pragma thumb off

static inline s32 func_0205407c_inline(Unk02096248F *a) {
    s32 r = 1;
    if (a != 0) {
        if (a->mUnk_00 != 2) {
            r = 0;
        }
    }
    return r;
}

u8 func_02054d94(MapBg *a) {
    return a->mUnk_41;
}

u8 func_02054d8c(MapBg *a) {
    return a->mUnk_42;
}

void func_02054d80(MapBg *a) {
    a->mUnk_41 = 0;
}

void func_02054d74(MapBg *a) {
    a->mUnk_42 = 0;
}

void func_02054be0(MapBg *a, s32 b, s32 c) {
    s16 *n;
    s32 d;
    s32 h;
    s32 e;
    s32 m;
    s32 i;
    s32 f;
    s32 g;
    s32 j;
    s32 k;
    s32 l;
    a->mUnk_58 = (b / 8) << 3;
    a->mUnk_5a = (c / 8) << 3;
    a->mUnk_5c = a->mUnk_58 / 8 - (a->mUnk_48 >> 1);
    a->mUnk_5e = a->mUnk_5a / 8 - (a->mUnk_4a >> 1);
    a->mUnk_54 = b - a->mUnk_58;
    a->mUnk_56 = c - a->mUnk_5a;
    d = e = 0;
    f = a->mUnk_5c;
    g = a->mUnk_48;
    h = a->mUnk_5e;
    j = f + g;
    k = h + a->mUnk_4a;
    if (f < 0) {
        d -= f;
        f = 0;
    }
    n = (s16 *) a->mUnk_70;
    if (j > a->mUnk_10.mUnk_20) {
        j = a->mUnk_10.mUnk_20;
    }
    if (h < 0) {
        e = e - h;
        h = 0;
    }
    if (k > a->mUnk_10.mUnk_22) {
        k = a->mUnk_10.mUnk_22;
    }
    l = j - f;
    m = k - h;
    if (l > 0 && m > 0) {
        for (i = 0; i < m; i++) {
            s32 p = (s32) (n + a->mUnk_10.mUnk_20 * (h + i) + f);
            s32 q = (d + a->mUnk_48 * (e + i)) * 2;
            if (a->mUnk_46 == 2) {
                func_020b6674(data_020f5008, 58, p, q, l * 2);
            } else if (a->mUnk_46 == 3) {
                func_020b6674(data_020f5008, 59, p, q, l * 2);
            }
        }
    }
}

// non-matching: size, frame: 0x4dc vs 0x4cc; the ldrsh at +0xb8 before the bl at +0xc4 vs after it; the str at +0xe8
// and +0xf8: [sp, #4] and [sp, #8] vs [sp, #12] and [sp, #16]; the mov r0, #0 at +0x300 vs a strh and an ldrh of sp+36
// at +0x2e8 and +0x2f4; the str at +0x304: [sp, #12] vs [sp, #20]
void func_02054714(MapBg *a, s32 b, s32 c) {
    s32 d;
    s32 e;
    s32 g;
    s32 f;
    s32 h;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    s32 n;
    s32 o;
    s32 p;
    s32 q;
    s16 *s;
    s16 *r;
    s16 *t;
    s16 u = 0;
    s32 v;
    d = a->mUnk_10.mUnk_28 << 3;
    a->mUnk_58 = (b / d) * d;
    a->mUnk_5a = (c / d) * d;
    a->mUnk_5c = a->mUnk_58 / 8 - (a->mUnk_84 * a->mUnk_10.mUnk_28) / 2;
    a->mUnk_5e = a->mUnk_5a / 8 - (a->mUnk_86 * a->mUnk_10.mUnk_28) / 2;
    a->mUnk_54 = b - a->mUnk_58;
    a->mUnk_56 = c - a->mUnk_5a;
    r = (s16 *) a->mUnk_80;
    s = (s16 *) a->mUnk_7c;
    t = (func_02054d94(a) != 0) ? 0 : (s16 *) a->mUnk_78;
    e = a->mUnk_10.mUnk_28;
    f = a->mUnk_86;
    g = a->mUnk_84;
    h = a->mUnk_5c / e;
    i = a->mUnk_5e / e;
    if (t == 0) {
        j = a->mUnk_10.mUnk_24 * a->mUnk_10.mUnk_26;
        for (k = 0; k < j; k++) {
            r[k] = -1;
        }
        l = 0;
        for (k = 0; k < f; k++) {
            if (g > 0) {
                m = i + k;
                for (n = 0; n < g; n++) {
                    o = h + n;
                    if (o >= 0 && o < a->mUnk_10.mUnk_24 && m >= 0 && m < a->mUnk_10.mUnk_26) {
                        p = (s16) (m * a->mUnk_10.mUnk_24 + o);
                        s[l] = p;
                        r[p] = l;
                        l++;
                    }
                }
            }
        }
    } else {
        l = g * f;
        t = (s16 *) func_020b20e8(l * 2);
        q = 0;
        for (k = 0; k < l; k++) {
            s[k] = -1;
        }
        for (j = 0; j < f; j++) {
            if (g > 0) {
                m = i + j;
                for (n = 0; n < g; n++) {
                    o = h + n;
                    if (o >= 0 && o < a->mUnk_10.mUnk_24 && m >= 0 && m < a->mUnk_10.mUnk_26) {
                        p = (s16) (m * a->mUnk_10.mUnk_24 + o);
                        if (r[p] != -1) {
                            s[r[p]] = p;
                        } else {
                            t[q] = p;
                            q++;
                        }
                    }
                }
            }
        }
        k = 0;
        for (j = 0; j < q; j++) {
            for (; k < l; k++) {
                if (s[k] == -1) {
                    s[k] = t[j];
                    r[t[j]] = k;
                    break;
                }
            }
        }
        func_020b20b0(t);
    }
    e = a->mUnk_10.mUnk_28;
    v = e * (e * (a->mUnk_84 * a->mUnk_86)) * 2;
    MIi_CpuClear16(u, a->mUnk_74, v);
    j = a->mUnk_84 * a->mUnk_86;
    r = (s16 *) a->mUnk_74;
    for (k = 0; k < j; k++) {
        l = s[k];
        if (l != -1) {
            m = a->mUnk_10.mUnk_24;
            n = a->mUnk_10.mUnk_28;
            o = n * (l % m) - a->mUnk_5c;
            p = n * (l / m) - a->mUnk_5e;
            q = 0;
            for (g = 0; g < n; g++) {
                for (h = 0; h < n; h++) {
                    i = o + h;
                    if (i >= 0 && i < a->mUnk_84 * n && p + g >= 0 && p + g < a->mUnk_86 * n) {
                        r[(p + g) * (a->mUnk_84 * n) + i] = k * n * n + q + 1;
                    }
                    q++;
                }
                n = a->mUnk_10.mUnk_28;
            }
        }
    }
    DC_FlushRange(a->mUnk_74, v);
    e = a->mUnk_10.mUnk_28;
    f = a->mUnk_84 * e;
    g = a->mUnk_86 * e;
    for (k = 0; k < g; k++) {
        s32 x = (s32) a->mUnk_74 + k * f * 2;
        s32 y = k * a->mUnk_48 * 2;
        if (a->mUnk_46 == 2) {
            func_020b6674(data_020f5008, 58, x, y, f * 2);
        } else if (a->mUnk_46 == 3) {
            func_020b6674(data_020f5008, 59, x, y, f * 2);
        }
    }
}

void func_020546e4(s32 a, s32 b, s32 c) {
    func_020b6674(data_020f5008, 58, a, b, c);
}

void func_020546b4(s32 a, s32 b, s32 c) {
    func_020b6674(data_020f5008, 59, a, b, c);
}

void func_020545e0(MapBg *a, s32 b, s32 c) {
    void (*f)(s32, s32, s32);
    s32 i;
    a->mUnk_58 = (b / 8) << 3;
    a->mUnk_5a = (c / 8) << 3;
    a->mUnk_5c = a->mUnk_58 / 8 - (a->mUnk_48 >> 1);
    a->mUnk_5e = a->mUnk_5a / 8 - (a->mUnk_4a >> 1);
    a->mUnk_54 = b - a->mUnk_58;
    a->mUnk_56 = c - a->mUnk_5a;
    if (a->mUnk_46 == 2) {
        f = func_020546e4;
    } else if (a->mUnk_46 == 3) {
        f = func_020546b4;
    } else {
        return;
    }
    for (i = 0; i < 24; i++) {
        f((s32) a->mUnk_70, i << 7, 128);
    }
}

s32 func_0205459c(MapBg *a, s32 b, s32 c) {
    if (a->mUnk_10.mUnk_01 != 0) {
        func_020545e0(a, b, c);
    } else if (a->mUnk_10.mUnk_28 == 0) {
        func_02054be0(a, b, c);
    } else {
        func_02054714(a, b, c);
    }
    a->mUnk_43 = 0;
    return 1;
}

void func_02054598(MapBg *a) {}

void MapBg::vfunc_2() {
    Unk02053f70D b;
    volatile Unk02053f70D c;
    c.mUnk_00 = reg_GX_DISPCNT;
    b.mUnk_00 = c.mUnk_00;
    s32 t = mUnk_46;
    if (t == 2) {
        if (b.mUnk_00C.mUnk_00_0 != 5 || b.mUnk_00C.mUnk_00_3 != 1) {
            func_020b6674(data_020f5008, 39, 1, 5, 1);
        }
        u32 f = b.mUnk_00C.mUnk_00_8;
        if ((f & 4) == 0) {
            func_020b6714(data_020f5008, 40, f | 4);
        }
        func_020b6618(data_020f5008, 76, 2, 0, 1, 4);
        func_020b6714(data_020f5008, 87, mUnk_10.mUnk_04);
    } else if (t == 3) {
        if (b.mUnk_00C.mUnk_00_0 != 5 || b.mUnk_00C.mUnk_00_3 != 1) {
            func_020b6674(data_020f5008, 39, 1, 5, 1);
        }
        u32 f = b.mUnk_00C.mUnk_00_8;
        if ((f & 8) == 0) {
            func_020b6714(data_020f5008, 40, f | 8);
        }
        func_020b6618(data_020f5008, 82, 2, 0, 5, 8);
        func_020b6714(data_020f5008, 88, mUnk_10.mUnk_04);
    }
    s32 r = 1;
    if (func_0205459c(this, mUnk_50, mUnk_52) == 0) {
        r = 0;
    }
    if (func_02054f8c(this) == 0) {
        r = 0;
    }
    if (func_02054d9c(this) == 0) {
        r = 0;
    }
    if (r != 0) {
        func_02054d80(this);
    }
    r = mUnk_8c;
    if (r != 0) {
        Unk020f458c *p = data_020f458c;
        func_02065e30(p, func_02055b0c(mUnk_46), r, mUnk_90, mUnk_94, 0, 127);
    } else {
        Unk020f458c *p = data_020f458c;
        func_02065bc8(p, func_02055b0c(mUnk_46));
    }
}

void MapBg::vfunc_3() {
    mUnk_41 = 1;
    func_0201c970(data_020f18bc, (Unk020b5214B **) mUnk_0c);
    mUnk_0c = 0;
    Unk020f458c *p = data_020f458c;
    func_02065bc8(p, func_02055b0c(mUnk_46));
}

void func_020542f8(MapBg *a, s32 b, s32 c) {
    a->mUnk_50 = b;
    a->mUnk_52 = c;
    func_01ffb4f0(a);
}

void func_020541e0(MapBg *a) {
    s32 n = (u32) a->mUnk_10.mUnk_18 >> 1;
    u16 *s = (u16 *) a->mUnk_88;
    u16 *d = (u16 *) a->mUnk_dc;
    s32 i;
    u32 j;
    u32 k;
    u32 l;
    s32 p;
    s32 q;
    for (i = 0; i < n; i++, s++, d++) {
        u16 c = a->mUnk_d8;
        u16 e = *s;
        if (c != 0x7fff) {
            func_020b11e8((e & 31) * (c & 31), 31);
            enum Unk020541e0A { Unk020541e0A_0 };
            Unk020541e0A g = (Unk020541e0A) (((e & 0x3e0) >> 5) * ((c & 0x3e0) >> 5));
            j = func_020b11c4();
            func_020b11e8(g, 31);
            enum Unk020541e0B { Unk020541e0B_0 };
            Unk020541e0B h = (Unk020541e0B) (((e & 0x7c00) >> 10) * ((c & 0x7c00) >> 10));
            l = func_020b11c4();
            k = FX_DivS32(h, 31);
            j |= l << 5;
            e = (k << 10) | j;
        }
        if (a->mUnk_44 != 0) {
            e = (31 - (e & 31)) | ((31 - ((e & 0x3e0) >> 5)) << 5) | ((31 - ((e & 0x7c00) >> 10)) << 10);
        }
        *d = e;
    }
}

void func_020541b8(MapBg *a, u16 b) {
    if (a->mUnk_d8 != b) {
        a->mUnk_d8 = b;
        func_020541e0(a);
        a->mUnk_42 = 1;
    }
}

void func_02054190(MapBg *a, u8 b) {
    if (a->mUnk_44 != b) {
        a->mUnk_44 = b;
        func_020541e0(a);
        a->mUnk_42 = 1;
    }
}

s32 func_02054120(MapBg *a, Unk02096248F *b) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (func_0205407c_inline(a->mUnk_f8[i].mUnk_34)) {
            a->mUnk_f8[i].mUnk_34 = b;
            a->mUnk_f8[i].mUnk_30 = a->mUnk_f8[i].mUnk_34;
            a->mUnk_f8[i].mUnk_3c = 0;
            return i;
        }
    }
    return -1;
}

s32 func_020540ec(MapBg *a, s32 b) {
    Unk02096248F **t = (Unk02096248F **) a->mUnk_10.mUnk_2c;
    if (t != 0) {
        Unk02096248F *p = t[b];
        if (p != 0) {
            return func_02054120(a, p);
        }
    }
    return -1;
}

void func_0205407c(MapBg *a, Unk02096248F *b) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (!func_0205407c_inline(a->mUnk_f8[i].mUnk_34)) {
            if (a->mUnk_f8[i].mUnk_30 == b) {
                a->mUnk_f8[i].mUnk_34 = 0;
                a->mUnk_f8[i].mUnk_30 = a->mUnk_f8[i].mUnk_34;
                a->mUnk_f8[i].mUnk_38 = 0;
            }
        }
    }
}

void func_02054070(MapBg *a, Unk02096248F *b) {
    func_02054120(a, b);
}

Unk020f44cc::Unk020f44cc() {
    Unk020c1404 m;
    data_020f44cc = this;
    MTX_Identity22_(&m);
    s32 i;
    for (i = 0; i < 4; i++) {
        mUnk_60.mUnk_00[i] = m;
        mUnk_a0.mUnk_00[i] = 0;
        mUnk_b0.mUnk_00[i] = 0;
    }
    mUnk_00 = mUnk_60;
    mUnk_40 = mUnk_a0;
    mUnk_50 = mUnk_b0;
}

Unk020f44cc::~Unk020f44cc() {
    data_020f44cc = 0;
}

void Unk020f44cc::func_02053f70() {
    mUnk_00 = mUnk_60;
    mUnk_40 = mUnk_a0;
    mUnk_50 = mUnk_b0;
}
#pragma thumb on
