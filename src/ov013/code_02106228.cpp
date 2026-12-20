#include "ov013/code_02106228.h"
#include "ov013/code_02106a00.h"
#include "ov013/code_020fa3a0_ov013.h"

s32 UnkStruct_02106a30::func_ov013_02106228(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h) {
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    s32 r;
    u32 s;
    if (c == g || d == h) {
        return 1;
    }
    if (a >= c) {
        if (a < e && a < g || c > e && c > g) {
            return 0;
        }
    } else {
        if (c < e && c < g || a > e && a > g) {
            return 0;
        }
    }
    if (b >= d) {
        if (b < f && b < h || d > f && d > h) {
            return 0;
        }
    } else {
        if (d < f && d < h || b > f && b > h) {
            return 0;
        }
    }
    i = b - d;
    j = a - c;
    k = j;
    k *= h - b;
    l = i;
    l *= a - g;
    if (k + l < 0) {
        m = 1;
    } else {
        m = 0;
    }
    j *= f - b;
    i *= a - e;
    r = j + i;
    if (r * m != 0) {
        return 1;
    }
    {
        s32 n = f - h;
        s32 o = e - g;
        s32 p = o * (d - f) + n * (e - c);
        s32 q;
        if (p < 0) {
            q = 1;
        } else {
            q = 0;
        }
        s = o * (b - f) + n * (e - a);
        if (s * q != 0) {
            return 1;
        }
        return 0;
    }
}
