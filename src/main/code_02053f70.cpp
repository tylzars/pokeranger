#include "main/code_02053f70.h"
#include "main/code_02065d68.h"
#include "main/code_02065b34.h"
#include "main/code_02050400.h"
#include "main/code_020b11c4.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b6714.h"
#include "main/code_0201c968.h"
#include "main/code_020878ac.h"
#include "fixed_vector_math.h"
#include "code_020c833c.h"
#include "registers.h"
#include "main/code_0201dba4.h"
#include "main/code_0201ce4c.h"
#include "itcm/code_01ffb4f0.h"
#include "main/code_02054d9c.h"
#include "main/code_02055b0c.h"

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

u8 func_02054d94(UnkStruct_020555a8 *a) {
    return a->mUnk_41;
}

u8 func_02054d8c(UnkStruct_020555a8 *a) {
    return a->mUnk_42;
}

void func_02054d80(UnkStruct_020555a8 *a) {
    a->mUnk_41 = 0;
}

void func_02054d74(UnkStruct_020555a8 *a) {
    a->mUnk_42 = 0;
}

// non-matching: order: the first conditional subtraction is rsblt fp, r0, #0 against sublt fp, r7, r0
void func_02054be0(UnkStruct_020555a8 *a, s32 b, s32 c) {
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
        d = e - f;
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

// non-matching: size, frame: the values loaded from +0x84 and +0x86 are in r7 and r8 against r8 and r7; the spill slots
// at +4 and +8 are +12 and +16; the last loops differ; 28 bytes larger
void func_02054714(UnkStruct_020555a8 *a, s32 b, s32 c) {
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
    e = a->mUnk_10.mUnk_28;
    t = (func_02054d94(a) != 0) ? 0 : (s16 *) a->mUnk_78;
    f = a->mUnk_86;
    g = a->mUnk_84;
    h = a->mUnk_5c / e;
    i = a->mUnk_5e / e;
    if (t == 0) {
        j = a->mUnk_10.mUnk_26 * a->mUnk_10.mUnk_24;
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
    MIi_CpuClear16(u, a->mUnk_74, e * (e * (a->mUnk_84 * a->mUnk_86)) * 2);
    v = e * (e * (a->mUnk_84 * a->mUnk_86)) * 2;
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
                        r[n * ((p + g) * a->mUnk_84) + i] = k * n * n + q + 1;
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
        if (a->mUnk_46 == 2) {
            func_020b6674(data_020f5008, 58, (s32) a->mUnk_74 + k * f * 2, k * a->mUnk_48 * 2, f * 2);
        } else if (a->mUnk_46 == 3) {
            func_020b6674(data_020f5008, 59, (s32) a->mUnk_74 + k * f * 2, k * a->mUnk_48 * 2, f * 2);
        }
    }
}

void func_020546e4(s32 a, s32 b, s32 c) {
    func_020b6674(data_020f5008, 58, a, b, c);
}

void func_020546b4(s32 a, s32 b, s32 c) {
    func_020b6674(data_020f5008, 59, a, b, c);
}

void func_020545e0(UnkStruct_020555a8 *a, s32 b, s32 c) {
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

s32 func_0205459c(UnkStruct_020555a8 *a, s32 b, s32 c) {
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

void func_02054598(UnkStruct_020555a8 *a) {}

void UnkStruct_020555a8::func_v2() {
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

void UnkStruct_020555a8::func_v3() {
    mUnk_41 = 1;
    func_0201c970((Unk0201c9c4 *) data_020f18bc, (Unk020b5214B **) mUnk_0c);
    mUnk_0c = 0;
    Unk020f458c *p = data_020f458c;
    func_02065bc8(p, func_02055b0c(mUnk_46));
}

void func_020542f8(UnkStruct_020555a8 *a, s32 b, s32 c) {
    a->mUnk_50 = b;
    a->mUnk_52 = c;
    func_01ffb4f0(a);
}

// non-matching: size, frame: the bl to func_020b11c4 follows the bl to func_020b11e8 directly and the mul rows come
// after it; sp frame is #4 against #12; 12 bytes smaller
void func_020541e0(UnkStruct_020555a8 *a) {
    s32 n = (u32) a->mUnk_10.mUnk_18 >> 1;
    u16 *s = (u16 *) a->mUnk_88;
    u16 *d = (u16 *) a->mUnk_dc;
    s32 i;
    u32 j;
    u32 k;
    u32 l;
    s32 p;
    s32 q;
    for (i = 0; i < n; i++) {
        u16 c = a->mUnk_d8;
        u16 e = *s;
        if (c != 0x7fff) {
            func_020b11e8((e & 31) * (c & 31), 31);
            q = ((e & 0x3e0) >> 5) * ((c & 0x3e0) >> 5);
            j = func_020b11c4();
            func_020b11e8(q, 31);
            p = ((e & 0x7c00) >> 10) * ((c & 0x7c00) >> 10);
            l = func_020b11c4();
            k = FX_DivS32(p, 31);
            j |= l << 5;
            e = (k << 10) | j;
        }
        if (a->mUnk_44 != 0) {
            e = (31 - (e & 31)) | ((31 - ((e & 0x3e0) >> 5)) << 5) | ((31 - ((e & 0x7c00) >> 10)) << 10);
        }
        *d = e;
        s++;
        d++;
    }
}

void func_020541b8(UnkStruct_020555a8 *a, u16 b) {
    if (a->mUnk_d8 != b) {
        a->mUnk_d8 = b;
        func_020541e0(a);
        a->mUnk_42 = 1;
    }
}

void func_02054190(UnkStruct_020555a8 *a, u8 b) {
    if (a->mUnk_44 != b) {
        a->mUnk_44 = b;
        func_020541e0(a);
        a->mUnk_42 = 1;
    }
}

s32 func_02054120(UnkStruct_020555a8 *a, Unk02096248F *b) {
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

s32 func_020540ec(UnkStruct_020555a8 *a, s32 b) {
    Unk02096248F **t = (Unk02096248F **) a->mUnk_10.mUnk_2c;
    if (t != 0) {
        Unk02096248F *p = t[b];
        if (p != 0) {
            return func_02054120(a, p);
        }
    }
    return -1;
}

void func_0205407c(UnkStruct_020555a8 *a, Unk02096248F *b) {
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

void func_02054070(UnkStruct_020555a8 *a, Unk02096248F *b) {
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
