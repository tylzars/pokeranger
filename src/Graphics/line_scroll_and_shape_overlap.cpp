#include "Graphics/line_scroll_and_shape_overlap.h"
#include "Graphics/shadow_quad_draw.h"
#include "Graphics/vblank_interrupt.h"
#include "Graphics/line_scroll_mgr.h"
#include "Collision/coll_common.h"
#include "Math/normalize_length_and_rotate.h"
#include "fixed_divide_and_square_root.h"
#include "registers.h"

enum SweepLengthSquared { SWEEP_LENGTH_ZERO };

#pragma thumb off

extern "C" BOOL TryGetShapeOffset(CollisionShape *first, Vec3 *offset, CollisionShape *second, s32 range) {
    offset->x = first->mPos.x - second->mPos.x;
    if (offset->x > 0) {
        if (offset->x > range) {
            return FALSE;
        }
    } else if (offset->x < -range) {
        return FALSE;
    }
    offset->z = first->mPos.z - second->mPos.z;
    if (offset->z > 0) {
        if (offset->z > range) {
            return FALSE;
        }
    } else if (offset->z < -range) {
        return FALSE;
    }
    offset->y = first->mPos.y - second->mPos.y;
    return TRUE;
}

extern "C" BOOL DoShapesOverlap(CollisionShape *shape, CollisionShape *other) {
    Vec3 offset;
    s32 reach = shape->mScaledExtent + other->mScaledExtent;
    if (TryGetShapeOffset(shape, &offset, other, reach) == FALSE) {
        return FALSE;
    }
    s32 distanceSquared = GetVecLengthSquared(&offset);
    if (distanceSquared < MUL_FIXED12_ROUNDED(reach, reach)) {
        if (shape->mScaledHoleExtent > other->mScaledExtent) {
            s32 inner = shape->mScaledHoleExtent - other->mScaledExtent;
            if (distanceSquared < MUL_FIXED12_ROUNDED(inner, inner)) {
                return FALSE;
            }
        }
        if (other->mScaledHoleExtent > shape->mScaledExtent) {
            s32 otherInner = other->mScaledHoleExtent - shape->mScaledExtent;
            if (distanceSquared < MUL_FIXED12_ROUNDED(otherInner, otherInner)) {
                return FALSE;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// Stores how far along the move from the start point the circle first reaches the point.
extern "C" BOOL ComputeCornerHitTime(s32 pointX, s32 pointZ, s32 radius, s32 startX, s32 startZ, s32 endX, s32 endZ,
                                     s32 *time) {
    s32 moveX = endX - startX;
    s32 relX = pointX - startX;
    s32 relZ = pointZ - startZ;
    s32 moveZ = endZ - startZ;
    SweepLengthSquared lengthSquared =
        (SweepLengthSquared) (MUL_FIXED12_ROUNDED(moveX, moveX) + MUL_FIXED12_ROUNDED(moveZ, moveZ));
    s32 dot = MUL_FIXED12_ROUNDED(relX, moveX) + MUL_FIXED12_ROUNDED(relZ, moveZ);
    s32 along = DivideFixed(dot, lengthSquared) << 6;
    s32 offX = relX - (MUL_FIXED12_ROUNDED(moveX, along) >> 6);
    s32 offZ = relZ - (MUL_FIXED12_ROUNDED(moveZ, along) >> 6);
    SweepLengthSquared offSquared =
        (SweepLengthSquared) (MUL_FIXED12_ROUNDED(offX, offX) + MUL_FIXED12_ROUNDED(offZ, offZ));
    s32 slack = MUL_FIXED12_ROUNDED(radius, radius) - offSquared;
    if (slack < 0) {
        return FALSE;
    }
    *time = along - (FX_Sqrt(DivideFixed(slack, lengthSquared)) << 6);
    return TRUE;
}
