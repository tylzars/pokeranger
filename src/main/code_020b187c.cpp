#include "main/code_020b187c.h"

#pragma thumb on

#pragma optimization_level 0

static inline s32 MulSpline(s32 value, s32 factor) {
    return MUL_FIXED12_ROUNDED(value, factor);
}

// Point at the given time on the cubic B-spline of four points
void EvaluateBSpline(Vec3 *out, ScrollPathPoint *points, s32 time) {
    s32 timeCubed;
    s32 remaining;
    s32 weight0;
    s32 weight1;
    s32 weight2;
    s32 weight3;
    s32 tripleCube;
    s32 sixSquares;
    s32 sum;
    s32 timeSquared;
    remaining = 0x1000 - time;
    timeSquared = MulSpline(time, time);
    timeCubed = MulSpline(timeSquared, time);
    weight0 = MulSpline(remaining, remaining);
    weight0 = MulSpline(weight0, remaining);
    weight0 = MulSpline(weight0, 0x2ab);
    tripleCube = timeCubed + (timeCubed + timeCubed);
    sixSquares = timeSquared + (timeSquared + (timeSquared + (timeSquared + (timeSquared + timeSquared))));
    weight1 = tripleCube - sixSquares + 0x4000;
    weight1 = MulSpline(0x2ab, weight1);
    sum = time + (-timeCubed + timeSquared);
    sum = sum + (sum + sum);
    weight2 = MulSpline(0x2ab, sum + 0x1000);
    weight3 = MulSpline(0x2ab, timeCubed);
    out->x = MulSpline(points[3].mSpeed, weight3) +
             (MulSpline(points[2].mSpeed, weight2) +
              (MulSpline(points[0].mSpeed, weight0) + MulSpline(points[1].mSpeed, weight1)));
    out->y = MulSpline(points[3].mX, weight3) +
             (MulSpline(points[2].mX, weight2) + (MulSpline(points[0].mX, weight0) + MulSpline(points[1].mX, weight1)));
    out->z = MulSpline(points[3].mY, weight3) +
             (MulSpline(points[2].mY, weight2) + (MulSpline(points[0].mY, weight0) + MulSpline(points[1].mY, weight1)));
}

// The same for the last segment, which ends on the last point
void EvaluateBSplineLast(Vec3 *out, ScrollPathPoint *points, s32 time) {
    s32 weight0;
    s32 weight1;
    s32 weight2;
    s32 weight3;
    s32 timeSquared;
    s32 timeCubed;
    s32 remainingSquared;
    s32 remainingCubed;
    s32 remaining;
    timeSquared = MulSpline(time, time);
    timeCubed = MulSpline(timeSquared, time);
    remaining = 0x1000 - time;
    remainingSquared = MulSpline(remaining, remaining);
    remainingCubed = MulSpline(remainingSquared, remaining);
    weight0 = MulSpline(remainingCubed, 0x2ab);
    weight1 = MulSpline(remainingCubed, -0xeab) + MulSpline(remainingSquared, 0x1800);
    weight2 =
        MulSpline(remainingCubed, 0x1c00) + MulSpline(remainingSquared, -0x4800) + remaining + remaining + remaining;
    weight3 = timeCubed;
    out->x = MulSpline(points[3].mSpeed, weight3) +
             (MulSpline(points[2].mSpeed, weight2) +
              (MulSpline(points[0].mSpeed, weight0) + MulSpline(points[1].mSpeed, weight1)));
    out->y = MulSpline(points[3].mX, weight3) +
             (MulSpline(points[2].mX, weight2) + (MulSpline(points[0].mX, weight0) + MulSpline(points[1].mX, weight1)));
    out->z = MulSpline(points[3].mY, weight3) +
             (MulSpline(points[2].mY, weight2) + (MulSpline(points[0].mY, weight0) + MulSpline(points[1].mY, weight1)));
}

// The same for the segment before the last
void EvaluateBSplineBeforeLast(Vec3 *out, ScrollPathPoint *points, s32 time) {
    s32 weight0;
    s32 weight1;
    s32 weight2;
    s32 weight3;
    s32 timeSquared;
    s32 timeCubed;
    s32 remainingSquared;
    s32 remainingCubed;
    s32 remaining;
    timeSquared = MulSpline(time, time);
    timeCubed = MulSpline(timeSquared, time);
    remaining = 0x1000 - time;
    remainingSquared = MulSpline(remaining, remaining);
    remainingCubed = MulSpline(remainingSquared, remaining);
    weight0 = MulSpline(remainingCubed, 0x2ab);
    weight1 = (remaining >> 1) + (-(remainingCubed >> 1) + (remainingSquared >> 1)) + 0x2ab;
    weight2 = (remaining >> 2) + (MulSpline(remainingCubed, 0x955) - ((remainingSquared * 5) >> 2)) + 0x955;
    weight3 = timeCubed >> 2;
    out->x = MulSpline(points[3].mSpeed, weight3) +
             (MulSpline(points[2].mSpeed, weight2) +
              (MulSpline(points[0].mSpeed, weight0) + MulSpline(points[1].mSpeed, weight1)));
    out->y = MulSpline(points[3].mX, weight3) +
             (MulSpline(points[2].mX, weight2) + (MulSpline(points[0].mX, weight0) + MulSpline(points[1].mX, weight1)));
    out->z = MulSpline(points[3].mY, weight3) +
             (MulSpline(points[2].mY, weight2) + (MulSpline(points[0].mY, weight0) + MulSpline(points[1].mY, weight1)));
}

#pragma thumb off
