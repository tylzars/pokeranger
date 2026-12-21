#include "ov000/code_020fe058.h"
#include "registers.h"
#include "code_020c39b8.h"
#include "ov000/code_020ff30c.h"
#include "ov000/code_02100a5c.h"
#include "ov000/code_02100c84.h"
#include "ov000/code_02100f6c.h"
#include "ov000/code_02100f84.h"
#include "ov000/code_02100fa0.h"
#include "ov000/code_020fcc28.h"
#include "ov000/code_020fda54.h"

#pragma thumb on

static inline void func_ov000_020fe058_inline(Unk02101820B *d, s32 c, s32 b, u32 a, u32 e) {
    u32 f = d->mUnk_00;
    reg_G3_TEXIMAGE_PARAM = (b << 23) | ((c << 20) | ((a >> 3) | (f << 26) | 0x40000000)) | e;
}

// non-matching: size, frame: 2 bytes larger; the word at +0x7c loaded after the shifts at +0x28 vs before them; the or
// chain after the shifts ends in r2 vs r3; the spill slot [sp,#20] vs [sp,#32]
void UnkStruct_021017fc::func_ov000_020fe058(s32 a) {
    func_ov000_020fe058_inline(&mUnk_7c, func_ov000_02100fa0(mUnk_7c.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_7c.mUnk_08 - 1) - 2, mUnk_7c.mUnk_0c, 0x000f0000);
    if (mUnk_7c.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_7c.mUnk_10 >> (4 - (mUnk_7c.mUnk_00 == 2));
    }
    reg_G3_POLYGON_ATTR = 0x001f00d0;
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100c84(&mUnk_7c, 0x80000, 0x60000, 0);
    reg_G3_END_VTXS = 0;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_POLYGON_ATTR = 0x001f00c0;
    s32 d = a * 0x50;
    reg_G3_POLYGON_ATTR = 0x041f00c0;
    reg_G3_MTX_MODE = 2;
    s32 e = -func_ov000_02100f84(d) / 3 + 1000;
    reg_G3_MTX_TRANS = func_ov000_02100f6c(d) / 6;
    reg_G3_MTX_TRANS = e;
    reg_G3_MTX_TRANS = 0;
    reg_G3_MTX_TRANS = (0x800);
    reg_G3_MTX_TRANS = (0x800);
    reg_G3_MTX_TRANS = (0x1000);
    G3_RotZ(func_ov000_02100f6c(d), func_ov000_02100f84(d));

    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_180.mUnk_00, func_ov000_02100fa0(mUnk_180.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_180.mUnk_08 - 1) - 2, mUnk_180.mUnk_0c, 0xf);
    if (mUnk_180.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_180.mUnk_10 >> (4 - (mUnk_180.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100a5c(&mUnk_180, 0, 0, 0x20, 0x20, 0x80000, 0x60000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
    s32 g = a * 0x190;
    s32 q = ((func_ov000_02100f84(g) + 0x1800) / 3);
    s32 w = ((func_ov000_02100f84(a * 0x7d0) + 0x1000) / (0x3c));
    s32 r = MUL_FIXED12_ROUNDED(q, w);
    {
        s32 t = func_ov000_02100fa0(mUnk_a4.mUnk_08 - 1) - 2;
        s32 s = func_ov000_02100fa0(mUnk_a4.mUnk_04 - 1) - 2;
        reg_G3_TEXIMAGE_PARAM =
            ((mUnk_a4.mUnk_0c >> 3) | (mUnk_a4.mUnk_00 << 26) | 0x40000000 | (s << 20) | (t << 23) | (0x200f0000));
    }
    if (mUnk_a4.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_a4.mUnk_10 >> (4 - (mUnk_a4.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100c84(&mUnk_a4, r * 100 + 0x32000, 0x3a000, -1);
    reg_G3_END_VTXS = 0;

    g += 100;
    q = ((func_ov000_02100f84(g) + 0x1800) / 3);
    w = ((func_ov000_02100f84(a * 0x9c4) + 0x1000) / (0x3c));
    r = MUL_FIXED12_ROUNDED(q, w) / 2;
    {
        s32 t = func_ov000_02100fa0(mUnk_b8.mUnk_08 - 1) - 2;
        s32 s = func_ov000_02100fa0(mUnk_b8.mUnk_04 - 1) - 2;
        reg_G3_TEXIMAGE_PARAM =
            ((mUnk_b8.mUnk_0c >> 3) | (mUnk_b8.mUnk_00 << 26) | 0x40000000 | (s << 20) | (t << 23) | (0x200f0000));
    }
    if (mUnk_b8.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_b8.mUnk_10 >> (4 - (mUnk_b8.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    r *= 100;
    func_ov000_02100c84(&mUnk_b8, 0xca000, r + 0x50000, -1);
    reg_G3_END_VTXS = 0;

    {
        s32 t = func_ov000_02100fa0(mUnk_cc.mUnk_08 - 1) - 2;
        s32 s = func_ov000_02100fa0(mUnk_cc.mUnk_04 - 1) - 2;
        reg_G3_TEXIMAGE_PARAM =
            ((mUnk_cc.mUnk_0c >> 3) | (mUnk_cc.mUnk_00 << 26) | 0x40000000 | (s << 20) | (t << 23) | (0x200f0000));
    }
    if (mUnk_cc.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_cc.mUnk_10 >> (4 - (mUnk_cc.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100c84(&mUnk_cc, 0x80000, 0x85000, -2);
    reg_G3_END_VTXS = 0;

    s32 h = a * 100;
    q = ((func_ov000_02100f84(h) + 0x1800) / 3);
    w = ((func_ov000_02100f84(a * 0xfa0) + 0x1000) / (30));
    r = MUL_FIXED12_ROUNDED(q, w) / 2;
    {
        s32 t = func_ov000_02100fa0(mUnk_e0.mUnk_08 - 1) - 2;
        s32 s = func_ov000_02100fa0(mUnk_e0.mUnk_04 - 1) - 2;
        reg_G3_TEXIMAGE_PARAM =
            ((mUnk_e0.mUnk_0c >> 3) | (mUnk_e0.mUnk_00 << 26) | 0x40000000 | (s << 20) | (t << 23) | (0x200f0000));
    }
    if (mUnk_e0.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_e0.mUnk_10 >> (4 - (mUnk_e0.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    r *= 100;
    func_ov000_02100c84(&mUnk_e0, 0xe4000, r + 0x43000, -3);
    reg_G3_END_VTXS = 0;

    s32 i = h;
    i += 25;
    q = ((func_ov000_02100f84(i) + 0x1800) / 3);
    w = ((func_ov000_02100f84(a * 0x1194) + 0x1000) / (30));
    r = MUL_FIXED12_ROUNDED(q, w) / 2;
    {
        s32 t = func_ov000_02100fa0(mUnk_f4.mUnk_08 - 1) - 2;
        s32 s = func_ov000_02100fa0(mUnk_f4.mUnk_04 - 1) - 2;
        reg_G3_TEXIMAGE_PARAM =
            ((mUnk_f4.mUnk_0c >> 3) | (mUnk_f4.mUnk_00 << 26) | 0x40000000 | (s << 20) | (t << 23) | (0x200f0000));
    }
    if (mUnk_f4.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_f4.mUnk_10 >> (4 - (mUnk_f4.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    r *= 100;
    func_ov000_02100c84(&mUnk_f4, 0x24000, r + 0x3c000, -3);
    reg_G3_END_VTXS = 0;

    {
        s32 t = func_ov000_02100fa0(mUnk_108.mUnk_08 - 1) - 2;
        s32 s = func_ov000_02100fa0(mUnk_108.mUnk_04 - 1) - 2;
        reg_G3_TEXIMAGE_PARAM =
            ((mUnk_108.mUnk_0c >> 3) | (mUnk_108.mUnk_00 << 26) | 0x40000000 | (s << 20) | (t << 23) | (0x200f0000));
    }
    if (mUnk_108.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_108.mUnk_10 >> (4 - (mUnk_108.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    q = ((func_ov000_02100f84(h) + 0x1800) / 3);
    s32 p = a * 0x1f40;
    w = ((func_ov000_02100f84(p) + 0x1000) / (50));
    r = MUL_FIXED12_ROUNDED(q, w) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0xe74);
    reg_G3_MTX_TRANS = (-0x514);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(r), func_ov000_02100f84(r));
    reg_G3_MTX_TRANS = (0xe74);
    reg_G3_MTX_TRANS = (0x514);
    reg_G3_MTX_TRANS = (0);
    func_ov000_02100a5c(&mUnk_108, 0, 0, 32, 24, 0x1a000, 0x7f000, -4);
    G3X_InitMtxStack();

    s32 j = h + 5;
    q = ((func_ov000_02100f84(j) + 0x1800) / 3);
    w = ((func_ov000_02100f84(a * 0x2134) + 0x1000) / (70));
    r = MUL_FIXED12_ROUNDED(q, w) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0xc1c);
    reg_G3_MTX_TRANS = (-0x9c4);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(r), func_ov000_02100f84(r));
    reg_G3_MTX_TRANS = (0xc1c);
    reg_G3_MTX_TRANS = (0x9c4);
    reg_G3_MTX_TRANS = (0);
    func_ov000_02100a5c(&mUnk_108, 16, 24, 42, 50, 0x27000, 0x98000, -4);
    G3X_InitMtxStack();

    q = ((func_ov000_02100f84(h + 10) + 0x1800) / 3);
    w = ((func_ov000_02100f84(a * 0x1b58) + 0x1000) / (70));
    r = MUL_FIXED12_ROUNDED(q, w) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x9c4);
    reg_G3_MTX_TRANS = (-0xbb8);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(r), func_ov000_02100f84(r));
    reg_G3_MTX_TRANS = (0x9c4);
    reg_G3_MTX_TRANS = (0xbb8);
    reg_G3_MTX_TRANS = (0);
    func_ov000_02100a5c(&mUnk_108, 40, 30, 73, 55, 0x43000, 0xa2000, -4);
    G3X_InitMtxStack();

    s32 k = h;
    k += 15;
    q = ((func_ov000_02100f84(k) + 0x1800) / 3);
    w = ((func_ov000_02100f84(a * 0x2328) + 0x1000) / (70));
    r = MUL_FIXED12_ROUNDED(q, w) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x7d0);
    reg_G3_MTX_TRANS = (-0xe10);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(r), func_ov000_02100f84(r));
    reg_G3_MTX_TRANS = (0x7d0);
    reg_G3_MTX_TRANS = (0xe10);
    reg_G3_MTX_TRANS = (0);
    func_ov000_02100a5c(&mUnk_108, 55, 57, 77, 70, 0x4c000, 0xb2000, -4);
    G3X_InitMtxStack();

    q = ((func_ov000_02100f84(h + 20) + 0x1800) / 3);
    w = ((func_ov000_02100f84(a * 0x251c) + 0x1000) / (70));
    r = MUL_FIXED12_ROUNDED(q, w) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x258);
    reg_G3_MTX_TRANS = (-0xed8);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(r), func_ov000_02100f84(r));
    reg_G3_MTX_TRANS = (0x258);
    reg_G3_MTX_TRANS = (0xed8);
    reg_G3_MTX_TRANS = (0);
    func_ov000_02100a5c(&mUnk_108, 95, 61, 119, 72, 0x75000, 0xb5000, -4);
    G3X_InitMtxStack();

    q = ((func_ov000_02100f84(i) + 0x1800) / 3);
    w = ((func_ov000_02100f84(a * 0x1770) + 0x1000) / (150));
    r = MUL_FIXED12_ROUNDED(q, w) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (0x1f4);
    reg_G3_MTX_TRANS = (-0xfa0);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(r), func_ov000_02100f84(r));
    reg_G3_MTX_TRANS = (-0x1f4);
    reg_G3_MTX_TRANS = (0xfa0);
    reg_G3_MTX_TRANS = (0);
    func_ov000_02100a5c(&mUnk_108, 122, 49, 155, 78, 0x94000, 0xb3000, -4);
    G3X_InitMtxStack();
    reg_G3_END_VTXS = 0;

    q = ((func_ov000_02100f84(j) + 0x1800) / 3);
    s32 m = a * 0xbb8;
    w = ((func_ov000_02100f84(m) + 0x1000) / (80));
    s32 v = MUL_FIXED12_ROUNDED(q, w) * 30 / 2;
    {
        s32 t = func_ov000_02100fa0(mUnk_11c.mUnk_08 - 1) - 2;
        s32 s = func_ov000_02100fa0(mUnk_11c.mUnk_04 - 1) - 2;
        reg_G3_TEXIMAGE_PARAM =
            ((mUnk_11c.mUnk_0c >> 3) | (mUnk_11c.mUnk_00 << 26) | 0x40000000 | (s << 20) | (t << 23) | (0x200f0000));
    }
    if (mUnk_11c.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_11c.mUnk_10 >> (4 - (mUnk_11c.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (0x9c4);
    reg_G3_MTX_TRANS = (-0xc80);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(v), func_ov000_02100f84(v));
    reg_G3_MTX_TRANS = (-0x9c4);
    reg_G3_MTX_TRANS = (0xc80);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100c84(&mUnk_11c, 0xb1000, 0xa5000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    q = ((func_ov000_02100f84(k) + 0x1800) / 3);
    w = ((func_ov000_02100f84(m) + 0x1000) / (70));
    v = MUL_FIXED12_ROUNDED(q, w) * 30 / 2;
    {
        s32 t = func_ov000_02100fa0(mUnk_130.mUnk_08 - 1) - 2;
        s32 s = func_ov000_02100fa0(mUnk_130.mUnk_04 - 1) - 2;
        reg_G3_TEXIMAGE_PARAM =
            ((mUnk_130.mUnk_0c >> 3) | (mUnk_130.mUnk_00 << 26) | 0x40000000 | (s << 20) | (t << 23) | (0x200f0000));
    }
    if (mUnk_130.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_130.mUnk_10 >> (4 - (mUnk_130.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x3e8);
    reg_G3_MTX_TRANS = (-0xbb8);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(v), func_ov000_02100f84(v));
    reg_G3_MTX_TRANS = (0x3e8);
    reg_G3_MTX_TRANS = (0xbb8);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100c84(&mUnk_130, 0x70000, 0x9e000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    q = ((func_ov000_02100f84(h) + 0x1800) / 3);
    w = ((func_ov000_02100f84(a * 0xdac) + 0x1000) / (80));
    v = MUL_FIXED12_ROUNDED(q, w) * 30 / 2;
    {
        s32 t = func_ov000_02100fa0(mUnk_144.mUnk_08 - 1) - 2;
        s32 s = func_ov000_02100fa0(mUnk_144.mUnk_04 - 1) - 2;
        reg_G3_TEXIMAGE_PARAM =
            ((mUnk_144.mUnk_0c >> 3) | (mUnk_144.mUnk_00 << 26) | 0x40000000 | (s << 20) | (t << 23) | (0x200f0000));
    }
    if (mUnk_144.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_144.mUnk_10 >> (4 - (mUnk_144.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (0xd48);
    reg_G3_MTX_TRANS = (-0x320);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(v), func_ov000_02100f84(v));
    reg_G3_MTX_TRANS = (-0xd48);
    reg_G3_MTX_TRANS = (0x320);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100c84(&mUnk_144, 0xc6000, 0x7d000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    q = ((func_ov000_02100f84(i) + 0x1800) / 3);
    w = ((func_ov000_02100f84(a * 0xaf0) + 0x1000) / (50));
    v = MUL_FIXED12_ROUNDED(q, w) * 30 / 2;
    {
        s32 t = func_ov000_02100fa0(mUnk_158.mUnk_08 - 1) - 2;
        s32 s = func_ov000_02100fa0(mUnk_158.mUnk_04 - 1) - 2;
        reg_G3_TEXIMAGE_PARAM =
            ((mUnk_158.mUnk_0c >> 3) | (mUnk_158.mUnk_00 << 26) | 0x40000000 | (s << 20) | (t << 23) | (0x200f0000));
    }
    if (mUnk_158.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_158.mUnk_10 >> (4 - (mUnk_158.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0xd48);
    reg_G3_MTX_TRANS = (-0x1f4);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(v), func_ov000_02100f84(v));
    reg_G3_MTX_TRANS = (0xd48);
    reg_G3_MTX_TRANS = (0x1f4);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100c84(&mUnk_158, 0x35000, 0x70000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    s32 n = a + 0x9c;
    s32 o = n * 200;
    u32 x = func_ov000_02100f84(o) / 0x100 + 8;
    s32 y = n * 1000;
    u32 z = n * 4 + MUL_FIXED12_ROUNDED(x, func_ov000_02100f84(y));
    s32 l = func_ov000_02100f84(o) / 0x80 + 8;
    u32 c = n * 2 + MUL_FIXED12_ROUNDED(l, func_ov000_02100f84(y));
    z *= 10;
    u32 f = z / 10;
    c *= 10;
    u32 t = (c / 10) % 0xc0;
    func_ov000_020fdf3c(f & 0xff, t, 0x1000, y + func_ov000_02100f6c(y));

    {
        s32 t = func_ov000_02100fa0(mUnk_90.mUnk_08 - 1) - 2;
        s32 s = func_ov000_02100fa0(mUnk_90.mUnk_04 - 1) - 2;
        reg_G3_TEXIMAGE_PARAM =
            ((mUnk_90.mUnk_0c >> 3) | (mUnk_90.mUnk_00 << 26) | 0x40000000 | (s << 20) | (t << 23) | (0x200f0000));
    }
    if (mUnk_90.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_90.mUnk_10 >> (4 - (mUnk_90.mUnk_00 == 2));
    }
    reg_G3_POLYGON_ATTR = (((func_ov000_02100f84(p) + 0x1000) / 2 * 7) / 0x1000 + 24) << 16 | 0xc0;
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_COLOR = 0x7fff;
    func_ov000_02100c84(&mUnk_90, 0x8c000, 0x6e000, -5);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = 0x011f00c0;
    s32 s1;
    s32 s2;
    s32 s3;
    s16 h1 = a * 96 + 0xdcc6;
    func_ov000_020ff30c(0xc0, 0x78, 0x40, 96, h1, &s1, &s2, &s3);
    s16 h2 = s1;
    s16 h3 = s2;
    s16 h4 = s3;
    func_ov000_020fde14(h2, h3, -3, 0x1000, h4, 0);
    s16 h5 = d + 0xd477;
    func_ov000_020ff30c(0x46, 0x9b, 0xaa, 0xa0, h5, &s1, &s2, &s3);
    h2 = s1;
    h3 = s2;
    h4 = s3;
    func_ov000_020fde14(h2, h3, -3, 0x800, h4, 1);
    h5 = d + 0xb3b2;
    func_ov000_020ff30c(0xc0, 0x64, 0x74, 0xa0, h5, &s1, &s2, &s3);
    h2 = s1;
    h3 = s2;
    h4 = s3;
    func_ov000_020fde14(h2, h3, -1, 0x800, h4, 0);
}

#pragma thumb off
