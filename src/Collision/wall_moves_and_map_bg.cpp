#include "Collision/wall_moves_and_map_bg.h"
#include "Map/map_bg.h"
#include "Graphics/bg_handle.h"
#include "Graphics/call_queue.h"
#include "Memory/region_allocator.h"
#include "Collision/map_collision.h"
#include "Character/character_mgr.h"
#include "Map/map.h"
#include "Collision/wall_push_sides.h"
#include "Player/player.h"
#include "Math/vector_arithmetic.h"
#include "Memory/startup_memory_and_devices.h"
#include "identity_and_scale_matrices.h"
#include "fixed_divide_and_square_root.h"
#include "fixed_vector_operations.h"
#include "registers.h"

#pragma thumb off

extern "C" HitNormal GetHitNormal(MapColl &probe) {
    Vec3 normal;
    s32 length;
    s32 scale;
    VEC_Subtract(&probe.mHitPos, &probe.mContactPos, &normal);
    length = VEC_Mag(&normal);
    if (length == 0) {
        normal.x = normal.y = normal.z = 0;
    } else {
        scale = FX_DivS32(0x1000000, length);
        normal.x = MUL_FIXED12_ROUNDED(normal.x, scale);
        normal.y = MUL_FIXED12_ROUNDED(normal.y, scale);
        normal.z = MUL_FIXED12_ROUNDED(normal.z, scale);
    }
    return (HitNormal &) normal;
}

struct BgAnimBoundsData {
    s16 mValues[10];
};

struct BgAnimSlotSetup {
    /* 00 */ const void *mSourcePalette;
    /* 04 */ const u16 *mSourceScreenMap;
    /* 08 */ u8 *mSourceChars;
    union {
        /* 0c */ BgAnimBounds mBounds;
        /* 0c */ BgAnimBoundsData mBoundsData;
    };
    /* 20 */ BgAnimDest mDest;
};

static inline Map *FindProbeMapContaining(MapMgr *mapMgr, Vec3 *point) {
    for (s32 i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] != NULL && mapMgr->mMaps[i]->ContainsPoint(point) != FALSE) {
            return mapMgr->mMaps[i];
        }
    }
    return NULL;
}

static inline Vec3 GetProbeMapOrigin(Map *map) {
    return map->mOrigin;
}

// Tells whether a circle can stand at the position: an open cell of the map with no wall inside the radius.
extern "C" BOOL IsProbeFreeAt(MapColl &probe, Vec3 *position, s32 radius) {
    s32 localPos[2];
    s32 cell[2];
    Map *map = probe.mMap;
    if (map == NULL) {
        probe.mMap = FindProbeMapContaining(gMapMgr, position);
        map = probe.mMap;
    }
    if (map == NULL) {
        return FALSE;
    }
    Vec3 origin = GetProbeMapOrigin(map);
    s32 bounds[4];
    localPos[0] = position->x - origin.x;
    localPos[1] = position->z - origin.z;
    s32 minX = localPos[0];
    s32 minZ = localPos[1];
    s32 maxX = localPos[0];
    s32 maxZ = localPos[1];
    // The box of cells to test reaches a little past the radius.
    s32 margin = radius + 0x800;
    minX -= margin;
    minZ -= margin;
    maxX += margin;
    maxZ += margin;
    bounds[0] = minX >> 12;
    bounds[1] = minZ >> 12;
    bounds[2] = maxX >> 12;
    bounds[3] = maxZ >> 12;
    cell[0] = localPos[0] >> 12;
    cell[1] = localPos[1] >> 12;
    s32 outside = FALSE;
    MapCollHeader *header = map->mCollHeader;
    if (header != NULL) {
        if (cell[0] < 0) {
            cell[0] = 0;
            outside = TRUE;
        } else if (cell[0] > header->mWidth - 1) {
            cell[0] = header->mWidth - 1;
            outside = TRUE;
        }
        if (cell[1] < 0) {
            cell[1] = 0;
            outside = TRUE;
        } else if (cell[1] > header->mHeight - 1) {
            cell[1] = header->mHeight - 1;
            outside = TRUE;
        }
    }
    if (outside != 0) {
        return FALSE;
    }
    MapCellAttr attr = GetMaskedCellAttr(probe, cell[0], cell[1]);
    if (attr.mCollision != 0 || attr.mTerrain != 0) {
        return FALSE;
    }
    if (radius > 0) {
        if (GetWallOverlapSides(probe, localPos, bounds, cell, radius) != 0) {
            return FALSE;
        }
    }
    return TRUE;
}

// Like MoveAndSlideAlongWalls, but a head-on hit steers diagonally ahead when a cell there is free.
extern "C" BOOL MoveAndSidestepAtWalls(MapColl &probe, Vec3 *start, Vec3 *target, Vec3 *result) {
    Vec3 from = *start;
    Vec3 wanted;
    Vec3 normal;
    Vec3 slide;
    Vec3 cross;
    Vec3 move;
    s32 height;
    s32 tries;
    BOOL hit;
    s32 length;
    s32 crossLength;
    s32 sidestepped;
    s32 reverse;
    wanted = *target;
    height = wanted.y;
    hit = FALSE;
    if (SetProbeCurrentMap(probe) != FALSE) {
        sidestepped = hit;
        reverse = -0x1000;
        tries = sidestepped;
        while (SweepProbeAgainstWalls(probe, &from, &wanted) != FALSE) {
            hit = TRUE;
            if (tries > 20) {
                Vec3 startCopy;
                startCopy = *start;
                CopyVec(&wanted, &startCopy);
                break;
            }
            if (sidestepped != 0) {
                Vec3 hitCopy;
                Vec3 hitPos = probe.mHitPos;
                hitCopy = hitPos;
                CopyVec(&wanted, &hitCopy);
                break;
            }
            Vec3 nextFrom = probe.mHitPos;
            from = nextFrom;
            HitNormal hitNormal = GetHitNormal(probe);
            normal = hitNormal;
            Vec3 slidePos = probe.mReflectPos;
            slide = slidePos;
            Vec3 fromCopy;
            fromCopy = from;
            SubtractFromVec(&slide, fromCopy);
            length = VEC_Mag(&slide);
            if (length == 0) {
                Vec3 stopPos;
                stopPos = from;
                CopyVec(&wanted, &stopPos);
                break;
            }
            NormalizeVec(&slide);
            Vec3 normalCopy;
            normalCopy = normal;
            VEC_CrossProduct(&normalCopy, &slide, &normalCopy);
            cross = normalCopy;
            crossLength = VEC_Mag(&cross);
            if (crossLength == 0) {
                ScaleVec(&slide, reverse);
                if (FindSidestepDirection(probe, &from, &slide, &slide) != FALSE) {
                    Vec3 sidePos;
                    Vec3 sideBase;
                    Vec3 sideStep;
                    Vec3 sideDir;
                    sideDir = slide;
                    sideStep = *ScaleVec(&sideDir, length);
                    sideBase = from;
                    sidePos = *AddToVec(&sideBase, sideStep);
                    CopyVec(&wanted, &sidePos);
                } else {
                    Vec3 fromStop;
                    fromStop = from;
                    CopyVec(&wanted, &fromStop);
                    break;
                }
            } else {
                Vec3 slideDir;
                Vec3 slideCross;
                Vec3 slideEnd;
                Vec3 slideBase;
                Vec3 slideStep;
                Vec3 slideUnit;
                NormalizeVec(&cross);
                slideCross = cross;
                VEC_CrossProduct(&slideCross, &normal, &slideCross);
                slideDir = slideCross;
                CopyVec(&slide, &slideDir);
                NormalizeVec(&slide);
                slideUnit = slide;
                slideStep = *ScaleVec(&slideUnit, length);
                slideBase = from;
                slideEnd = *AddToVec(&slideBase, slideStep);
                CopyVec(&wanted, &slideEnd);
                sidestepped = TRUE;
            }
            tries++;
        }
        NopMapCollProbe(probe);
    }
    wanted.y = height;
    *result = wanted;
    return hit;
}

// Sweeps from start to target; after a wall hit the move slides once along the wall. TRUE if a wall was hit.
extern "C" BOOL MoveAndSlideAlongWalls(MapColl &probe, Vec3 *start, Vec3 *target, Vec3 *result) {
    Vec3 from = *start;
    Vec3 wanted;
    Vec3 normal;
    Vec3 slide;
    Vec3 cross;
    Vec3 move;
    s32 height;
    s32 tries;
    BOOL hit;
    s32 length;
    s32 along;
    s32 slid;
    wanted = *target;
    height = wanted.y;
    hit = FALSE;
    if (SetProbeCurrentMap(probe) != FALSE) {
        slid = FALSE;
        tries = 0;
        while (SweepProbeAgainstWalls(probe, &from, &wanted) != FALSE) {
            hit = TRUE;
            if (tries > 20) {
                Vec3 startCopy;
                startCopy = *start;
                CopyVec(&wanted, &startCopy);
                break;
            }
            if (slid != 0) {
                Vec3 hitCopy;
                Vec3 hitPos = probe.mHitPos;
                hitCopy = hitPos;
                CopyVec(&wanted, &hitCopy);
                break;
            }
            Vec3 nextFrom = probe.mHitPos;
            from = nextFrom;
            HitNormal hitNormal = GetHitNormal(probe);
            normal = hitNormal;
            Vec3 slidePos = probe.mReflectPos;
            slide = slidePos;
            Vec3 fromCopy;
            fromCopy = from;
            SubtractFromVec(&slide, fromCopy);
            length = VEC_Mag(&slide);
            if (length == 0) {
                Vec3 stopPos;
                stopPos = from;
                CopyVec(&wanted, &stopPos);
                break;
            }
            NormalizeVec(&slide);
            Vec3 normalCopy;
            normalCopy = normal;
            VEC_CrossProduct(&normalCopy, &slide, &normalCopy);
            cross = normalCopy;
            along = VEC_Mag(&cross);
            // No direction along the wall is left when the hit is head on.
            if (along == 0) {
                Vec3 headOnStop;
                headOnStop = from;
                CopyVec(&wanted, &headOnStop);
                break;
            }
            Vec3 wantedCopy;
            Vec3 fromBase;
            Vec3 alongCross;
            Vec3 crossCopy;
            Vec3 slideEnd;
            Vec3 slideBase;
            Vec3 slideStep;
            Vec3 slideUnit;
            fromBase = from;
            wantedCopy = wanted;
            move = *SubtractFromVec(&wantedCopy, fromBase);
            NormalizeVec(&cross);
            crossCopy = cross;
            VEC_CrossProduct(&crossCopy, &normal, &crossCopy);
            alongCross = crossCopy;
            CopyVec(&slide, &alongCross);
            NormalizeVec(&slide);
            along = VEC_DotProduct(&move, &slide);
            slideUnit = slide;
            slideStep = *ScaleVec(&slideUnit, along);
            slideBase = from;
            slideEnd = *AddToVec(&slideBase, slideStep);
            CopyVec(&wanted, &slideEnd);
            slid = TRUE;
            tries++;
        }
        NopMapCollProbe(probe);
    }
    wanted.y = height;
    *result = wanted;
    return hit;
}
