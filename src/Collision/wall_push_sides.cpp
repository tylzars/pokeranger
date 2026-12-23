#include "Collision/wall_push_sides.h"
#include "Collision/wall_overlap_sides.h"

#pragma thumb off

// Retries with a smaller radius until the overlapped sides leave a way to push out.
extern "C" s32 GetProbePushSides(MapColl &probe, s32 *pos, s32 *bounds, s32 *cell) {
    s32 sides = GetWallOverlapSides(probe, pos, bounds, cell, probe.mRadius);
    if (sides != 0) {
        s32 count = 0;
        s32 radius = probe.mRadius;
        do {
            if (sides & WALL_SIDE_POS_Z) {
                if (sides & WALL_SIDE_NEG_Z) {
                    sides &= ~(WALL_SIDE_POS_Z | WALL_SIDE_NEG_Z);
                }
            }
            if (sides & WALL_SIDE_POS_X) {
                if (sides & WALL_SIDE_NEG_X) {
                    sides &= ~(WALL_SIDE_POS_X | WALL_SIDE_NEG_X);
                }
            }
            count = 0;
            if (sides & WALL_SIDE_POS_X_POS_Z) {
                count++;
            }
            if (sides & WALL_SIDE_NEG_X_POS_Z) {
                count++;
            }
            if (sides & WALL_SIDE_POS_X_NEG_Z) {
                count++;
            }
            if (sides & WALL_SIDE_NEG_X_NEG_Z) {
                count++;
            }
            if (count > 1) {
                sides &=
                    ~(WALL_SIDE_POS_X_POS_Z | WALL_SIDE_POS_X_NEG_Z | WALL_SIDE_NEG_X_NEG_Z | WALL_SIDE_NEG_X_POS_Z);
            }
            if (sides != 0) {
                return sides;
            }
            radius -= 0x400;
            if (radius <= 0) {
                break;
            }
            sides = GetWallOverlapSides(probe, pos, bounds, cell, radius);
        } while (sides != 0);
        return WALL_SIDES_STUCK;
    }
    return sides;
}
