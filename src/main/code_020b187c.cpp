#include "main/code_020b187c.h"

#pragma thumb on

#pragma optimization_level 0

static inline s32 MulSpline(s32 a, s32 b) {
    return MUL_FIXED12_ROUNDED(a, b);
}

// Point at the given time on the cubic B-spline of four points
void EvaluateBSpline(Vec3 *out, ScrollPathPoint *points, s32 time) {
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
    u = 0x1000 - time;
    t2 = MulSpline(time, time);
    t3 = MulSpline(t2, time);
    k0 = MulSpline(u, u);
    k0 = MulSpline(k0, u);
    k0 = MulSpline(k0, 0x2ab);
    p = t3 + (t3 + t3);
    q = t2 + (t2 + (t2 + (t2 + (t2 + t2))));
    k1 = p - q + 0x4000;
    k1 = MulSpline(0x2ab, k1);
    w = time + (-t3 + t2);
    w = w + (w + w);
    k2 = MulSpline(0x2ab, w + 0x1000);
    k3 = MulSpline(0x2ab, t3);
    out->x = MulSpline(points[3].mUnk_00, k3) +
             (MulSpline(points[2].mUnk_00, k2) + (MulSpline(points[0].mUnk_00, k0) + MulSpline(points[1].mUnk_00, k1)));
    out->y = MulSpline(points[3].mUnk_04, k3) +
             (MulSpline(points[2].mUnk_04, k2) + (MulSpline(points[0].mUnk_04, k0) + MulSpline(points[1].mUnk_04, k1)));
    out->z = MulSpline(points[3].mUnk_08, k3) +
             (MulSpline(points[2].mUnk_08, k2) + (MulSpline(points[0].mUnk_08, k0) + MulSpline(points[1].mUnk_08, k1)));
}

// The same for the last segment, which ends on the last point
void EvaluateBSplineLast(Vec3 *out, ScrollPathPoint *points, s32 time) {
    s32 k0;
    s32 k1;
    s32 k2;
    s32 k3;
    s32 t2;
    s32 t3;
    s32 u2;
    s32 u3;
    s32 u;
    t2 = MulSpline(time, time);
    t3 = MulSpline(t2, time);
    u = 0x1000 - time;
    u2 = MulSpline(u, u);
    u3 = MulSpline(u2, u);
    k0 = MulSpline(u3, 0x2ab);
    k1 = MulSpline(u3, -0xeab) + MulSpline(u2, 0x1800);
    k2 = MulSpline(u3, 0x1c00) + MulSpline(u2, -0x4800) + u + u + u;
    k3 = t3;
    out->x = MulSpline(points[3].mUnk_00, k3) +
             (MulSpline(points[2].mUnk_00, k2) + (MulSpline(points[0].mUnk_00, k0) + MulSpline(points[1].mUnk_00, k1)));
    out->y = MulSpline(points[3].mUnk_04, k3) +
             (MulSpline(points[2].mUnk_04, k2) + (MulSpline(points[0].mUnk_04, k0) + MulSpline(points[1].mUnk_04, k1)));
    out->z = MulSpline(points[3].mUnk_08, k3) +
             (MulSpline(points[2].mUnk_08, k2) + (MulSpline(points[0].mUnk_08, k0) + MulSpline(points[1].mUnk_08, k1)));
}

// The same for the segment before the last
void EvaluateBSplineBeforeLast(Vec3 *out, ScrollPathPoint *points, s32 time) {
    s32 k0;
    s32 k1;
    s32 k2;
    s32 k3;
    s32 t2;
    s32 t3;
    s32 u2;
    s32 u3;
    s32 u;
    t2 = MulSpline(time, time);
    t3 = MulSpline(t2, time);
    u = 0x1000 - time;
    u2 = MulSpline(u, u);
    u3 = MulSpline(u2, u);
    k0 = MulSpline(u3, 0x2ab);
    k1 = (u >> 1) + (-(u3 >> 1) + (u2 >> 1)) + 0x2ab;
    k2 = (u >> 2) + (MulSpline(u3, 0x955) - ((u2 * 5) >> 2)) + 0x955;
    k3 = t3 >> 2;
    out->x = MulSpline(points[3].mUnk_00, k3) +
             (MulSpline(points[2].mUnk_00, k2) + (MulSpline(points[0].mUnk_00, k0) + MulSpline(points[1].mUnk_00, k1)));
    out->y = MulSpline(points[3].mUnk_04, k3) +
             (MulSpline(points[2].mUnk_04, k2) + (MulSpline(points[0].mUnk_04, k0) + MulSpline(points[1].mUnk_04, k1)));
    out->z = MulSpline(points[3].mUnk_08, k3) +
             (MulSpline(points[2].mUnk_08, k2) + (MulSpline(points[0].mUnk_08, k0) + MulSpline(points[1].mUnk_08, k1)));
}

#pragma thumb off
