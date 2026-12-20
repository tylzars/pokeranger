#include "ov001/code_020fbba8.h"
#include "ov001/code_020fd240.h"
#include "ov001/code_020fe6b8.h"
#include "ov001/code_020feaf0.h"
#include "ov001/code_020fb59c.h"
#include "ov001/code_020fce5c.h"
#include "code_020c39b8.h"
#include "registers.h"

#pragma thumb on

static inline void func_ov001_020fbba8_inline(Unk020fb59cC *p, u32 c) {
    u32 e = (u32) p->mUnk_0c;
    s32 g = func_ov001_020feaf0(p->mUnk_08 - 1) - 2;
    s32 h = func_ov001_020feaf0(p->mUnk_04 - 1) - 2;
    s32 k = 0;
    reg_G3_TEXIMAGE_PARAM = (e >> 3) | (p->mUnk_00 << 26) | 0x40000000 | (h << 20) | (g << 23) | c;
    if (p->mUnk_10 != -1) {
        if (p->mUnk_00 == 2) {
            k = 1;
        }
        reg_G3_TEXPLTT_BASE = (u32) p->mUnk_10 >> (4 - k);
    }
}

// non-matching: size, frame, call: 0x1e bytes larger; sub sp #60 where it has #108; the multiplied locals are kept in
// r4 and r6/r7 where the other has them in sp slots and keeps r4 as the second parameter; the load from mUnk_7c is made
// after the lsls #23 and #20, not before
void func_ov001_020fbba8(Unk020fbba8 *a, s32 b) {
    s32 v16;
    s32 v32;
    s32 v36;
    s32 v40;
    s32 v44;
    s32 v48;
    s32 v52;
    s32 v56;
    s32 v60;
    s32 v64;
    s32 q92;
    s32 q88;
    s32 q84;
    s32 q80;
    s32 q76;
    s32 q72;
    s32 q68;
    s32 t;
    s32 c;
    u32 u;
    u32 w;
    u32 v20;
    s32 v24;
    s32 o1;
    s32 o2;
    s32 o3;

    func_ov001_020fbba8_inline(&(a->mUnk_7c), 0x000f0000);
    reg_G3_POLYGON_ATTR = 0x001f00d0;
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_7c, 0x80000, 0x60000, 0);
    reg_G3_END_VTXS = 0;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
    reg_G3_POLYGON_ATTR = 0x001f00c0;
    v16 = b;
    v16 *= 0x50;
    reg_G3_POLYGON_ATTR = 0x041f00c0;
    reg_G3_MTX_MODE = 2;
    t = -func_ov001_020fead4(v16) / 3 + 0x3e8;
    reg_G3_MTX_TRANS = func_ov001_020feabc(v16) / 6;
    reg_G3_MTX_TRANS = t;
    reg_G3_MTX_TRANS = 0;
    reg_G3_MTX_SCALE = 0x800;
    reg_G3_MTX_SCALE = 0x800;
    reg_G3_MTX_SCALE = 0x1000;
    G3_RotZ(func_ov001_020feabc(v16), func_ov001_020fead4(v16));

    func_ov001_020fbba8_inline(&(a->mUnk_180), 0x200f0000);
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe5ac(&a->mUnk_180, 0, 0, 32, 32, 0x80000, 0x60000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    v32 = b;
    v32 *= 0x190;
    t = MUL_FIXED12_ROUNDED((func_ov001_020fead4(v32) + 0x1800) / 3, (func_ov001_020fead4(b * 0x7d0) + 0x1000) / 60);
    func_ov001_020fbba8_inline(&(a->mUnk_a4), 0x200f0000);
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_a4, t * 100 + 0x32000, 0x3a000, -1);
    reg_G3_END_VTXS = 0;

    v32 += 100;
    t = MUL_FIXED12_ROUNDED((func_ov001_020fead4(v32) + 0x1800) / 3, (func_ov001_020fead4(b * 0x9c4) + 0x1000) / 60);
    q92 = t / 2;
    func_ov001_020fbba8_inline(&(a->mUnk_b8), 0x200f0000);
    reg_G3_BEGIN_VTXS = 1;
    q92 *= 100;
    func_ov001_020fe7d4(&a->mUnk_b8, 0xca000, q92 + 0x50000, -1);
    reg_G3_END_VTXS = 0;

    func_ov001_020fbba8_inline(&(a->mUnk_cc), 0x200f0000);
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_cc, 0x80000, 0x85000, -2);
    reg_G3_END_VTXS = 0;

    v36 = b;
    v36 *= 100;
    t = MUL_FIXED12_ROUNDED((func_ov001_020fead4(v36) + 0x1800) / 3, (func_ov001_020fead4(b * 0xfa0) + 0x1000) / 30);
    q88 = t / 2;
    func_ov001_020fbba8_inline(&(a->mUnk_e0), 0x200f0000);
    reg_G3_BEGIN_VTXS = 1;
    q88 *= 100;
    func_ov001_020fe7d4(&a->mUnk_e0, 0xe4000, q88 + 0x43000, -3);
    reg_G3_END_VTXS = 0;

    v40 = v36;
    v40 += 25;
    t = MUL_FIXED12_ROUNDED((func_ov001_020fead4(v40) + 0x1800) / 3, (func_ov001_020fead4(b * 0x1194) + 0x1000) / 30);
    q84 = t / 2;
    func_ov001_020fbba8_inline(&(a->mUnk_f4), 0x200f0000);
    reg_G3_BEGIN_VTXS = 1;
    q84 *= 100;
    func_ov001_020fe7d4(&a->mUnk_f4, 0x24000, q84 + 0x3c000, -3);
    reg_G3_END_VTXS = 0;

    func_ov001_020fbba8_inline(&(a->mUnk_108), 0x200f0000);
    reg_G3_BEGIN_VTXS = 1;
    t = (func_ov001_020fead4(v36) + 0x1800) / 3;
    v64 = b;
    v64 *= 0x1f40;
    t = MUL_FIXED12_ROUNDED(t, (func_ov001_020fead4(v64) + 0x1000) / 50) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = -0xe74;
    reg_G3_MTX_TRANS = -0x514;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov001_020feabc(t), func_ov001_020fead4(t));
    reg_G3_MTX_TRANS = 0xe74;
    reg_G3_MTX_TRANS = 0x514;
    reg_G3_MTX_TRANS = 0;
    func_ov001_020fe5ac(&a->mUnk_108, 0, 0, 32, 24, 0x1a000, 0x7f000, -4);
    G3X_InitMtxStack();

    v44 = v36;
    v44 += 5;
    t = (func_ov001_020fead4(v44) + 0x1800) / 3;
    t = MUL_FIXED12_ROUNDED(t, (func_ov001_020fead4(b * 0x2134) + 0x1000) / 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = -0xc1c;
    reg_G3_MTX_TRANS = -0x9c4;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov001_020feabc(t), func_ov001_020fead4(t));
    reg_G3_MTX_TRANS = 0xc1c;
    reg_G3_MTX_TRANS = 0x9c4;
    reg_G3_MTX_TRANS = 0;
    func_ov001_020fe5ac(&a->mUnk_108, 16, 24, 42, 50, 0x27000, 0x98000, -4);
    G3X_InitMtxStack();

    t = (func_ov001_020fead4(v36 + 10) + 0x1800) / 3;
    t = MUL_FIXED12_ROUNDED(t, (func_ov001_020fead4(b * 0x1b58) + 0x1000) / 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = -0x9c4;
    reg_G3_MTX_TRANS = -0xbb8;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov001_020feabc(t), func_ov001_020fead4(t));
    reg_G3_MTX_TRANS = 0x9c4;
    reg_G3_MTX_TRANS = 0xbb8;
    reg_G3_MTX_TRANS = 0;
    func_ov001_020fe5ac(&a->mUnk_108, 40, 30, 73, 55, 0x43000, 0xa2000, -4);
    G3X_InitMtxStack();

    v48 = v36;
    v48 += 15;
    t = (func_ov001_020fead4(v48) + 0x1800) / 3;
    t = MUL_FIXED12_ROUNDED(t, (func_ov001_020fead4(b * 0x2328) + 0x1000) / 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = -0x7d0;
    reg_G3_MTX_TRANS = -0xe10;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov001_020feabc(t), func_ov001_020fead4(t));
    reg_G3_MTX_TRANS = 0x7d0;
    reg_G3_MTX_TRANS = 0xe10;
    reg_G3_MTX_TRANS = 0;
    func_ov001_020fe5ac(&a->mUnk_108, 55, 57, 77, 70, 0x4c000, 0xb2000, -4);
    G3X_InitMtxStack();

    t = (func_ov001_020fead4(v36 + 20) + 0x1800) / 3;
    t = MUL_FIXED12_ROUNDED(t, (func_ov001_020fead4(b * 0x251c) + 0x1000) / 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = -0x258;
    reg_G3_MTX_TRANS = -0xed8;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov001_020feabc(t), func_ov001_020fead4(t));
    reg_G3_MTX_TRANS = 0x258;
    reg_G3_MTX_TRANS = 0xed8;
    reg_G3_MTX_TRANS = 0;
    func_ov001_020fe5ac(&a->mUnk_108, 95, 61, 119, 72, 0x75000, 0xb5000, -4);
    G3X_InitMtxStack();

    t = (func_ov001_020fead4(v40) + 0x1800) / 3;
    t = MUL_FIXED12_ROUNDED(t, (func_ov001_020fead4(b * 0x1770) + 0x1000) / 150) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = 0x1f4;
    reg_G3_MTX_TRANS = -0xfa0;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov001_020feabc(t), func_ov001_020fead4(t));
    reg_G3_MTX_TRANS = -0x1f4;
    reg_G3_MTX_TRANS = 0xfa0;
    reg_G3_MTX_TRANS = 0;
    func_ov001_020fe5ac(&a->mUnk_108, 122, 49, 155, 78, 0x94000, 0xb3000, -4);
    G3X_InitMtxStack();
    reg_G3_END_VTXS = 0;

    t = (func_ov001_020fead4(v44) + 0x1800) / 3;
    v52 = b;
    v52 *= 0xbb8;
    q80 = MUL_FIXED12_ROUNDED(t, (func_ov001_020fead4(v52) + 0x1000) / 80) * 30 / 2;
    func_ov001_020fbba8_inline(&(a->mUnk_11c), 0x200f0000);
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = 0x9c4;
    reg_G3_MTX_TRANS = -0xc80;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov001_020feabc(q80), func_ov001_020fead4(q80));
    reg_G3_MTX_TRANS = -0x9c4;
    reg_G3_MTX_TRANS = 0xc80;
    reg_G3_MTX_TRANS = 0;
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_11c, 0xb1000, 0xa5000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    t = (func_ov001_020fead4(v48) + 0x1800) / 3;
    q76 = MUL_FIXED12_ROUNDED(t, (func_ov001_020fead4(v52) + 0x1000) / 70) * 30 / 2;
    func_ov001_020fbba8_inline(&(a->mUnk_130), 0x200f0000);
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = -0x3e8;
    reg_G3_MTX_TRANS = -0xbb8;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov001_020feabc(q76), func_ov001_020fead4(q76));
    reg_G3_MTX_TRANS = 0x3e8;
    reg_G3_MTX_TRANS = 0xbb8;
    reg_G3_MTX_TRANS = 0;
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_130, 0x70000, 0x9e000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    t = (func_ov001_020fead4(v36) + 0x1800) / 3;
    q72 = MUL_FIXED12_ROUNDED(t, (func_ov001_020fead4(b * 0xdac) + 0x1000) / 80) * 30 / 2;
    func_ov001_020fbba8_inline(&(a->mUnk_144), 0x200f0000);
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = 0xd48;
    reg_G3_MTX_TRANS = -0x320;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov001_020feabc(q72), func_ov001_020fead4(q72));
    reg_G3_MTX_TRANS = -0xd48;
    reg_G3_MTX_TRANS = 0x320;
    reg_G3_MTX_TRANS = 0;
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_144, 0xc6000, 0x7d000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    t = (func_ov001_020fead4(v40) + 0x1800) / 3;
    q68 = MUL_FIXED12_ROUNDED(t, (func_ov001_020fead4(b * 0xaf0) + 0x1000) / 50) * 30 / 2;
    func_ov001_020fbba8_inline(&(a->mUnk_158), 0x200f0000);
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = -0xd48;
    reg_G3_MTX_TRANS = -0x1f4;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov001_020feabc(q68), func_ov001_020fead4(q68));
    reg_G3_MTX_TRANS = 0xd48;
    reg_G3_MTX_TRANS = 0x1f4;
    reg_G3_MTX_TRANS = 0;
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_158, 0x35000, 0x70000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    c = b + 0x9c;
    v56 = c;
    v56 *= 200;
    u = func_ov001_020fead4(v56) / 0x100 + 8;
    v60 = c;
    v60 *= 1000;
    u = (c << 2) + MUL_FIXED12_ROUNDED(u, func_ov001_020fead4(v60));
    v24 = func_ov001_020fead4(v56) / 0x80;
    v24 += 8;
    v20 = (c << 1) + MUL_FIXED12_ROUNDED(v24, func_ov001_020fead4(v60));
    u *= 10;
    t = u / 10;
    v20 *= 10;
    w = v20 / 10 % 192;
    func_ov001_020fba8c((UnkStruct_020fb6ccC *) a, (s16) (t & 0xff), (s16) w, 0x1000,
                        (s16) (v60 + func_ov001_020feabc(v60)));

    func_ov001_020fbba8_inline(&(a->mUnk_90), 0x200f0000);
    reg_G3_POLYGON_ATTR = ((func_ov001_020fead4(v64) + 0x1000) / 2 * 7 / 0x1000 + 24) << 16 | 0xc0;
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_COLOR = 0x7fff;
    func_ov001_020fe7d4(&a->mUnk_90, 0x8c000, 0x6e000, -5);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = 0x011f00c0;
    b *= 96;
    func_ov001_020fce5c(192, 120, 64, 96, (s16) (b + 0xdcc6), &o1, &o2, &o3);
    func_ov001_020fb964((UnkStruct_020fb6ccC *) a, o1, o2, -3, 0x1000, o3, 0);
    func_ov001_020fce5c(70, 155, 170, 160, (s16) (v16 + 0xd477), &o1, &o2, &o3);
    func_ov001_020fb964((UnkStruct_020fb6ccC *) a, o1, o2, -3, 0x800, o3, 1);
    func_ov001_020fce5c(192, 100, 116, 160, (s16) (v16 + 0xb3b2), &o1, &o2, &o3);
    func_ov001_020fb964((UnkStruct_020fb6ccC *) a, o1, o2, -1, 0x800, o3, 0);
}

#pragma thumb off
