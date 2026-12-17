#include "main/code_020b1478.h"

#pragma thumb off
#pragma optimize_for_size off

// non-matching: regs: the loads at +0x4 and +0x8 are swapped (r0 pointer first into r3, r1 pointer second into r4)
void func_020b176c(s32 *a, s32 *b) {
    s64 s = (s64) *b * *b;
    s += (s64) *a * *a;
    s64 t;
    s32 r;
    reg_CP_DIVCNT = 2;
    reg_CP_DIV_NUMER = 0x0100000000000000LL;
    reg_CP_DIV_DENOM = s;
    reg_CP_SQRTCNT = 1;
    reg_CP_SQRT_PARAM = s << 2;
    while (reg_CP_SQRTCNT & 0x8000) {
    }
    r = reg_CP_SQRT_RESULT;
    while (reg_CP_DIVCNT & 0x8000) {
    }
    t = (s64) reg_CP_DIV_RESULT * r;
    *a = (s32) ((t * *a + 0x100000000000LL) >> 45);
    *b = (s32) ((t * *b + 0x100000000000LL) >> 45);
}

s32 func_020b1708(Vec3 *a) {
    return MUL_FIXED12_ROUNDED(a->z, a->z) + (MUL_FIXED12_ROUNDED(a->x, a->x) + MUL_FIXED12_ROUNDED(a->y, a->y));
}

void func_020b15c0(Vec3 *a, s32 b) {
    s32 s;
    s32 c;
    s32 x;
    s32 z;
    if (b >= 0) {
        s = data_020df688[(((b << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        s = -data_020df688[(((-b << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    if (b < 0) {
        b = -b;
    }
    c = data_020df688[((((b << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1)];
    x = a->x;
    z = a->z;
    a->x = MUL_FIXED12_ROUNDED(x, c) + MUL_FIXED12_ROUNDED(z, s);
    a->z = MUL_FIXED12_ROUNDED(z, c) - MUL_FIXED12_ROUNDED(x, s);
}

void func_020b1478(Vec3 *a, s32 b) {
    s32 s;
    s32 c;
    s32 x;
    s32 y;
    if (b >= 0) {
        s = data_020df688[(((b << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        s = -data_020df688[(((-b << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    if (b < 0) {
        b = -b;
    }
    c = data_020df688[((((b << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1)];
    y = a->y;
    x = a->x;
    a->x = MUL_FIXED12_ROUNDED(x, c) - MUL_FIXED12_ROUNDED(y, s);
    a->y = MUL_FIXED12_ROUNDED(x, s) + MUL_FIXED12_ROUNDED(y, c);
}
