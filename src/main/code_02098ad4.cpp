#include "main/code_02098ad4.h"
#include "main/code_020878ac.h"
#include "main/code_02097000.h"
#include "main/code_0209a000.h"
#include "main/code_02098950.h"
#include "main/code_02099404.h"
#include "main/code_02099b40.h"
#include "main/code_02099cc0.h"
#include "main/code_0201cf50.h"
#include "main/code_0201cf54.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b6714.h"
#include "main/code_0209aaf8.h"
#include "main/code_020194b0.h"
#include "code_020cbe2c.h"
#include "code_020c833c.h"
#include "main/code_02088c34.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"
#include "main/code_0201cff4.h"
#include "main/code_02085d20.h"
#include "main/code_02097c4c.h"
#include "main/code_0209a0ac.h"
#include "main/code_020b44a0.h"

#pragma thumb on

void func_02099390(UnkStruct_0209a610 *a, u16 **b) {
    a->mUnk_db = **b;
    *b = *b + 1;
    a->mUnk_da = 0;
    a->mUnk_dc = 0;
    a->mUnk_e0 = a->mUnk_13;
    a->mUnk_e4 = a->mUnk_14;
    a->mUnk_d8 = 0;
    while (**b != 0xfff3) {
        a->mUnk_ac[a->mUnk_d8++] = **b;
        *b = *b + 1;
    }
    a->mUnk_dd = 1;
}

void func_02099388(UnkStruct_0209a610 *a) {
    a->mUnk_dd = 0;
}

static inline s32 func_02099278_inline(UnkStruct_0209a610 *a, s32 g) {
    s32 h;
    if ((a->mUnk_04 & 2) != 0) {
        Unk02096248B *p = a->mUnk_18;
        if (g < 32) {
            h = 0;
        } else {
            h = *(p->mUnk_04 + g - 32);
            if (h == 0) {
                h = 3;
            }
        }
    } else {
        h = a->mUnk_18->mUnk_08;
    }
    return h;
}

void func_02099278(UnkStruct_0209a610 *a) {
    u8 b;
    u8 c;
    s32 d;
    s32 e;
    s32 f;
    if (a->mUnk_da == 0) {
        b = a->mUnk_13;
        c = a->mUnk_14;
        e = a->mUnk_e4;
        d = a->mUnk_e0;
        a->mUnk_13 = d;
        a->mUnk_14 = e;
        a->mUnk_dc ^= 1;
        if (a->mUnk_dc != 0) {
            for (f = 0; f < a->mUnk_d8; f++) {
                func_02099d5c(a, a->mUnk_ac[f], 0);
            }
        } else {
            for (f = 0; f < a->mUnk_d8; f++) {
                func_02097cf4(a, a->mUnk_ac[f]);
                a->mUnk_13 = a->mUnk_13 + (s8) (a->mUnk_57 + func_02099278_inline(a, a->mUnk_ac[f]));
            }
        }
        a->mUnk_da = a->mUnk_db;
        func_020991c4(a);
        a->mUnk_4d |= 1;
        if (b != a->mUnk_e0 || c != a->mUnk_e4) {
            a->mUnk_13 = b;
            a->mUnk_14 = c;
        }
    }
    a->mUnk_da = a->mUnk_da - 1;
}

void func_02099220(UnkStruct_0209a610 *a) {
    if (a->mUnk_88 != 0 && (a->mUnk_4d & 8) <= 0) {
        if ((a->mUnk_4d & 0x10) == 0) {
            a->mUnk_4d |= 0x10;
            func_02099b40(a, a->mUnk_4e);
        }
        func_02099404(a);
        if (a->mUnk_dd == 1) {
            func_02099278(a);
        }
    }
}

void func_020991c4(UnkStruct_0209a610 *a) {
    void *b = a->mUnk_0c;
    u32 c = a->func_v1();
    u8 d;
    DC_FlushRange(a->mUnk_6c, 32);
    d = a->mUnk_4e;
    data_020eda44[d * 2](a->mUnk_6c, func_0201cf50((Unk0201cf50 *) a->mUnk_68), 32);
    DC_FlushRange(b, c);
    d = a->mUnk_4e;
    data_020eda44[d * 2](b, func_0201cf50((Unk0201cf50 *) a->mUnk_64), c);
}

void func_02099128(UnkStruct_0209a610 *a, u16 *b) {
    if ((a->mUnk_4d & 2) <= 0 || (a->mUnk_4d & 0x40) > 0) {
        u8 c = a->mUnk_4e;
        s32 g;
        s32 f;
        Unk020f4754 *d = data_020f4754;
        u32 h = (func_0201cf50((Unk0201cf50 *) a->mUnk_64) << 11) >> 16;
        u16 e = h + (func_02098ad4(d, c, a->mUnk_59) << 12);
        for (f = a->mUnk_52; f < a->mUnk_52 + a->mUnk_54; f++) {
            for (g = a->mUnk_51; g < a->mUnk_51 + a->mUnk_53; g++) {
                b[g + f * 32] = e++;
            }
        }
    }
}

void func_02099104(UnkStruct_0209a610 *a, u32 b) {
    if (a->mUnk_70 != b) {
        a->mUnk_70 = b;
        if ((a->mUnk_4d & 0x10) != 0) {
            func_0209a0ac(a);
        }
    }
}

void func_02098ffc(UnkStruct_0209a610 *a, u16 *b) {
    u32 c;
    u32 l;
    u16 d;
    s32 k;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    s32 m;
    if (a->mUnk_70 != 0 && ((a->mUnk_4d & 2) <= 0 || (a->mUnk_4d & 0x40) > 0)) {
        c = (*a->mUnk_84)->mUnk_00 >> 5;
        l = (func_0201cf50((Unk0201cf50 *) a->mUnk_80) << 11) >> 16;
        d = l + (c << 12);
        e = a->mUnk_51 - 1;
        f = a->mUnk_52 - 1;
        g = a->mUnk_53 + 1;
        h = a->mUnk_54 + 1;
        b[e + f * 32] = d;
        b[g + (e + f * 32)] = d + 2;
        b[e + (f + h) * 32] = d + 6;
        b[g + (e + (f + h) * 32)] = d + 8;
        for (k = a->mUnk_52; k < a->mUnk_52 + a->mUnk_54; k++) {
            b[e + k * 32] = d + 3;
            b[g + (e + k * 32)] = d + 5;
        }
        for (m = a->mUnk_51; m < a->mUnk_51 + a->mUnk_53; m++) {
            b[m + f * 32] = d + 1;
            b[m + (f + h) * 32] = d + 7;
        }
    }
}

Unk020f4754 *func_02098fac(Unk020f4754 *a) {
    s32 i;
    func_02098950(a);
    data_020f4754 = a;
    for (i = 0; i < 8; i++) {
        a->mUnk_34[i] = 0;
    }
    a->mUnk_54 = 0;
    a->mUnk_5c = 0;
    a->mUnk_58 = 0;
    a->mUnk_60 = 0;
    a->mUnk_2c = (u16 *) func_020b20e8(0x800);
    a->mUnk_30 = 0;
    a->mUnk_64 = 0;
    func_02098da8(a, 1);
    a->mUnk_68 = 0;
    func_02098da8(a, 0);
    return a;
}

Unk020f4754 *func_02098f18(Unk020f4754 *a) {
    s32 i;
    for (i = 0; i < 8; i++) {
        UnkStruct_0209a610 *b = a->mUnk_34[i];
        if (b != 0) {
            delete b;
        }
        a->mUnk_34[i] = 0;
    }
    func_020b20b0(a->mUnk_2c);
    if (a->mUnk_54 != 0) {
        func_0201cf54(data_020f18c0, a->mUnk_54);
    }
    if (a->mUnk_5c != 0) {
        func_0201cf54(data_020f18c0, a->mUnk_5c);
    }
    if (a->mUnk_58 != 0) {
        func_0201cf54(data_020f18c0, a->mUnk_58);
    }
    if (a->mUnk_60 != 0) {
        func_0201cf54(data_020f18c0, a->mUnk_60);
    }
    if (a->mUnk_64 != 0) {
        func_020b20b0(a->mUnk_64);
    }
    if (a->mUnk_68 != 0) {
        func_020b20b0(a->mUnk_68);
    }
    data_020f4754 = 0;
    return a;
}

void func_02098e70(Unk020f4754 *a, UnkStruct_0209a610 *b, s32 c) {
    s32 i;
    if (func_0209ab90(b->mUnk_4e) != 0) {
        if (a->mUnk_54 == 0) {
            a->mUnk_54 = func_0201cf80(data_020f18c0, 32, 1);
            func_020b6674(data_020f5008, 54, (s32) func_02098da8(a, 1), (*a->mUnk_54)->mUnk_00, 32);
        }
    } else if (a->mUnk_5c == 0) {
        a->mUnk_5c = func_0201cf80(data_020f18c0, 32, 0);
        func_020b6674(data_020f5008, 103, (s32) func_02098da8(a, 1), (*a->mUnk_5c)->mUnk_00, 32);
    }
    if (c == 0) {
        for (i = 0; i < 8; i++) {
            if (a->mUnk_34[i] == 0) {
                a->mUnk_34[i] = b;
                break;
            }
        }
    }
}

static inline s32 func_02098da8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void *func_02098da8(Unk020f4754 *a, s32 b) {
    FSFile f;
    void *c;
    func_020cbe2c(&f);
    if (b != 0) {
        if (a->mUnk_64 == 0) {
            func_020b45b8(&f, data_020edb90);
            a->mUnk_64 = func_020b20e8(func_020b4554(&f) / 2 * 2);
            func_020b44a0(&f, a->mUnk_64, 0);
            DC_FlushRange(a->mUnk_64, func_020b4554(&f));
        }
        c = a->mUnk_64;
        if (func_02098da8_inline(&f) != 0) {
            FS_CloseFile(&f);
        }
        return c;
    }
    if (a->mUnk_68 == 0) {
        func_020b45b8(&f, data_020edbac);
        a->mUnk_68 = func_020b20e8(func_020b4554(&f) / 2 * 2);
        func_020b44a0(&f, a->mUnk_68, 0);
        DC_FlushRange(a->mUnk_68, func_020b4554(&f));
    }
    c = a->mUnk_68;
    if (func_02098da8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
    return c;
}

Unk020b5214B **func_02098d78(Unk020f4754 *a, u32 b) {
    if (func_0209ab90(b) != 0) {
        return func_0201cf80(data_020f18c0, 32, 1);
    }
    return func_0201cf80(data_020f18c0, 32, 0);
}

void func_02098d1c(Unk020f4754 *a, s32 b, u32 c) {
    s32 e;
    s32 f;
    u16 *d;
    s32 g;
    s32 h;
    Unk020eda40 *i;
    d = a->mUnk_2c;
    e = 0;
    f = e;
    i = &data_020eda40[b * 2];
    for (; f < 0x400; f++) {
        if (e == 0) {
            if (c != d[f]) {
                e = 1;
                h = 1;
                g = f;
            }
        } else if (c == d[f]) {
            (*i)(d + g, g * 2, h * 2);
            e = 0;
        } else {
            h++;
        }
    }
}

// non-matching: size, frame: sub sp is #12, not #20; the u16 local is truncated with lsls #11 and lsrs #16, not stored
// with strh and loaded with ldrh at [sp, #12]; the four mUnk_54, mUnk_58, mUnk_5c, mUnk_60 blocks load the pointer into
// r4 and chain the loads at the call, not ldr r0, cmp r0 and ldr r4 before it; 8 bytes smaller
void func_02098b48(Unk020f4754 *a) {
    s32 b;
    s32 c;
    u32 k;
    u16 i;
    s32 d = -1;
    s32 e;
    s32 f;
    for (b = 0; b < 8; b++) {
        if (a->mUnk_34[b] != 0) {
            func_02099220(a->mUnk_34[b]);
        }
    }
    for (e = 0; e < 8; e++) {
        UnkStruct_0209a610 *g = a->mUnk_34[e];
        if (g != 0 && (g->mUnk_4d & 1) != 0 && g->mUnk_64 != 0) {
            d = g->mUnk_4e;
            c = e;
            break;
        }
    }
    if (d != -1) {
        UnkStruct_0209a610 **h = &a->mUnk_34[c];
        i = func_0201cf50((Unk0201cf50 *) (*h)->mUnk_68) >> 5;
        MIi_CpuClear16(i, a->mUnk_2c, 0x800);
        for (f = 0; f < 8; f++) {
            UnkStruct_0209a610 *g = a->mUnk_34[f];
            if (g != 0 && g->mUnk_64 != 0 && d == g->mUnk_4e) {
                func_02099128(g, a->mUnk_2c);
                func_02098ffc(a->mUnk_34[f], a->mUnk_2c);
                a->mUnk_34[f]->mUnk_4d &= ~1;
                a->mUnk_34[f]->mUnk_4d &= ~0x40;
            }
        }
        DC_FlushRange(a->mUnk_2c, 0x800);
        if (a->mUnk_30 == 0) {
            data_020eda40[d * 2](a->mUnk_2c, 0, 0x800);
        } else {
            k = (func_0201cf50((Unk0201cf50 *) (*h)->mUnk_68) << 11) >> 16;
            func_02098d1c(a, d, k);
        }
        if (a->mUnk_54 != 0) {
            d = (*a->mUnk_54)->mUnk_00;
            func_020b6674(data_020f5008, 54, (s32) func_02098da8(a, 1), d, 32);
        }
        if (a->mUnk_58 != 0) {
            d = (*a->mUnk_58)->mUnk_00;
            func_020b6674(data_020f5008, 54, (s32) func_02098da8(a, 0), d, 32);
        }
        if (a->mUnk_5c != 0) {
            d = (*a->mUnk_5c)->mUnk_00;
            func_020b6674(data_020f5008, 103, (s32) func_02098da8(a, 1), d, 32);
        }
        if (a->mUnk_60 != 0) {
            d = (*a->mUnk_60)->mUnk_00;
            func_020b6674(data_020f5008, 103, (s32) func_02098da8(a, 0), d, 32);
        }
    }
    for (f = 0; f < 8; f++) {
        UnkStruct_0209a610 *g = a->mUnk_34[f];
        if (g != 0 && (g->mUnk_4d & 4) > 0) {
            if (g != 0) {
                delete g;
            }
            a->mUnk_34[f] = 0;
        }
    }
}

u32 func_02098ad4(Unk020f4754 *a, u32 b, s32 c) {
    if (func_0209ab90(b) != 0) {
        if (c != 0) {
            return (*a->mUnk_54)->mUnk_00 >> 5;
        }
        if (a->mUnk_58 == 0) {
            func_02098da8(a, c);
            a->mUnk_58 = func_02098d78(a, b);
        }
        return (*a->mUnk_58)->mUnk_00 >> 5;
    }
    if (c != 0) {
        return (*a->mUnk_5c)->mUnk_00 >> 5;
    }
    if (a->mUnk_60 == 0) {
        func_02098da8(a, c);
        a->mUnk_60 = func_02098d78(a, b);
    }
    return (*a->mUnk_60)->mUnk_00 >> 5;
}

#pragma thumb off
