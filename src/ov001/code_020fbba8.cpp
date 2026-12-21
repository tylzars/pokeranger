#include "ov001/code_020fbba8.h"
#include "ov001/code_020fd240.h"
#include "ov001/code_020fe6b8.h"
#include "ov001/code_020feaf0.h"
#include "ov001/code_020fb59c.h"
#include "ov001/code_020fce5c.h"
#include "code_020c39b8.h"
#include "registers.h"

#pragma thumb on

static inline void func_ov001_020fbba8_inline(Unk020fd744 d, s32 c, s32 b, u32 a, u32 e) {
    reg_G3_TEXIMAGE_PARAM = ((b << 23) | ((c << 20) | ((a >> 3) | (d << 26) | 0x40000000))) | (e << 16) | 0x20000000;
}

static inline void func_ov001_020fbba8_inline2(Unk020fd744 d, s32 c, s32 b, u32 a, u32 e) {
    reg_G3_TEXIMAGE_PARAM = (b << 23) | ((c << 20) | ((a >> 3) | (d << 26) | 0x40000000)) | e;
}

// non-matching: size, frame: sub sp #132 vs #108; the parameter times 100 in r6 vs ldr from sp+36; the multiply
// result stored to a sp slot vs kept in r7; size 0x12b6 vs 0x12b4
void func_ov001_020fbba8(Unk020fbba8 *a, s32 b) {
    func_ov001_020fbba8_inline2((Unk020fd744) a->mUnk_7c.mUnk_00, func_ov001_020feaf0(a->mUnk_7c.mUnk_04 - 1) - 2,
                                func_ov001_020feaf0(a->mUnk_7c.mUnk_08 - 1) - 2, a->mUnk_7c.mUnk_0c, 0x000f0000);
    if (a->mUnk_7c.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) a->mUnk_7c.mUnk_10 >> (4 - (a->mUnk_7c.mUnk_00 == 2));
    }
    reg_G3_POLYGON_ATTR = 0x001f00d0;
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_7c, 0x80000, 0x60000, 0);
    reg_G3_END_VTXS = 0;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_POLYGON_ATTR = 0x001f00c0;
    s32 d = b * 0x50;
    reg_G3_POLYGON_ATTR = 0x041f00c0;
    reg_G3_MTX_MODE = 2;
    s32 e = -func_ov001_020fead4(d) / 3 + 1000;
    reg_G3_MTX_TRANS = func_ov001_020feabc(d) / 6;
    reg_G3_MTX_TRANS = e;
    reg_G3_MTX_TRANS = 0;
    reg_G3_MTX_TRANS = (0x800);
    reg_G3_MTX_TRANS = (0x800);
    reg_G3_MTX_TRANS = (0x1000);
    G3_RotZ(func_ov001_020feabc(d), func_ov001_020fead4(d));

    func_ov001_020fbba8_inline((Unk020fd744) a->mUnk_180.mUnk_00, func_ov001_020feaf0(a->mUnk_180.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(a->mUnk_180.mUnk_08 - 1) - 2, a->mUnk_180.mUnk_0c, 0xf);
    if (a->mUnk_180.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) a->mUnk_180.mUnk_10 >> (4 - (a->mUnk_180.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe5ac(&a->mUnk_180, 0, 0, 0x20, 0x20, 0x80000, 0x60000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
    s32 g = b * 0x190;
    s32 q = ((func_ov001_020fead4(g) + 0x1800) / 3);
    s32 w = ((func_ov001_020fead4(b * 0x7d0) + 0x1000) / (0x3c));
    s32 r = MUL_FIXED12_ROUNDED(w, q);
    func_ov001_020fbba8_inline((Unk020fd744) a->mUnk_a4.mUnk_00, func_ov001_020feaf0(a->mUnk_a4.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(a->mUnk_a4.mUnk_08 - 1) - 2, a->mUnk_a4.mUnk_0c, 0xf);
    if (a->mUnk_a4.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) a->mUnk_a4.mUnk_10 >> (4 - (a->mUnk_a4.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_a4, r * 100 + 0x32000, 0x3a000, -1);
    reg_G3_END_VTXS = 0;

    g += 100;
    q = ((func_ov001_020fead4(g) + 0x1800) / 3);
    w = ((func_ov001_020fead4(b * 0x9c4) + 0x1000) / (0x3c));
    r = MUL_FIXED12_ROUNDED(w, q) / 2;
    func_ov001_020fbba8_inline((Unk020fd744) a->mUnk_b8.mUnk_00, func_ov001_020feaf0(a->mUnk_b8.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(a->mUnk_b8.mUnk_08 - 1) - 2, a->mUnk_b8.mUnk_0c, 0xf);
    if (a->mUnk_b8.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) a->mUnk_b8.mUnk_10 >> (4 - (a->mUnk_b8.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    r *= 100;
    func_ov001_020fe7d4(&a->mUnk_b8, 0xca000, r + 0x50000, -1);
    reg_G3_END_VTXS = 0;

    func_ov001_020fbba8_inline((Unk020fd744) a->mUnk_cc.mUnk_00, func_ov001_020feaf0(a->mUnk_cc.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(a->mUnk_cc.mUnk_08 - 1) - 2, a->mUnk_cc.mUnk_0c, 0xf);
    if (a->mUnk_cc.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) a->mUnk_cc.mUnk_10 >> (4 - (a->mUnk_cc.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_cc, 0x80000, 0x85000, -2);
    reg_G3_END_VTXS = 0;

    s32 h = b;
    h *= 100;
    q = ((func_ov001_020fead4(h) + 0x1800) / 3);
    w = ((func_ov001_020fead4(b * 0xfa0) + 0x1000) / (30));
    r = MUL_FIXED12_ROUNDED(w, q) / 2;
    func_ov001_020fbba8_inline((Unk020fd744) a->mUnk_e0.mUnk_00, func_ov001_020feaf0(a->mUnk_e0.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(a->mUnk_e0.mUnk_08 - 1) - 2, a->mUnk_e0.mUnk_0c, 0xf);
    if (a->mUnk_e0.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) a->mUnk_e0.mUnk_10 >> (4 - (a->mUnk_e0.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    r *= 100;
    func_ov001_020fe7d4(&a->mUnk_e0, 0xe4000, r + 0x43000, -3);
    reg_G3_END_VTXS = 0;

    s32 i = h;
    i += 25;
    q = ((func_ov001_020fead4(i) + 0x1800) / 3);
    w = ((func_ov001_020fead4(b * 0x1194) + 0x1000) / (30));
    r = MUL_FIXED12_ROUNDED(w, q) / 2;
    func_ov001_020fbba8_inline((Unk020fd744) a->mUnk_f4.mUnk_00, func_ov001_020feaf0(a->mUnk_f4.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(a->mUnk_f4.mUnk_08 - 1) - 2, a->mUnk_f4.mUnk_0c, 0xf);
    if (a->mUnk_f4.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) a->mUnk_f4.mUnk_10 >> (4 - (a->mUnk_f4.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    r *= 100;
    func_ov001_020fe7d4(&a->mUnk_f4, 0x24000, r + 0x3c000, -3);
    reg_G3_END_VTXS = 0;

    func_ov001_020fbba8_inline((Unk020fd744) a->mUnk_108.mUnk_00, func_ov001_020feaf0(a->mUnk_108.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(a->mUnk_108.mUnk_08 - 1) - 2, a->mUnk_108.mUnk_0c, 0xf);
    if (a->mUnk_108.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) a->mUnk_108.mUnk_10 >> (4 - (a->mUnk_108.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    s32 u = h;
    q = ((func_ov001_020fead4(u) + 0x1800) / 3);
    s32 p = b * 0x1f40;
    w = ((func_ov001_020fead4(p) + 0x1000) / (50));
    r = MUL_FIXED12_ROUNDED(w, q) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0xe74);
    reg_G3_MTX_TRANS = (-0x514);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(r), func_ov001_020fead4(r));
    reg_G3_MTX_TRANS = (0xe74);
    reg_G3_MTX_TRANS = (0x514);
    reg_G3_MTX_TRANS = (0);
    func_ov001_020fe5ac(&a->mUnk_108, 0, 0, 32, 24, 0x1a000, 0x7f000, -4);
    G3X_InitMtxStack();

    s32 j = h + 5;
    q = ((func_ov001_020fead4(j) + 0x1800) / 3);
    w = ((func_ov001_020fead4(b * 0x2134) + 0x1000) / (70));
    r = MUL_FIXED12_ROUNDED(w, q) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0xc1c);
    reg_G3_MTX_TRANS = (-0x9c4);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(r), func_ov001_020fead4(r));
    reg_G3_MTX_TRANS = (0xc1c);
    reg_G3_MTX_TRANS = (0x9c4);
    reg_G3_MTX_TRANS = (0);
    func_ov001_020fe5ac(&a->mUnk_108, 16, 24, 42, 50, 0x27000, 0x98000, -4);
    G3X_InitMtxStack();

    q = ((func_ov001_020fead4(h + 10) + 0x1800) / 3);
    w = ((func_ov001_020fead4(b * 0x1b58) + 0x1000) / (70));
    r = MUL_FIXED12_ROUNDED(w, q) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x9c4);
    reg_G3_MTX_TRANS = (-0xbb8);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(r), func_ov001_020fead4(r));
    reg_G3_MTX_TRANS = (0x9c4);
    reg_G3_MTX_TRANS = (0xbb8);
    reg_G3_MTX_TRANS = (0);
    func_ov001_020fe5ac(&a->mUnk_108, 40, 30, 73, 55, 0x43000, 0xa2000, -4);
    G3X_InitMtxStack();

    s32 k = h;
    k += 15;
    q = ((func_ov001_020fead4(k) + 0x1800) / 3);
    w = ((func_ov001_020fead4(b * 0x2328) + 0x1000) / (70));
    r = MUL_FIXED12_ROUNDED(w, q) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x7d0);
    reg_G3_MTX_TRANS = (-0xe10);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(r), func_ov001_020fead4(r));
    reg_G3_MTX_TRANS = (0x7d0);
    reg_G3_MTX_TRANS = (0xe10);
    reg_G3_MTX_TRANS = (0);
    func_ov001_020fe5ac(&a->mUnk_108, 55, 57, 77, 70, 0x4c000, 0xb2000, -4);
    G3X_InitMtxStack();

    q = ((func_ov001_020fead4(h + 20) + 0x1800) / 3);
    w = ((func_ov001_020fead4(b * 0x251c) + 0x1000) / (70));
    r = MUL_FIXED12_ROUNDED(w, q) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x258);
    reg_G3_MTX_TRANS = (-0xed8);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(r), func_ov001_020fead4(r));
    reg_G3_MTX_TRANS = (0x258);
    reg_G3_MTX_TRANS = (0xed8);
    reg_G3_MTX_TRANS = (0);
    func_ov001_020fe5ac(&a->mUnk_108, 95, 61, 119, 72, 0x75000, 0xb5000, -4);
    G3X_InitMtxStack();

    q = ((func_ov001_020fead4(i) + 0x1800) / 3);
    w = ((func_ov001_020fead4(b * 0x1770) + 0x1000) / (150));
    r = MUL_FIXED12_ROUNDED(w, q) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (0x1f4);
    reg_G3_MTX_TRANS = (-0xfa0);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(r), func_ov001_020fead4(r));
    reg_G3_MTX_TRANS = (-0x1f4);
    reg_G3_MTX_TRANS = (0xfa0);
    reg_G3_MTX_TRANS = (0);
    func_ov001_020fe5ac(&a->mUnk_108, 122, 49, 155, 78, 0x94000, 0xb3000, -4);
    G3X_InitMtxStack();
    reg_G3_END_VTXS = 0;

    q = ((func_ov001_020fead4(j) + 0x1800) / 3);
    s32 m = b * 0xbb8;
    w = ((func_ov001_020fead4(m) + 0x1000) / (80));
    s32 v = MUL_FIXED12_ROUNDED(w, q) * 30 / 2;
    func_ov001_020fbba8_inline((Unk020fd744) a->mUnk_11c.mUnk_00, func_ov001_020feaf0(a->mUnk_11c.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(a->mUnk_11c.mUnk_08 - 1) - 2, a->mUnk_11c.mUnk_0c, 0xf);
    if (a->mUnk_11c.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) a->mUnk_11c.mUnk_10 >> (4 - (a->mUnk_11c.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (0x9c4);
    reg_G3_MTX_TRANS = (-0xc80);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(v), func_ov001_020fead4(v));
    reg_G3_MTX_TRANS = (-0x9c4);
    reg_G3_MTX_TRANS = (0xc80);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_11c, 0xb1000, 0xa5000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    q = ((func_ov001_020fead4(k) + 0x1800) / 3);
    w = ((func_ov001_020fead4(m) + 0x1000) / (70));
    v = MUL_FIXED12_ROUNDED(w, q) * 30 / 2;
    func_ov001_020fbba8_inline((Unk020fd744) a->mUnk_130.mUnk_00, func_ov001_020feaf0(a->mUnk_130.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(a->mUnk_130.mUnk_08 - 1) - 2, a->mUnk_130.mUnk_0c, 0xf);
    if (a->mUnk_130.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) a->mUnk_130.mUnk_10 >> (4 - (a->mUnk_130.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x3e8);
    reg_G3_MTX_TRANS = (-0xbb8);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(v), func_ov001_020fead4(v));
    reg_G3_MTX_TRANS = (0x3e8);
    reg_G3_MTX_TRANS = (0xbb8);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_130, 0x70000, 0x9e000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    q = ((func_ov001_020fead4(h) + 0x1800) / 3);
    w = ((func_ov001_020fead4(b * 0xdac) + 0x1000) / (80));
    v = MUL_FIXED12_ROUNDED(w, q) * 30 / 2;
    func_ov001_020fbba8_inline((Unk020fd744) a->mUnk_144.mUnk_00, func_ov001_020feaf0(a->mUnk_144.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(a->mUnk_144.mUnk_08 - 1) - 2, a->mUnk_144.mUnk_0c, 0xf);
    if (a->mUnk_144.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) a->mUnk_144.mUnk_10 >> (4 - (a->mUnk_144.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (0xd48);
    reg_G3_MTX_TRANS = (-0x320);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(v), func_ov001_020fead4(v));
    reg_G3_MTX_TRANS = (-0xd48);
    reg_G3_MTX_TRANS = (0x320);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_144, 0xc6000, 0x7d000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    q = ((func_ov001_020fead4(i) + 0x1800) / 3);
    w = ((func_ov001_020fead4(b * 0xaf0) + 0x1000) / (50));
    v = MUL_FIXED12_ROUNDED(w, q) * 30 / 2;
    func_ov001_020fbba8_inline((Unk020fd744) a->mUnk_158.mUnk_00, func_ov001_020feaf0(a->mUnk_158.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(a->mUnk_158.mUnk_08 - 1) - 2, a->mUnk_158.mUnk_0c, 0xf);
    if (a->mUnk_158.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) a->mUnk_158.mUnk_10 >> (4 - (a->mUnk_158.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0xd48);
    reg_G3_MTX_TRANS = (-0x1f4);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(v), func_ov001_020fead4(v));
    reg_G3_MTX_TRANS = (0xd48);
    reg_G3_MTX_TRANS = (0x1f4);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_158, 0x35000, 0x70000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    s32 n = b + 0x9c;
    s32 o = n * 200;
    u32 x = func_ov001_020fead4(o) / 0x100 + 8;
    s32 y = n * 1000;
    u32 z = n * 4 + MUL_FIXED12_ROUNDED(x, func_ov001_020fead4(y));
    s32 l = func_ov001_020fead4(o) / 0x80 + 8;
    u32 c = n * 2 + MUL_FIXED12_ROUNDED(l, func_ov001_020fead4(y));
    z *= 10;
    u32 f = z / 10;
    c *= 10;
    u32 t = (c / 10) % 0xc0;
    func_ov001_020fba8c((UnkStruct_020fb6ccC *) a, f & 0xff, t, 0x1000, y + func_ov001_020feabc(y));

    func_ov001_020fbba8_inline((Unk020fd744) a->mUnk_90.mUnk_00, func_ov001_020feaf0(a->mUnk_90.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(a->mUnk_90.mUnk_08 - 1) - 2, a->mUnk_90.mUnk_0c, 0xf);
    if (a->mUnk_90.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) a->mUnk_90.mUnk_10 >> (4 - (a->mUnk_90.mUnk_00 == 2));
    }
    reg_G3_POLYGON_ATTR = (((func_ov001_020fead4(p) + 0x1000) / 2 * 7) / 0x1000 + 24) << 16 | 0xc0;
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_COLOR = 0x7fff;
    func_ov001_020fe7d4(&a->mUnk_90, 0x8c000, 0x6e000, -5);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = 0x011f00c0;
    s32 p1;
    s32 p2;
    s32 p3;
    s16 h1 = b * 96 + 0xdcc6;
    func_ov001_020fce5c(0xc0, 0x78, 0x40, 96, h1, &p1, &p2, &p3);
    func_ov001_020fb964((UnkStruct_020fb6ccC *) a, (s16) p1, (s16) p2, -3, 0x1000, (s16) p3, 0);
    s16 h5 = d + 0xd477;
    func_ov001_020fce5c(0x46, 0x9b, 0xaa, 0xa0, h5, &p1, &p2, &p3);
    func_ov001_020fb964((UnkStruct_020fb6ccC *) a, (s16) p1, (s16) p2, -3, 0x800, (s16) p3, 1);
    h5 = d + 0xb3b2;
    func_ov001_020fce5c(0xc0, 0x64, 0x74, 0xa0, h5, &p1, &p2, &p3);
    func_ov001_020fb964((UnkStruct_020fb6ccC *) a, (s16) p1, (s16) p2, -1, 0x800, (s16) p3, 0);
}

#pragma thumb off
