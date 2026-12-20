#include "ov001/code_020fce5c.h"
#include "code_020c39b8.h"
#include "main/code_020b46fc.h"
#include "ov001/code_020fe6b8.h"
#include "ov001/code_020feaf0.h"

#pragma thumb on

// non-matching: regs, sched: the word at +0xa4 (address add at +0x54) loaded after vs before the shifts left by 23 and
// 20 and the shift right by 3; the or chain after the shifts writes r0/r0/r1/r2/r2 vs r1/r1/r2/r3/r3
void func_ov001_020fd128(UnkStruct_020fb6ccC *a, s32 b, s32 c, s32 d, s32 e) {
    s32 f;
    s32 v;
    s32 u;
    u32 t;
    f = (s32) ((func_020d8bb4(func_020c1718(d * 8 + 0x1000), e) + 0x800) >> 12);
    t = a->mUnk_a4.mUnk_0c;
    u = func_ov001_020feaf0(a->mUnk_a4.mUnk_08 - 1) - 2;
    v = func_ov001_020feaf0(a->mUnk_a4.mUnk_04 - 1) - 2;
    reg_G3_TEXIMAGE_PARAM =
        (u << 23) | ((v << 20) | (((t >> 3) | (a->mUnk_a4.mUnk_00 << 26)) | 0x40000000)) | 0x200f0000;
    if (a->mUnk_a4.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) a->mUnk_a4.mUnk_10 >> (4 - (a->mUnk_a4.mUnk_00 == 2 ? 1 : 0));
    }
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe6b8(&a->mUnk_a4, (s32) ((func_020d8bb4(b, f) + 0x800) >> 12) + 0x28000,
                        (s32) ((func_020d8bb4(c, f) + 0x800) >> 12) + 0x28000, -3, f);
    reg_G3_END_VTXS = 0;
}

// non-matching: regs, sched: in both branches the word at +0xe0 (and +0xcc) loaded after vs before the shifts left by
// 23 and 20 and the shift right by 3; the or chain after the shifts writes r0/r0/r1/r2/r2 vs r1/r1/r2/r3/r3; in the
// second branch the word at +0xd8 and the first call result in r6 and r7 vs r7 and r6
void func_ov001_020fcf98(UnkStruct_020fb6ccC *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    s32 v;
    s32 u;
    u32 t;
    if (d > 0x400) {
        return;
    }
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = 0x021f00c0;
    if (b == 0) {
        t = a->mUnk_e0.mUnk_0c;
        u = func_ov001_020feaf0(a->mUnk_e0.mUnk_08 - 1) - 2;
        v = func_ov001_020feaf0(a->mUnk_e0.mUnk_04 - 1) - 2;
        reg_G3_TEXIMAGE_PARAM =
            (u << 23) | ((v << 20) | (((t >> 3) | (a->mUnk_e0.mUnk_00 << 26)) | 0x40000000)) | 0x200c0000;
        if (a->mUnk_e0.mUnk_10 != -1) {
            reg_G3_TEXPLTT_BASE = (u32) a->mUnk_e0.mUnk_10 >> (4 - (a->mUnk_e0.mUnk_00 == 2 ? 1 : 0));
        }
    } else {
        t = a->mUnk_cc.mUnk_0c;
        u = func_ov001_020feaf0(a->mUnk_cc.mUnk_08 - 1) - 2;
        v = func_ov001_020feaf0(a->mUnk_cc.mUnk_04 - 1) - 2;
        reg_G3_TEXIMAGE_PARAM =
            (u << 23) | ((v << 20) | (((t >> 3) | (a->mUnk_cc.mUnk_00 << 26)) | 0x40000000)) | 0x200c0000;
        if (a->mUnk_cc.mUnk_10 != -1) {
            reg_G3_TEXPLTT_BASE = (u32) a->mUnk_cc.mUnk_10 >> (4 - (a->mUnk_cc.mUnk_00 == 2 ? 1 : 0));
        }
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = c;
    reg_G3_MTX_TRANS = d;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov001_020fead4(g), func_ov001_020feabc(g));
    reg_G3_BEGIN_VTXS = 1;
    if (b == 0) {
        func_ov001_020fe6b8(&a->mUnk_e0, 0x80000, 0x60000, e, f);
    } else {
        func_ov001_020fe6b8(&a->mUnk_cc, 0x80000, 0x60000, e, f);
    }
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
}

static inline const s32 &func_ov001_020fce5c_inline(const s32 &a, const s32 &b) {
    return a < b ? a : b;
}

static inline const s32 &func_ov001_020fce5c_inline2(const s32 &a, const s32 &b) {
    return a < b ? b : a;
}

void func_ov001_020fce5c(s32 a, s32 b, s32 c, s32 d, u32 e, s32 *f, s32 *g, s32 *h) {
    s32 s = e;
    s32 t;
    s32 r;
    t = func_020c1734((e & 0xfff) - 0x200, 0xc00);
    e = (e & 0xfffff000) |
        func_ov001_020fce5c_inline2(func_ov001_020fce5c_inline(data_ov001_020fef10, t), data_ov001_020fef08);
    *f = a + (s32) ((func_020d8bb4(c - a, s) + 0x800) >> 12);
    r = (s32) ((func_020d8bb4((s & 0xfff) << 2, (s & 0xfff) - 0x1000) + 0x800) >> 12) / 0x100;
    *g = b + (r + (s32) ((func_020d8bb4(d - b, s) + 0x800) >> 12));
    e = e & 0xfff;
    if (e < 0x55) {
        *h = 0;
    } else if (e < 0xaa) {
        *h = 1;
    } else if (e < 0x100) {
        *h = 2;
    } else if (e < 0xf00) {
        *h = 3;
    } else if (e < 0xf56) {
        *h = 4;
    } else if (e < 0xfab) {
        *h = 5;
    } else {
        *h = 6;
    }
}

#pragma thumb off
