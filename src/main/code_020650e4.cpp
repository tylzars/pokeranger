#include "main/code_020650e4.h"
#include "main/code_020651f8.h"
#include "itcm/code_01ffe930.h"
#include "main/code_020b1478.h"

#pragma thumb off

BOOL IsOverlappingFlat(CollisionShape *shape, CollisionShape *other) {
    Vec3 delta;
    s32 extentSum = shape->mScaledExtent + other->mScaledExtent;
    if (TryGetShapeOffset(shape, &delta, other, extentSum) == FALSE) {
        return FALSE;
    }
    delta.y = 0;
    return GetVecLengthSquared(&delta) < MUL_FIXED12_ROUNDED(extentSum, extentSum);
}

BOOL IsOverlappingWithHeightSlack(CollisionShape *shape, CollisionShape *other, s32 heightSlack) {
    Vec3 delta;
    s32 extentSum = shape->mScaledExtent + other->mScaledExtent;
    if (TryGetShapeOffset(shape, &delta, other, extentSum) == FALSE) {
        return FALSE;
    }
    if (delta.y < 0) {
        if (delta.y < -heightSlack) {
            delta.y = delta.y + heightSlack;
        } else {
            delta.y = 0;
        }
    } else {
        if (delta.y > heightSlack) {
            delta.y = delta.y - heightSlack;
        } else {
            delta.y = 0;
        }
    }
    return GetVecLengthSquared(&delta) < MUL_FIXED12_ROUNDED(extentSum, extentSum);
}
