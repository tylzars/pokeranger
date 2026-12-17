#include "main/code_020b187c.h"

#pragma thumb on

#pragma optimization_level 0
static inline s32 func_020b187c_inline(s32 a, s32 b) {
    return MUL_FIXED12_ROUNDED(a, b);
}

#pragma optimization_level 0
void func_020b1dd8(Vec3 *a, Unk0205ed84B *b, s32 c) {
    s32 t3;
    s32 u;
    s32 k0;
    s32 k1;
    s32 k2;
    s32 k3;
    s32 p;
    s32 q;
    s32 w;
    s32 t2;
    u = 0x1000 - c;
    t2 = func_020b187c_inline(c, c);
    t3 = func_020b187c_inline(t2, c);
    k0 = func_020b187c_inline(u, u);
    k0 = func_020b187c_inline(k0, u);
    k0 = func_020b187c_inline(k0, 0x2ab);
    p = t3 + (t3 + t3);
    q = t2 + (t2 + (t2 + (t2 + (t2 + t2))));
    k1 = p - q + 0x4000;
    k1 = func_020b187c_inline(0x2ab, k1);
    w = c + (-t3 + t2);
    w = w + (w + w);
    k2 = func_020b187c_inline(0x2ab, w + 0x1000);
    k3 = func_020b187c_inline(0x2ab, t3);
    a->x = func_020b187c_inline(b[3].mUnk_00, k3) +
           (func_020b187c_inline(b[2].mUnk_00, k2) +
            (func_020b187c_inline(b[0].mUnk_00, k0) + func_020b187c_inline(b[1].mUnk_00, k1)));
    a->y = func_020b187c_inline(b[3].mUnk_04, k3) +
           (func_020b187c_inline(b[2].mUnk_04, k2) +
            (func_020b187c_inline(b[0].mUnk_04, k0) + func_020b187c_inline(b[1].mUnk_04, k1)));
    a->z = func_020b187c_inline(b[3].mUnk_08, k3) +
           (func_020b187c_inline(b[2].mUnk_08, k2) +
            (func_020b187c_inline(b[0].mUnk_08, k0) + func_020b187c_inline(b[1].mUnk_08, k1)));
}

#pragma optimization_level 0
void func_020b1b08(Vec3 *a, Unk0205ed84B *b, s32 c) {
    s32 k0;
    s32 k1;
    s32 k2;
    s32 k3;
    s32 t2;
    s32 t3;
    s32 u2;
    s32 u3;
    s32 u;
    t2 = func_020b187c_inline(c, c);
    t3 = func_020b187c_inline(t2, c);
    u = 0x1000 - c;
    u2 = func_020b187c_inline(u, u);
    u3 = func_020b187c_inline(u2, u);
    k0 = func_020b187c_inline(u3, 0x2ab);
    k1 = func_020b187c_inline(u3, -0xeab) + func_020b187c_inline(u2, 0x1800);
    k2 = func_020b187c_inline(u3, 0x1c00) + func_020b187c_inline(u2, -0x4800) + u + u + u;
    k3 = t3;
    a->x = func_020b187c_inline(b[3].mUnk_00, k3) +
           (func_020b187c_inline(b[2].mUnk_00, k2) +
            (func_020b187c_inline(b[0].mUnk_00, k0) + func_020b187c_inline(b[1].mUnk_00, k1)));
    a->y = func_020b187c_inline(b[3].mUnk_04, k3) +
           (func_020b187c_inline(b[2].mUnk_04, k2) +
            (func_020b187c_inline(b[0].mUnk_04, k0) + func_020b187c_inline(b[1].mUnk_04, k1)));
    a->z = func_020b187c_inline(b[3].mUnk_08, k3) +
           (func_020b187c_inline(b[2].mUnk_08, k2) +
            (func_020b187c_inline(b[0].mUnk_08, k0) + func_020b187c_inline(b[1].mUnk_08, k1)));
}

void func_020b187c(Vec3 *a, Unk0205ed84B *b, s32 c) {
    s32 k0;
    s32 k1;
    s32 k2;
    s32 k3;
    s32 t2;
    s32 t3;
    s32 u2;
    s32 u3;
    s32 u;
    t2 = func_020b187c_inline(c, c);
    t3 = func_020b187c_inline(t2, c);
    u = 0x1000 - c;
    u2 = func_020b187c_inline(u, u);
    u3 = func_020b187c_inline(u2, u);
    k0 = func_020b187c_inline(u3, 0x2ab);
    k1 = (u >> 1) + (-(u3 >> 1) + (u2 >> 1)) + 0x2ab;
    k2 = (u >> 2) + (func_020b187c_inline(u3, 0x955) - ((u2 * 5) >> 2)) + 0x955;
    k3 = t3 >> 2;
    a->x = func_020b187c_inline(b[3].mUnk_00, k3) +
           (func_020b187c_inline(b[2].mUnk_00, k2) +
            (func_020b187c_inline(b[0].mUnk_00, k0) + func_020b187c_inline(b[1].mUnk_00, k1)));
    a->y = func_020b187c_inline(b[3].mUnk_04, k3) +
           (func_020b187c_inline(b[2].mUnk_04, k2) +
            (func_020b187c_inline(b[0].mUnk_04, k0) + func_020b187c_inline(b[1].mUnk_04, k1)));
    a->z = func_020b187c_inline(b[3].mUnk_08, k3) +
           (func_020b187c_inline(b[2].mUnk_08, k2) +
            (func_020b187c_inline(b[0].mUnk_08, k0) + func_020b187c_inline(b[1].mUnk_08, k1)));
}

#pragma thumb off
