#include "itcm/code_01ffe2dc.h"
#include "main/code_020586a8.h"

#pragma thumb off

static inline s32 ComputeDistanceSquared(s32 pointX, s32 centerX, s32 pointZ, s32 centerZ) {
    s32 deltaX = pointX - centerX;
    s32 deltaZ = pointZ - centerZ;
    return (s32) (((s64) deltaX * deltaX + 0x800) >> 12) + (s32) (((s64) deltaZ * deltaZ + 0x800) >> 12);
}

extern "C" s32 GetWallOverlapSides(Unk02058450E *probe, s32 *pos, s32 *bounds, s32 *cell, s32 radius) {
    s32 maxZ, minZ, maxX, minX;
    s32 sides, row, col, radiusSquared, centerX, centerZ;

    s32 reach = radius << 6;
    centerX = pos[0] << 6;
    centerZ = pos[1] << 6;
    maxZ = centerZ + reach;
    minZ = centerZ - reach;
    maxX = centerX + reach;
    minX = centerX - reach;
    radiusSquared = MUL_FIXED12_ROUNDED(reach, reach);
    sides = 0;
    for (row = bounds[1]; row <= bounds[3]; row++) {
        for (col = bounds[0]; col <= bounds[2]; col++) {
            s32 lowZ = row << 18;
            s32 highZ = (row + 1) << 18;
            Unk02058450D attr = GetMaskedCellAttr(probe, col, row);
            s32 bits = attr.mUnk_00;
            s32 terrain = attr.mUnk_04;
            if (bits == 0 && terrain == 0) {
                continue;
            }
            s32 lowX = (col * 64) << 12;
            {
                s32 highX = (col + 1) << 18;
                if ((bits & ~CELL_EDGE_MASK) != 0) {
                    if (col == cell[0] && row == cell[1]) {
                        continue;
                    }
                    if (col == cell[0]) {
                        if (row > cell[1]) {
                            if (lowZ < maxZ) {
                                sides |= WALL_SIDE_POS_Z;
                            }
                        } else if (row < cell[1]) {
                            if (highZ > minZ) {
                                sides |= WALL_SIDE_NEG_Z;
                            }
                        }
                    } else if (row == cell[1]) {
                        if (col > cell[0]) {
                            if (lowX < maxX) {
                                sides |= WALL_SIDE_POS_X;
                            }
                        } else if (col < cell[0]) {
                            if (highX > minX) {
                                sides |= WALL_SIDE_NEG_X;
                            }
                        }
                    } else if (col > cell[0]) {
                        if (row > cell[1]) {
                            if (radiusSquared > ComputeDistanceSquared(lowX, centerX, lowZ, centerZ)) {
                                sides |= WALL_SIDE_POS_X_POS_Z;
                            }
                        } else if (row < cell[1]) {
                            if (radiusSquared > ComputeDistanceSquared(lowX, centerX, highZ, centerZ)) {
                                sides |= WALL_SIDE_POS_X_NEG_Z;
                            }
                        }
                    } else if (col < cell[0]) {
                        if (row > cell[1]) {
                            if (radiusSquared > ComputeDistanceSquared(highX, centerX, lowZ, centerZ)) {
                                sides |= WALL_SIDE_NEG_X_POS_Z;
                            }
                        } else if (row < cell[1]) {
                            if (radiusSquared > ComputeDistanceSquared(highX, centerX, highZ, centerZ)) {
                                sides |= WALL_SIDE_NEG_X_NEG_Z;
                            }
                        }
                    }
                } else {
                    if (bits & CELL_EDGE_MIN_Z) {
                        if (lowZ < centerZ) {
                            if (lowX > centerX) {
                                if (radiusSquared > ComputeDistanceSquared(lowX, centerX, lowZ, centerZ)) {
                                    sides |= WALL_SIDE_POS_X_NEG_Z;
                                }
                            } else if (highX < centerX) {
                                if (radiusSquared > ComputeDistanceSquared(highX, centerX, lowZ, centerZ)) {
                                    sides |= WALL_SIDE_NEG_X_NEG_Z;
                                }
                            } else if (lowZ > minZ) {
                                sides |= WALL_SIDE_NEG_Z;
                            }
                        }
                    } else if (bits & CELL_EDGE_MAX_Z) {
                        if (highZ > centerZ) {
                            if (lowX > centerX) {
                                if (radiusSquared > ComputeDistanceSquared(lowX, centerX, highZ, centerZ)) {
                                    sides |= WALL_SIDE_POS_X_POS_Z;
                                }
                            } else if (highX < centerX) {
                                if (radiusSquared > ComputeDistanceSquared(highX, centerX, highZ, centerZ)) {
                                    sides |= WALL_SIDE_NEG_X_POS_Z;
                                }
                            } else if (highZ < maxZ) {
                                sides |= WALL_SIDE_POS_Z;
                            }
                        }
                    }
                    if (bits & CELL_EDGE_MIN_X) {
                        if (lowX < centerX) {
                            if (lowZ > centerZ) {
                                if (radiusSquared > ComputeDistanceSquared(lowX, centerX, lowZ, centerZ)) {
                                    sides |= WALL_SIDE_NEG_X_POS_Z;
                                }
                            } else if (highZ < centerZ) {
                                if (radiusSquared > ComputeDistanceSquared(lowX, centerX, highZ, centerZ)) {
                                    sides |= WALL_SIDE_NEG_X_NEG_Z;
                                }
                            } else if (lowX > minX) {
                                sides |= WALL_SIDE_NEG_X;
                            }
                        }
                    } else if (bits & CELL_EDGE_MAX_X) {
                        if (highX > centerX) {
                            if (lowZ > centerZ) {
                                if (radiusSquared > ComputeDistanceSquared(highX, centerX, lowZ, centerZ)) {
                                    sides |= WALL_SIDE_POS_X_POS_Z;
                                }
                            } else if (highZ < centerZ) {
                                if (radiusSquared > ComputeDistanceSquared(highX, centerX, highZ, centerZ)) {
                                    sides |= WALL_SIDE_POS_X_NEG_Z;
                                }
                            } else if (highX < maxX) {
                                sides |= WALL_SIDE_POS_X;
                            }
                        }
                    }
                }
            }
            if (sides == WALL_SIDES_ALL) {
                return sides;
            }
        }
    }
    return sides;
}
