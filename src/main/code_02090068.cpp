#include "main/code_02090068.h"
#include "fixed_vector_math.h"
#include "main/code_0206fd84.h"
#include "main/code_02097f4c.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_020d93b4.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "cpu_copy_fill_2.h"

#pragma thumb on

s16 func_02090298(s32 p, s32 q, s32 r) {
    if (r != 0) {
        p += FX_DivS32(q - p, r);
    }
    return p;
}

s32 func_0209026c(s32 p, u16 *q, u16 *r, s32 s) {
    s32 i;
    for (i = 0; p < 100; p++, i++) {
        u16 v = r[i];
        if (v != 0) {
            q[p] = v;
        } else {
            if (s == 1) {
                q[p] = v;
            }
            return p;
        }
    }
    return 100;
}

#pragma thumb on

s32 func_02090248(s32 a, u16 *b, u32 c, s32 d) {
    return func_0209026c(a, b, GetKindText(gMessageTextMgr, 22, c), d);
}

#pragma thumb on

s32 func_020901d4(s32 a, u16 *b, s32 c, s32 d, u8 e, u8 f) {
    u16 g[10];
    int i;
    __clear(g, 20);
    if (d < 1) {
        d = 1;
    }
    for (i = d - 1; i >= 0; i--) {
        g[i] = c % 10 + 0x30;
        c = c / 10;
    }
    if (e == 0) {
        for (i = 0; i < d - 1; i++) {
            if (g[i] != 0x30) {
                break;
            }
            g[i] = 0x20;
        }
    }
    return func_0209026c(a, b, g, f);
}

#pragma thumb on

s32 func_02090108(s32 a, u16 *b, s32 c, s32 d, u8 e, u8 f) {
    s32 i;
    u16 *g;
    u16 *h;
    s32 j;
    s32 l;
    s32 k;
    s32 r;
    g = (u16 *) func_020b20e8(20);
    MI_CpuFill8(g, 0, 20);
    if (d < 1) {
        d = 1;
    }
    for (i = d - 1; i >= 0; i--) {
        g[i] = c % 10 + 0x30;
        c = c / 10;
    }
    if (e == 0) {
        h = (u16 *) func_020b20e8(60);
        MI_CpuFill8(h, 0, 60);
        j = 0;
        for (k = 0; k < d - 1; k++) {
            if (g[k] != 0x30) {
                break;
            }
            j += 2;
        }
        for (i = 0; i < j; i++) {
            h[i] = 0x20;
        }
        for (l = 0; k < d; l++, k++) {
            h[j + l] = g[k];
        }
        r = func_0209026c(a, b, h, f);
        func_020b20b0(h);
    } else {
        r = func_0209026c(a, b, g, f);
    }
    func_020b20b0(g);
    return r;
}

s32 func_020900d4(s32 a, u16 *b, s32 c, u8 d) {
    s32 n = 0;
    s32 m = c;
    for (; m != 0; n++) {
        m = m / 10;
    }
    return func_020901d4(a, b, c, n, 0, d);
}

TouchObj::TouchObj(u32 a) : Obj(a) {
    mUnk_4c = 0;
    mUnk_50 = 0;
    mUnk_54 = 0;
    mUnk_58 = 0;
    mUnk_5c = 0;
    mUnk_5e = 0;
    mUnk_60 = 0;
    mUnk_61 = 0;
    mUnk_62 = 0;
    mUnk_63 = 0;
    mUnk_64 = 0;
    mUnk_65 = 0;
    mUnk_66 = 0;
    mUnk_67 = 0;
    mUnk_68 = 0;
    mUnk_69 = 0;
    mUnk_6a = 0;
}
