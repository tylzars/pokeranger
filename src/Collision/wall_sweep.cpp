#include "Collision/wall_sweep.h"
#include "Collision/cell_terrain.h"
#include "Character/character_mgr.h"
#include "Map/map.h"
#include "Collision/wall_push_sides.h"
#include "Graphics/line_scroll_and_shape_overlap.h"
#include "Collision/probe_map_and_free_tests.h"
#include "Math/vector_length_xz.h"
#include "Math/vector_arithmetic.h"
#include "code_020c1504.h"
#include "code_020c1734.h"
#include "Collision/wall_overlap_sides.h"
// direction of the sweep
#define MOVE_DIR_NONE 0
#define MOVE_DIR_NEG_Z 1
#define MOVE_DIR_NEG_X_NEG_Z 2
#define MOVE_DIR_NEG_X 3
#define MOVE_DIR_NEG_X_POS_Z 4
#define MOVE_DIR_POS_Z 5
#define MOVE_DIR_POS_X_POS_Z 6
#define MOVE_DIR_POS_X 7
#define MOVE_DIR_POS_X_NEG_Z 8
// part of a cell the sweep touches first
#define WALL_HIT_NONE 0
#define WALL_HIT_CORNER_MIN_X_MIN_Z 1
#define WALL_HIT_EDGE_MIN_X 2
#define WALL_HIT_CORNER_MIN_X_MAX_Z 3
#define WALL_HIT_EDGE_MAX_Z 4
#define WALL_HIT_CORNER_MAX_X_MAX_Z 5
#define WALL_HIT_EDGE_MAX_X 6
#define WALL_HIT_CORNER_MAX_X_MIN_Z 7
#define WALL_HIT_EDGE_MIN_Z 8

#pragma thumb off

static inline void ClampCellToMap(MapColl &probe, s32 *x, s32 *z) {
    MapCollHeader *header = probe.mMap->mCollHeader;
    if (header != NULL) {
        if (*x < 0) {
            *x = 0;
        } else if (*x > header->mWidth - 1) {
            *x = header->mWidth - 1;
        }
        if (*z < 0) {
            *z = 0;
        } else if (*z > header->mHeight - 1) {
            *z = header->mHeight - 1;
        }
    }
}

static inline MapCellAttr *GetProbeCellAttr(MapColl &probe, s32 x, s32 z) {
    Map *map = probe.mMap;
    MapCollHeader *header = map->mCollHeader;
    if (header != NULL && x >= 0 && x < header->mWidth && z >= 0 && z < header->mHeight) {
        u16 *cells = header->mCells + header->mWidth * z;
        u16 cell = cells[x];
        if ((cell & MAP_CELL_OVERRIDE) > 0) {
            return map->mCellOverrides[cell & MAP_CELL_OVERRIDE_INDEX].mAttr;
        }
        return &header->mAttrs[cell & MAP_CELL_ATTR_INDEX];
    }
    return &map->mDefaultCellAttr;
}

// Unit vector leading away from the overlapped sides of a circle; straight sides count before corners.
static inline VecXz GetPushDirection(s32 sides) {
    VecXz direction;
    if (sides & WALL_SIDE_POS_Z) {
        if (sides & WALL_SIDE_POS_X) {
            direction.mX = -2896;
            direction.mZ = -2896;
        } else if (sides & WALL_SIDE_NEG_X) {
            direction.mX = 2896;
            direction.mZ = -2896;
        } else {
            direction.mX = 0;
            direction.mZ = -4096;
        }
    } else if (sides & WALL_SIDE_NEG_Z) {
        if (sides & WALL_SIDE_POS_X) {
            direction.mX = -2896;
            direction.mZ = 2896;
        } else if (sides & WALL_SIDE_NEG_X) {
            direction.mX = 2896;
            direction.mZ = 2896;
        } else {
            direction.mX = 0;
            direction.mZ = 4096;
        }
    } else if (sides & WALL_SIDE_POS_X) {
        direction.mX = -4096;
        direction.mZ = 0;
    } else if (sides & WALL_SIDE_NEG_X) {
        direction.mX = 4096;
        direction.mZ = 0;
    } else if (sides & WALL_SIDE_POS_X_POS_Z) {
        direction.mX = -2896;
        direction.mZ = -2896;
    } else if (sides & WALL_SIDE_NEG_X_POS_Z) {
        direction.mX = 2896;
        direction.mZ = -2896;
    } else if (sides & WALL_SIDE_POS_X_NEG_Z) {
        direction.mX = -2896;
        direction.mZ = 2896;
    } else if (sides & WALL_SIDE_NEG_X_NEG_Z) {
        direction.mX = 2896;
        direction.mZ = 2896;
    }
    return direction;
}

static inline VecXz AddVecXz(const VecXz &first, const VecXz &second) {
    VecXz sum = first;
    sum.mX += second.mX;
    sum.mZ += second.mZ;
    return sum;
}

static inline VecXz ScaleVecXz(const VecXz &vec, s32 factor) {
    VecXz scaled = vec;
    scaled.mX = MUL_FIXED12_ROUNDED(scaled.mX, factor);
    scaled.mZ = MUL_FIXED12_ROUNDED(scaled.mZ, factor);
    return scaled;
}

static inline s32 GetCollisionBits(const MapCellAttr &attr) {
    return attr.mCollision;
}

static inline void SetCellBounds(s32 *bounds, s32 minX, s32 minZ, s32 maxX, s32 maxZ) {
    bounds[0] = minX >> 12;
    bounds[1] = minZ >> 12;
    bounds[2] = maxX >> 12;
    bounds[3] = maxZ >> 12;
}

static inline void SetCellFromPos(s32 *cell, const VecXz &pos) {
    cell[0] = pos.mX >> 12;
    cell[1] = pos.mZ >> 12;
}

static inline s32 ToSweepUnits(s32 value) {
    value <<= 6;
    return value;
}

// Sweeps a circle from start to target and records the first wall it meets. TRUE on a hit.
extern "C" BOOL SweepProbeAgainstWalls(MapColl &probe, Vec3 *start, Vec3 *target) {
    Vec3 delta;
    VecXz startLocal;
    VecXz move;
    s32 startCell[2];
    VecXz endLocal;
    s32 xPerZ, radius, pushSides, bestTime, hitZ, j, i, hitKind, edgePos, cornerCol, cornerRow, gapX, gapLength,
        radiusSquared, hitCol, hitRow;
    s64 moveX, moveZ;
    s32 bestKind, cellMaxX, cellMinX, cellMinZ, cellMaxZ, sweepRadius;
    s32 contactX, contactZ, restX, restZ, hitX;
    s32 moveOctant, chordOffset;
    s32 crossX, crossZ;
    s32 slideX, slideZ, gapZ, normalX, normalZ, alongX, alongZ, alongLength, pushLength;
    MapCellAttr *hitAttr;

    delta.x = start->x;
    delta.y = start->y;
    delta.z = start->z;
    SubtractVec(&delta, target);
    GetVecLengthXZ(&delta);
    probe.mHit = FALSE;
    probe.mStuck = FALSE;
    probe.mHitCollision.mCollision = 0;
    probe.mHitCollision.mTerrain = 0;
    if (probe.mDisabled != 0) {
        return FALSE;
    }
    radius = probe.mRadius;
    Vec3 origin = probe.mMap->mOrigin;
    s32 bounds[4];
    startLocal.mX = start->x - origin.x;
    startLocal.mZ = start->z - origin.z;
    endLocal.mX = target->x - origin.x;
    endLocal.mZ = target->z - origin.z;
    move.mX = target->x - start->x;
    move.mZ = target->z - start->z;
    s32 minX = startLocal.mX;
    s32 minZ = startLocal.mZ;
    s32 maxX = startLocal.mX;
    s32 maxZ = startLocal.mZ;
    s32 margin = probe.mRadius + 0x800;
    SetCellFromPos(startCell, startLocal);
    minX -= margin;
    minZ -= margin;
    maxX += margin;
    maxZ += margin;
    SetCellBounds(bounds, minX, minZ, maxX, maxZ);
    ClampCellToMap(probe, &bounds[0], &bounds[1]);
    ClampCellToMap(probe, &bounds[2], &bounds[3]);
    pushSides = GetProbePushSides(probe, &startLocal.mX, bounds, startCell);
    if (pushSides == WALL_SIDES_STUCK) {
        probe.mContactPos = probe.mReflectPos = probe.mHitPos = *start;
        probe.mHit = TRUE;
        probe.mStuck = TRUE;
        return TRUE;
    }
    // A circle already overlapping a wall sweeps out of it instead of along its own move.
    if (pushSides != 0) {
        move = GetPushDirection(pushSides);
        endLocal = AddVecXz(startLocal, ScaleVecXz(move, probe.mRadius));
    }
    if (move.mX == 0) {
        if (move.mZ < 0) {
            moveOctant = MOVE_DIR_NEG_Z;
        } else if (move.mZ > 0) {
            moveOctant = MOVE_DIR_POS_Z;
        } else {
            moveOctant = MOVE_DIR_NONE;
        }
    } else if (move.mX < 0) {
        if (move.mZ < 0) {
            moveOctant = MOVE_DIR_NEG_X_NEG_Z;
        } else if (move.mZ > 0) {
            moveOctant = MOVE_DIR_NEG_X_POS_Z;
        } else {
            moveOctant = MOVE_DIR_NEG_X;
        }
    } else if (move.mX > 0) {
        if (move.mZ < 0) {
            moveOctant = MOVE_DIR_POS_X_NEG_Z;
        } else if (move.mZ > 0) {
            moveOctant = MOVE_DIR_POS_X_POS_Z;
        } else {
            moveOctant = MOVE_DIR_POS_X;
        }
    }
    if (moveOctant == MOVE_DIR_NONE) {
        return FALSE;
    }
    s32 highX, highZ, sweepMargin, probeRadius, lowX, lowZ;
    highZ = startLocal.mZ;
    highX = startLocal.mX;
    probeRadius = probe.mRadius;
    if (highX < endLocal.mX) {
        lowX = highX;
        highX = endLocal.mX;
    } else {
        lowX = endLocal.mX;
    }
    if (highZ < endLocal.mZ) {
        lowZ = highZ;
        highZ = endLocal.mZ;
    } else {
        lowZ = endLocal.mZ;
    }
    sweepMargin = probeRadius + 0x800;
    lowX -= sweepMargin;
    lowZ -= sweepMargin;
    highX += sweepMargin;
    highZ += sweepMargin;
    SetCellBounds(bounds, lowX, lowZ, highX, highZ);
    SetCellFromPos(startCell, startLocal);
    ClampCellToMap(probe, &bounds[0], &bounds[1]);
    ClampCellToMap(probe, &bounds[2], &bounds[3]);
    // The sweep works in a finer fixed point than the positions, so a cell spans 1 << 18 units.
    move.mX <<= 6;
    move.mZ <<= 6;
    startLocal.mX <<= 6;
    startLocal.mZ <<= 6;
    bestTime = 0x18c0000;
    sweepRadius = radius << 6;
    radiusSquared = MUL_FIXED12_ROUNDED(sweepRadius, sweepRadius);
    bestKind = WALL_HIT_NONE;
    moveZ = move.mZ;
    moveX = move.mX;
    {
        s32 zPerX;
        if (move.mZ == 0) {
            xPerZ = 0;
        } else {
            xPerZ = DivideFixed(moveX, moveZ);
        }
        if (move.mX == 0) {
            zPerX = 0;
        } else {
            zPerX = DivideFixed(moveZ, move.mX);
        }
        for (j = bounds[1]; j <= bounds[3]; j++) {
            i = bounds[0];
            cellMinZ = j << 18;
            cellMaxZ = (j + 1) << 18;
            for (; i <= bounds[2]; i++) {
                MapCellAttr cellAttr = GetMaskedCellAttr(probe, i, j);
                s32 time;
                if (cellAttr.mCollision == 0 && cellAttr.mTerrain == 0) {
                    continue;
                }
                cellMinX = i << 18;
                cellMaxX = (i + 1) << 18;
                edgePos = 0;
                // A solid cell is tested only on the sides and corners that face the move.
                if ((GetCollisionBits(cellAttr) & ~CELL_EDGE_MASK) != 0) {
                    if (i == startCell[0] && j == startCell[1]) {
                        continue;
                    }
                    if (moveOctant == MOVE_DIR_NEG_Z) {
                        if (startLocal.mZ < cellMaxZ) {
                            continue;
                        }
                        if (startLocal.mX + sweepRadius < cellMinX) {
                            continue;
                        }
                        if (cellMaxX < startLocal.mX - sweepRadius) {
                            continue;
                        }
                        if (startLocal.mX < cellMinX) {
                            s32 sideGap = cellMinX - startLocal.mX;
                            chordOffset = FX_Sqrt(radiusSquared - MUL_FIXED12_ROUNDED(sideGap, sideGap));
                            if (chordOffset == 0) {
                                continue;
                            }
                            hitKind = WALL_HIT_CORNER_MIN_X_MAX_Z;
                        } else if (cellMaxX < startLocal.mX) {
                            s32 sideGap = startLocal.mX - cellMaxX;
                            chordOffset = FX_Sqrt(radiusSquared - MUL_FIXED12_ROUNDED(sideGap, sideGap));
                            if (chordOffset == 0) {
                                continue;
                            }
                            hitKind = WALL_HIT_CORNER_MAX_X_MAX_Z;
                        } else {
                            chordOffset = sweepRadius;
                            hitKind = WALL_HIT_EDGE_MAX_Z;
                        }
                        if (chordOffset > 0) {
                            edgePos = cellMaxZ + chordOffset + 63;
                        } else if (chordOffset < 0) {
                            edgePos = cellMaxZ + chordOffset - 63;
                        } else {
                            edgePos = cellMaxZ;
                        }
                        time = DivideFixed((cellMaxZ + chordOffset - startLocal.mZ) << 6, moveZ);
                    } else if (moveOctant == MOVE_DIR_POS_Z) {
                        if (startLocal.mZ > cellMinZ) {
                            continue;
                        }
                        if (startLocal.mX + sweepRadius < cellMinX) {
                            continue;
                        }
                        if (cellMaxX < startLocal.mX - sweepRadius) {
                            continue;
                        }
                        if (startLocal.mX < cellMinX) {
                            s32 sideGap = cellMinX - startLocal.mX;
                            chordOffset = FX_Sqrt(radiusSquared - MUL_FIXED12_ROUNDED(sideGap, sideGap));
                            if (chordOffset == 0) {
                                continue;
                            }
                            hitKind = WALL_HIT_CORNER_MIN_X_MIN_Z;
                        } else if (cellMaxX < startLocal.mX) {
                            s32 sideGap = startLocal.mX - cellMaxX;
                            chordOffset = FX_Sqrt(radiusSquared - MUL_FIXED12_ROUNDED(sideGap, sideGap));
                            if (chordOffset == 0) {
                                continue;
                            }
                            hitKind = WALL_HIT_CORNER_MAX_X_MIN_Z;
                        } else {
                            chordOffset = sweepRadius;
                            hitKind = WALL_HIT_EDGE_MIN_Z;
                        }
                        if (-chordOffset > 0) {
                            edgePos = cellMinZ - chordOffset + 63;
                        } else if (-chordOffset < 0) {
                            edgePos = cellMinZ - chordOffset - 63;
                        } else {
                            edgePos = cellMinZ;
                        }
                        time = DivideFixed((cellMinZ - chordOffset - startLocal.mZ) << 6, moveZ);
                    } else if (moveOctant == MOVE_DIR_NEG_X) {
                        if (startLocal.mX < cellMaxX) {
                            continue;
                        }
                        if (startLocal.mZ + sweepRadius < cellMinZ) {
                            continue;
                        }
                        if (cellMaxZ < startLocal.mZ - sweepRadius) {
                            continue;
                        }
                        if (startLocal.mZ < cellMinZ) {
                            s32 sideGap = cellMinZ - startLocal.mZ;
                            chordOffset = FX_Sqrt(radiusSquared - MUL_FIXED12_ROUNDED(sideGap, sideGap));
                            if (chordOffset == 0) {
                                continue;
                            }
                            hitKind = WALL_HIT_CORNER_MAX_X_MIN_Z;
                        } else if (cellMaxZ < startLocal.mZ) {
                            s32 sideGap = startLocal.mZ - cellMaxZ;
                            chordOffset = FX_Sqrt(radiusSquared - MUL_FIXED12_ROUNDED(sideGap, sideGap));
                            if (chordOffset == 0) {
                                continue;
                            }
                            hitKind = WALL_HIT_CORNER_MAX_X_MAX_Z;
                        } else {
                            chordOffset = sweepRadius;
                            hitKind = WALL_HIT_EDGE_MAX_X;
                        }
                        if (chordOffset > 0) {
                            edgePos = cellMaxX + chordOffset + 63;
                        } else if (chordOffset < 0) {
                            edgePos = cellMaxX + chordOffset - 63;
                        } else {
                            edgePos = cellMaxX;
                        }
                        time = DivideFixed((cellMaxX + chordOffset - startLocal.mX) << 6, move.mX);
                    } else if (moveOctant == MOVE_DIR_POS_X) {
                        if (startLocal.mX > cellMinX) {
                            continue;
                        }
                        if (startLocal.mZ + sweepRadius < cellMinZ) {
                            continue;
                        }
                        if (cellMaxZ < startLocal.mZ - sweepRadius) {
                            continue;
                        }
                        if (startLocal.mZ < cellMinZ) {
                            s32 sideGap = cellMinZ - startLocal.mZ;
                            chordOffset = FX_Sqrt(radiusSquared - MUL_FIXED12_ROUNDED(sideGap, sideGap));
                            if (chordOffset == 0) {
                                continue;
                            }
                            hitKind = WALL_HIT_CORNER_MIN_X_MIN_Z;
                        } else if (cellMaxZ < startLocal.mZ) {
                            s32 sideGap = startLocal.mZ - cellMaxZ;
                            chordOffset = FX_Sqrt(radiusSquared - MUL_FIXED12_ROUNDED(sideGap, sideGap));
                            if (chordOffset == 0) {
                                continue;
                            }
                            hitKind = WALL_HIT_CORNER_MIN_X_MAX_Z;
                        } else {
                            chordOffset = sweepRadius;
                            hitKind = WALL_HIT_EDGE_MIN_X;
                        }
                        if (-chordOffset > 0) {
                            edgePos = cellMinX - chordOffset + 63;
                        } else if (-chordOffset < 0) {
                            edgePos = cellMinX - chordOffset - 63;
                        } else {
                            edgePos = cellMinX;
                        }
                        time = DivideFixed((cellMinX - chordOffset - startLocal.mX) << 6, move.mX);
                    } else if (moveOctant == MOVE_DIR_NEG_X_NEG_Z) {
                        s32 edgeZ = cellMaxZ + ToSweepUnits(radius);
                        crossX = startLocal.mX + MUL_FIXED12_ROUNDED(xPerZ, edgeZ - startLocal.mZ);
                        s32 maxEdgeX = cellMaxX + ToSweepUnits(radius);
                        crossZ = startLocal.mZ + MUL_FIXED12_ROUNDED(zPerX, maxEdgeX - startLocal.mX);
                        if (crossZ < cellMaxZ) {
                            if (crossZ > cellMinZ) {
                                hitKind = WALL_HIT_EDGE_MAX_X;
                                if (sweepRadius > 0) {
                                    cellMaxX = maxEdgeX + 63;
                                } else if (sweepRadius < 0) {
                                    cellMaxX = maxEdgeX - 63;
                                }
                                edgePos = cellMaxX;
                                time = DivideFixed((maxEdgeX - startLocal.mX) << 6, move.mX);
                            } else {
                                if (ComputeCornerHitTime(cellMaxX, cellMinZ, sweepRadius, startLocal.mX, startLocal.mZ,
                                                         endLocal.mX << 6, endLocal.mZ << 6, &time) == FALSE) {
                                    continue;
                                }
                                hitKind = WALL_HIT_CORNER_MAX_X_MIN_Z;
                            }
                        } else if (crossX < cellMaxX) {
                            if (crossX > cellMinX) {
                                edgePos = edgeZ;
                                hitKind = WALL_HIT_EDGE_MAX_Z;
                                time = DivideFixed((edgeZ - startLocal.mZ) << 6, moveZ);
                            } else {
                                if (ComputeCornerHitTime(cellMinX, cellMaxZ, sweepRadius, startLocal.mX, startLocal.mZ,
                                                         endLocal.mX << 6, endLocal.mZ << 6, &time) == FALSE) {
                                    continue;
                                }
                                hitKind = WALL_HIT_CORNER_MIN_X_MAX_Z;
                            }
                        } else {
                            if (ComputeCornerHitTime(cellMaxX, cellMaxZ, sweepRadius, startLocal.mX, startLocal.mZ,
                                                     endLocal.mX << 6, endLocal.mZ << 6, &time) == FALSE) {
                                continue;
                            }
                            hitKind = WALL_HIT_CORNER_MAX_X_MAX_Z;
                        }
                    } else if (moveOctant == MOVE_DIR_POS_X_NEG_Z) {
                        s32 edgeZ = cellMaxZ + ToSweepUnits(radius);
                        crossX = startLocal.mX + MUL_FIXED12_ROUNDED(xPerZ, edgeZ - startLocal.mZ);
                        s32 minEdgeX = cellMinX - ToSweepUnits(radius);
                        crossZ = startLocal.mZ + MUL_FIXED12_ROUNDED(zPerX, minEdgeX - startLocal.mX);
                        if (crossZ < cellMaxZ) {
                            if (crossZ > cellMinZ) {
                                hitKind = WALL_HIT_EDGE_MIN_X;
                                edgePos = minEdgeX;
                                time = DivideFixed((minEdgeX - startLocal.mX) << 6, move.mX);
                            } else {
                                if (ComputeCornerHitTime(cellMinX, cellMinZ, sweepRadius, startLocal.mX, startLocal.mZ,
                                                         endLocal.mX << 6, endLocal.mZ << 6, &time) == FALSE) {
                                    continue;
                                }
                                hitKind = WALL_HIT_CORNER_MIN_X_MIN_Z;
                            }
                        } else if (crossX > cellMinX) {
                            if (crossX < cellMaxX) {
                                hitKind = WALL_HIT_EDGE_MAX_Z;
                                if (sweepRadius > 0) {
                                    edgePos = edgeZ + 63;
                                } else if (sweepRadius < 0) {
                                    edgePos = edgeZ - 63;
                                } else {
                                    edgePos = cellMaxZ;
                                }
                                time = DivideFixed((edgeZ - startLocal.mZ) << 6, moveZ);
                            } else {
                                if (ComputeCornerHitTime(cellMaxX, cellMaxZ, sweepRadius, startLocal.mX, startLocal.mZ,
                                                         endLocal.mX << 6, endLocal.mZ << 6, &time) == FALSE) {
                                    continue;
                                }
                                hitKind = WALL_HIT_CORNER_MAX_X_MAX_Z;
                            }
                        } else {
                            if (ComputeCornerHitTime(cellMinX, cellMaxZ, sweepRadius, startLocal.mX, startLocal.mZ,
                                                     endLocal.mX << 6, endLocal.mZ << 6, &time) == FALSE) {
                                continue;
                            }
                            hitKind = WALL_HIT_CORNER_MIN_X_MAX_Z;
                        }
                    } else if (moveOctant == MOVE_DIR_NEG_X_POS_Z) {
                        s32 edgeZ = cellMinZ - ToSweepUnits(radius);
                        crossX = startLocal.mX + MUL_FIXED12_ROUNDED(xPerZ, edgeZ - startLocal.mZ);
                        s32 maxEdgeX = cellMaxX + ToSweepUnits(radius);
                        crossZ = startLocal.mZ + MUL_FIXED12_ROUNDED(zPerX, maxEdgeX - startLocal.mX);
                        if (crossZ > cellMinZ) {
                            if (crossZ < cellMaxZ) {
                                hitKind = WALL_HIT_EDGE_MAX_X;
                                if (sweepRadius > 0) {
                                    cellMaxX = maxEdgeX + 63;
                                } else if (sweepRadius < 0) {
                                    cellMaxX = maxEdgeX - 63;
                                }
                                edgePos = cellMaxX;
                                time = DivideFixed((maxEdgeX - startLocal.mX) << 6, move.mX);
                            } else {
                                if (ComputeCornerHitTime(cellMaxX, cellMaxZ, sweepRadius, startLocal.mX, startLocal.mZ,
                                                         endLocal.mX << 6, endLocal.mZ << 6, &time) == FALSE) {
                                    continue;
                                }
                                hitKind = WALL_HIT_CORNER_MAX_X_MAX_Z;
                            }
                        } else if (crossX < cellMaxX) {
                            if (crossX > cellMinX) {
                                hitKind = WALL_HIT_EDGE_MIN_Z;
                                if (-sweepRadius > 0) {
                                    edgePos = edgeZ + 63;
                                } else if (-sweepRadius < 0) {
                                    edgePos = edgeZ - 63;
                                } else {
                                    edgePos = cellMinZ;
                                }
                                time = DivideFixed((edgeZ - startLocal.mZ) << 6, moveZ);
                            } else {
                                if (ComputeCornerHitTime(cellMinX, cellMinZ, sweepRadius, startLocal.mX, startLocal.mZ,
                                                         endLocal.mX << 6, endLocal.mZ << 6, &time) == FALSE) {
                                    continue;
                                }
                                hitKind = WALL_HIT_CORNER_MIN_X_MIN_Z;
                            }
                        } else {
                            if (ComputeCornerHitTime(cellMaxX, cellMinZ, sweepRadius, startLocal.mX, startLocal.mZ,
                                                     endLocal.mX << 6, endLocal.mZ << 6, &time) == FALSE) {
                                continue;
                            }
                            hitKind = WALL_HIT_CORNER_MAX_X_MIN_Z;
                        }
                    } else if (moveOctant == MOVE_DIR_POS_X_POS_Z) {
                        s32 edgeZ = cellMinZ - ToSweepUnits(radius);
                        crossX = startLocal.mX + MUL_FIXED12_ROUNDED(xPerZ, edgeZ - startLocal.mZ);
                        s32 minEdgeX = cellMinX - ToSweepUnits(radius);
                        crossZ = startLocal.mZ + MUL_FIXED12_ROUNDED(zPerX, minEdgeX - startLocal.mX);
                        if (crossZ > cellMinZ) {
                            if (crossZ < cellMaxZ) {
                                hitKind = WALL_HIT_EDGE_MIN_X;
                                if (-sweepRadius > 0) {
                                    cellMinX = minEdgeX + 63;
                                } else if (-sweepRadius < 0) {
                                    cellMinX = minEdgeX - 63;
                                }
                                edgePos = cellMinX;
                                time = DivideFixed((minEdgeX - startLocal.mX) << 6, move.mX);
                            } else {
                                if (ComputeCornerHitTime(cellMinX, cellMaxZ, sweepRadius, startLocal.mX, startLocal.mZ,
                                                         endLocal.mX << 6, endLocal.mZ << 6, &time) == FALSE) {
                                    continue;
                                }
                                hitKind = WALL_HIT_CORNER_MIN_X_MAX_Z;
                            }
                        } else if (crossX > cellMinX) {
                            if (crossX < cellMaxX) {
                                hitKind = WALL_HIT_EDGE_MIN_Z;
                                if (-sweepRadius > 0) {
                                    edgePos = edgeZ + 63;
                                } else if (-sweepRadius < 0) {
                                    edgePos = edgeZ - 63;
                                } else {
                                    edgePos = cellMinZ;
                                }
                                time = DivideFixed((edgeZ - startLocal.mZ) << 6, moveZ);
                            } else {
                                if (ComputeCornerHitTime(cellMaxX, cellMinZ, sweepRadius, startLocal.mX, startLocal.mZ,
                                                         endLocal.mX << 6, endLocal.mZ << 6, &time) == FALSE) {
                                    continue;
                                }
                                hitKind = WALL_HIT_CORNER_MAX_X_MIN_Z;
                            }
                        } else {
                            if (ComputeCornerHitTime(cellMinX, cellMinZ, sweepRadius, startLocal.mX, startLocal.mZ,
                                                     endLocal.mX << 6, endLocal.mZ << 6, &time) == FALSE) {
                                continue;
                            }
                            hitKind = WALL_HIT_CORNER_MIN_X_MIN_Z;
                        }
                    }
                } else {
                    if ((GetCollisionBits(cellAttr) & CELL_EDGE_MIN_Z) != 0) {
                        continue;
                    }
                    if ((GetCollisionBits(cellAttr) & CELL_EDGE_MAX_Z) != 0) {
                        continue;
                    }
                    if ((GetCollisionBits(cellAttr) & CELL_EDGE_MIN_X) != 0) {
                        continue;
                    }
                    if ((GetCollisionBits(cellAttr) & CELL_EDGE_MAX_X) != 0) {
                        continue;
                    }
                }
                // The time is the share of the move; only the earliest hit within it is kept.
                if (time < 0) {
                    continue;
                }
                if (time > 0x40000) {
                    continue;
                }
                if (bestTime <= time) {
                    continue;
                }
                hitZ = edgePos;
                bestKind = hitKind;
                bestTime = time;
                hitCol = i;
                hitRow = j;
            }
        }
    }
    if (bestKind == WALL_HIT_NONE || bestTime > 0x40000) {
        if (pushSides == 0) {
            return FALSE;
        }
        Vec3 stopPos;
        stopPos.x = origin.x + ((endLocal.mX << 6) >> 6);
        stopPos.y = target->y;
        stopPos.z = origin.z + ((endLocal.mZ << 6) >> 6);
        probe.mContactPos = probe.mHitPos = probe.mReflectPos = stopPos;
        hitCol = stopPos.x >> 12;
        hitRow = stopPos.z >> 12;
        hitAttr = GetProbeCellAttr(probe, hitCol, hitRow);
        probe.mHitCollision.mCollision = hitAttr->mCollision;
        probe.mHitCollision.mTerrain = hitAttr->mTerrain;
        probe.mHit = TRUE;
    } else {
        if ((moveOctant == MOVE_DIR_NEG_X && bestKind == WALL_HIT_EDGE_MAX_X) ||
            (moveOctant == MOVE_DIR_POS_X && bestKind == WALL_HIT_EDGE_MIN_X)) {
            hitX = hitZ;
            hitZ = startLocal.mZ;
        } else if ((moveOctant == MOVE_DIR_NEG_Z && bestKind == WALL_HIT_EDGE_MAX_Z) ||
                   (moveOctant == MOVE_DIR_POS_Z && bestKind == WALL_HIT_EDGE_MIN_Z)) {
            hitX = startLocal.mX;
        } else if (bestKind == WALL_HIT_EDGE_MIN_X || bestKind == WALL_HIT_EDGE_MAX_X) {
            hitX = hitZ;
            hitZ = startLocal.mZ + ((MUL_FIXED12_ROUNDED(moveZ, bestTime) >> 6) & ~63);
        } else if (bestKind == WALL_HIT_EDGE_MAX_Z || bestKind == WALL_HIT_EDGE_MIN_Z) {
            hitX = startLocal.mX + ((MUL_FIXED12_ROUNDED(moveX, bestTime) >> 6) & ~63);
        } else {
            hitX = startLocal.mX + ((MUL_FIXED12_ROUNDED(moveX, bestTime) >> 6) & ~63);
            hitZ = startLocal.mZ + ((MUL_FIXED12_ROUNDED(moveZ, bestTime) >> 6) & ~63);
        }
        restX = (endLocal.mX << 6) - hitX;
        restZ = (endLocal.mZ << 6) - hitZ;
        // The rest of the move is mirrored off an edge; at a corner it is bent away from the corner point.
        if (bestKind == WALL_HIT_EDGE_MIN_X) {
            contactZ = hitZ;
            slideX = hitX - restX;
            slideZ = contactZ + restZ;
            contactX = hitCol << 18;
        } else if (bestKind == WALL_HIT_EDGE_MAX_X) {
            contactZ = hitZ;
            slideX = hitX - restX;
            slideZ = contactZ + restZ;
            contactX = (hitCol + 1) << 18;
        } else if (bestKind == WALL_HIT_EDGE_MAX_Z) {
            contactX = hitX;
            slideX = hitX + restX;
            slideZ = hitZ - restZ;
            contactZ = (hitRow + 1) << 18;
        } else if (bestKind == WALL_HIT_EDGE_MIN_Z) {
            contactX = hitX;
            slideX = hitX + restX;
            slideZ = hitZ - restZ;
            contactZ = hitRow << 18;
        } else {
            if (bestKind == WALL_HIT_CORNER_MIN_X_MIN_Z) {
                cornerCol = hitCol;
                cornerRow = hitRow;
            } else if (bestKind == WALL_HIT_CORNER_MIN_X_MAX_Z) {
                cornerCol = hitCol;
                cornerRow = hitRow + 1;
            } else if (bestKind == WALL_HIT_CORNER_MAX_X_MAX_Z) {
                cornerCol = hitCol + 1;
                cornerRow = hitRow + 1;
            } else if (bestKind == WALL_HIT_CORNER_MAX_X_MIN_Z) {
                cornerCol = hitCol + 1;
                cornerRow = hitRow;
            }
            contactX = cornerCol << 18;
            contactZ = cornerRow << 18;
            // Backs the hit up until the circle is clear of the corner.
            while (1) {
                gapX = hitX - contactX;
                gapZ = hitZ - contactZ;
                gapLength = FX_Sqrt(MUL_FIXED12_ROUNDED(gapX, gapX) + MUL_FIXED12_ROUNDED(gapZ, gapZ));
                if (gapLength > sweepRadius) {
                    break;
                }
                if (bestTime == 0) {
                    break;
                }
                bestTime -= 256;
                if (bestTime < 0) {
                    bestTime = 0;
                }
                hitX = startLocal.mX + ((MUL_FIXED12_ROUNDED(moveX, bestTime) >> 6) & ~63);
                hitZ = startLocal.mZ + ((MUL_FIXED12_ROUNDED(moveZ, bestTime) >> 6) & ~63);
            }
            normalX = DivideFixed(gapX << 6, gapLength);
            normalZ = DivideFixed(gapZ << 6, gapLength);
            alongX = MUL_FIXED12_ROUNDED(restX, normalX) >> 6;
            alongZ = MUL_FIXED12_ROUNDED(restZ, normalZ) >> 6;
            alongLength = FX_Sqrt(MUL_FIXED12_ROUNDED(alongX, alongX) + MUL_FIXED12_ROUNDED(alongZ, alongZ));
            if (alongLength < 64) {
                slideX = hitX + restX;
                slideZ = hitZ + restZ;
            } else {
                pushLength = alongLength << 1;
                slideX = hitX + restX + (MUL_FIXED12_ROUNDED(normalX, pushLength) >> 6);
                slideZ = hitZ + restZ + (MUL_FIXED12_ROUNDED(normalZ, pushLength) >> 6);
            }
        }
        probe.mContactPos.x = origin.x + (contactX >> 6);
        probe.mContactPos.y = start->y;
        probe.mContactPos.z = origin.z + (contactZ >> 6);
        probe.mHitPos.x = origin.x + (hitX >> 6);
        probe.mHitPos.y = start->y;
        probe.mHitPos.z = origin.z + (hitZ >> 6);
        probe.mReflectPos.x = origin.x + (slideX >> 6);
        probe.mReflectPos.y = start->y;
        probe.mReflectPos.z = origin.z + (slideZ >> 6);
        hitAttr = GetProbeCellAttr(probe, hitCol, hitRow);
        probe.mHitCollision.mCollision = hitAttr->mCollision;
        probe.mHitCollision.mTerrain = hitAttr->mTerrain;
        probe.mHit = TRUE;
    }
    return TRUE;
}
