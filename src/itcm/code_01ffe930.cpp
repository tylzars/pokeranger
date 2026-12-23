#include "itcm/code_01ffe930.h"
#include "itcm/code_01ffece4.h"
#include "main/code_020b1064.h"
#include "main/code_0206634c.h"
#include "main/code_0206672c.h"
#include "main/code_020651f8.h"
#include "main/code_020b1478.h"
#include "code_020c1734.h"
#include "code_020c1504.h"
#include "registers.h"

#pragma thumb off

enum SweepLengthSquared { SWEEP_LENGTH_ZERO };

extern "C" void ApplySplitLineScroll(s32 line, s32 layer) {
    s32 *offset = &gLineScrollLayers[layer].mOffset;
    s32 shift;
    if (offset[1] < 0) {
        return;
    }
    if (line < 80 || line > 192) {
        shift = offset[0] + 4;
    } else {
        shift = 4 - offset[0];
    }
    if (gLineScrollLayers[layer].mAffine == 0) {
        WriteShiftedBgOffset(layer, 0, shift);
    }
}

extern "C" void ApplyLineScrollsAtHBlank(u32 unused) {
    u32 i;
    s32 line;
    ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 2;
    line = reg_GX_VCOUNT;
    if (line < 192) {
        for (i = 0; i < LINE_SCROLL_LAYER_COUNT; i++) {
            switch (GetLineScrollLayerType(i)) {
                case LINE_SCROLL_TYPE_NONE:
                    break;
                case LINE_SCROLL_TYPE_WAVE:
                    ApplyLineScrollWave(line, i);
                    break;
                case LINE_SCROLL_TYPE_SPLIT:
                    ApplySplitLineScroll(line, i);
                    break;
            }
        }
    }
}

extern "C" s32 TryGetShapeOffset(CollisionShape *first, Vec3 *offset, CollisionShape *second, s32 range) {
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

extern "C" s32 DoShapesOverlap(void *firstArg, void *secondArg) {
    CollisionShape *shape = (CollisionShape *) firstArg;
    CollisionShape *other = (CollisionShape *) secondArg;
    Vec3 offset;
    s32 reach = shape->mScaledExtent + other->mScaledExtent;
    if (TryGetShapeOffset(shape, &offset, other, reach) == 0) {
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
extern "C" s32 ComputeCornerHitTime(s32 pointX, s32 pointZ, s32 radius, s32 startX, s32 startZ, s32 endX, s32 endZ,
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
