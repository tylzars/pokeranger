#include "Collision/wall_moves_and_map_bg.h"
#include "Map/map_bg.h"
#include "Graphics/bg_handle_set_and_activate.h"
#include "Graphics/call_queue.h"
#include "Map/map_bg_anim.h"
#include "Memory/region_block_offset.h"
#include "Collision/probe_map_and_free_tests.h"
#include "Character/character_mgr.h"
#include "Map/map_base_and_mgr_parts.h"
#include "Collision/map_collision.h"
#include "Collision/wall_push_sides.h"
#include "Player/player_movement.h"
#include "Math/vector_arithmetic.h"
#include "Collision/map_collision.h"
#include "Memory/startup_memory_and_devices.h"
#include "identity_and_scale_matrices.h"
#include "fixed_divide_and_square_root.h"
#include "fixed_vector_operations.h"
#include "registers.h"

#pragma thumb off

static inline s32 ComputeAbs(s32 x) {
    return x < 0 ? -x : x;
}

static inline s32 GetBgCellTiles(const MapBgParams *info) {
    return info->mCellTiles;
}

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

static inline BOOL IsBgAnimAbsentOrHeld(BgAnimCommand *command) {
    s32 idle = TRUE;
    if (command != NULL) {
        if (command->mOpcode != 2) {
            idle = FALSE;
        }
    }
    return idle;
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

// Steps the animations of a map background and marks its palette or screen map for upload when they change.
extern "C" void AdvanceMapBgAnims(MapBg *mapBg) {
    s32 i;
    u32 changed;
    if (mapBg->mCharsBlock != NULL) {
        for (i = 0; i < MAP_BG_ANIM_COUNT; i++) {
            BgAnimSlotSetup setup;
            // Animations read one set of the graphics and write the other; a flag picks which is which.
            if (mapBg->mParams.mAnimsWriteCopies != 0) {
                setup.mSourcePalette = mapBg->mParams.mPalette;
                setup.mSourceScreenMap = mapBg->mParams.mScreenMap;
                setup.mSourceChars = mapBg->mParams.mChars;
                setup.mBounds = mapBg->mAnimBounds;
                setup.mDest.mPalette = mapBg->mPaletteCopy;
                setup.mDest.mScreenMap = mapBg->mScreenMapCopy;
                setup.mDest.mChars = mapBg->mCharsCopy;
                setup.mDest.mMapWidth = mapBg->mParams.mMapWidth;
                setup.mDest.mTileBytes = mapBg->mParams.mTileBytes;
            } else {
                setup.mSourcePalette = mapBg->mPaletteCopy;
                setup.mSourceScreenMap = mapBg->mScreenMapCopy;
                setup.mSourceChars = mapBg->mCharsCopy;
                setup.mBounds = mapBg->mAnimBounds;
                setup.mDest.mPalette = (u16 *) mapBg->mParams.mPalette;
                setup.mDest.mScreenMap = mapBg->mParams.mScreenMap;
                setup.mDest.mChars = mapBg->mParams.mChars;
                setup.mDest.mMapWidth = mapBg->mParams.mMapWidth;
                setup.mDest.mTileBytes = mapBg->mParams.mTileBytes;
            }
            mapBg->mAnims[i].mSourcePalette = setup.mSourcePalette;
            mapBg->mAnims[i].mSourceScreenMap = setup.mSourceScreenMap;
            mapBg->mAnims[i].mSourceChars = setup.mSourceChars;
            *(BgAnimBoundsData *) &mapBg->mAnims[i].mBounds = setup.mBoundsData;
            mapBg->mAnims[i].mDest = setup.mDest;
            if (!IsBgAnimAbsentOrHeld(mapBg->mAnims[i].mCommand)) {
                changed = AdvanceBgAnim(&mapBg->mAnims[(u32) i], mapBg->mBgNumber, GetBlockOffset(mapBg->mCharsBlock));
                if (changed & BG_ANIM_PALETTE_CHANGED) {
                    BuildMapBgPalette(mapBg);
                    mapBg->mPaletteUploadPending = TRUE;
                }
                if (changed & BG_ANIM_MAP_CHANGED) {
                    mapBg->mScreenMapUploadPending = TRUE;
                }
            }
        }
    }
}

// Follows the scroll position of a map background: queues the uploads that are due and places the layer.
extern "C" void AdvanceMapBgScroll(MapBg *mapBg) {
    s32 scrollX;
    s32 scrollY;
    if ((mapBg->mIsRegistered != 0) ? mapBg->mIsSetUp : 0) {
        DispCntBgWord dispCnt;
        volatile DispCntBgWord dispCntRead;
        dispCntRead.mRaw = reg_GX_DISPCNT;
        dispCnt.mRaw = dispCntRead.mRaw;
        if (mapBg->mBgNumber == 2) {
            u32 layers = dispCnt.mBits.mVisibleLayers;
            if ((layers & 4) == 0) {
                gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_VISIBLE_PLANES, layers | 4);
            }
        }
    }
    scrollX = mapBg->mScrollX;
    scrollY = mapBg->mScrollY;
    if (scrollX < 0 || scrollY < 0 || scrollX >= (mapBg->mParams.mMapWidth << 3) ||
        scrollY >= (mapBg->mParams.mMapHeight << 3)) {
        return;
    }
    if (IsMapBgFullUploadPending(mapBg)) {
        if (mapBg->mIsActivated == 0) {
            ActivateBgHandle(*mapBg);
            mapBg->mIsActivated = TRUE;
        }
        if ((mapBg->mIsRegistered != 0) ? mapBg->mIsSetUp : 0) {
            s32 loaded = TRUE;
            if (QueueMapBgScreenMap(mapBg, scrollX, scrollY) == FALSE) {
                loaded = FALSE;
            }
            if (QueueMapBgChars(mapBg) == FALSE) {
                loaded = FALSE;
            }
            if (QueueMapBgPalette(mapBg) == FALSE) {
                loaded = FALSE;
            }
            if (loaded != 0) {
                ClearMapBgFullUploadPending(mapBg);
            }
        }
    } else {
        if (IsMapBgPaletteUploadPending(mapBg)) {
            QueueMapBgPalette(mapBg);
            ClearMapBgPaletteUploadPending(mapBg);
        }
        mapBg->mWindowOffsetX = scrollX - mapBg->mLoadedScrollX;
        mapBg->mWindowOffsetY = scrollY - mapBg->mLoadedScrollY;
        // A new window of the map is loaded when the screen map is marked for upload or the view has moved too far.
        if (mapBg->mParams.mIsBlank != 0 || GetBgCellTiles(&mapBg->mParams) == 0) {
            if (mapBg->mScreenMapUploadPending != 0 ||
                ComputeAbs(mapBg->mWindowOffsetX) > (mapBg->mVramMapWidth << 2) - 128 ||
                ComputeAbs(mapBg->mWindowOffsetY) > (mapBg->mVramMapHeight << 2) - 96) {
                QueueMapBgScreenMap(mapBg, scrollX, scrollY);
            }
        } else if (GetBgCellTiles(&mapBg->mParams) > 0) {
            if (mapBg->mScreenMapUploadPending != 0 ||
                ComputeAbs(mapBg->mWindowOffsetX) >
                    ((mapBg->mWindowCellWidth * mapBg->mParams.mCellTiles) << 2) - 128 ||
                ComputeAbs(mapBg->mWindowOffsetY) >
                    ((mapBg->mWindowCellHeight * mapBg->mParams.mCellTiles) << 2) - 96) {
                QueueMapBgScreenMap(mapBg, scrollX, scrollY);
                QueueMapBgChars(mapBg);
            }
        }
    }
    if (mapBg->mParams.mIsBlank != 0) {
        scrollX = 128;
        scrollY = 96;
    } else if (mapBg->mParams.mCellTiles == 0) {
        scrollX = mapBg->mWindowOffsetX + (mapBg->mVramMapWidth << 2);
        scrollY = mapBg->mWindowOffsetY + (mapBg->mVramMapHeight << 2);
    } else {
        s32 cellTiles = GetBgCellTiles(&mapBg->mParams);
        scrollX = mapBg->mWindowOffsetX + ((mapBg->mWindowCellWidth * cellTiles) << 2);
        scrollY = mapBg->mWindowOffsetY + ((mapBg->mWindowCellHeight * cellTiles) << 2);
    }
    // Only BG2 and BG3, the affine layers, are placed here, together with their scale.
    if (mapBg->mBgNumber == 2) {
        SetScaleMatrix2x2(gBg2Matrix.mUnk_00, mapBg->mScale, mapBg->mScale);
        gCallQueue->QueueCallFiveArgs(QUEUED_CALL_SET_MAIN_BG2_AFFINE, &gBg2Matrix, scrollX, scrollY, scrollX - 128,
                                      scrollY - 96);
        BgAffineMgr *bgStates = gBgAffineMgr;
        bgStates->mNextMatrices.mMatrices[2] = gBg2Matrix;
        bgStates->mNextScrollX.mValues[2] = scrollX;
        bgStates->mNextScrollY.mValues[2] = scrollY;
        gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG2_PRIORITY, mapBg->mParams.mPriority);
    } else if (mapBg->mBgNumber == 3) {
        SetScaleMatrix2x2(gBg3Matrix.mUnk_00, mapBg->mScale, mapBg->mScale);
        gCallQueue->QueueCallFiveArgs(QUEUED_CALL_SET_MAIN_BG3_AFFINE, &gBg3Matrix, scrollX, scrollY, scrollX - 128,
                                      scrollY - 96);
        BgAffineMgr *bgStates = gBgAffineMgr;
        bgStates->mNextMatrices.mMatrices[3] = gBg3Matrix;
        bgStates->mNextScrollX.mValues[3] = scrollX;
        bgStates->mNextScrollY.mValues[3] = scrollY;
        gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG3_PRIORITY, mapBg->mParams.mPriority);
    }
}

#pragma explicit_zero_data on
#pragma define_section ITCM_DATA ".text"                                                                               \
                                 ".bss" abs32 RWX
#pragma section ITCM_DATA begin

Matrix2x2 gBg2Matrix = {0, 0, 0, 0};
Matrix2x2 gBg3Matrix = {0, 0, 0, 0};

#pragma section ITCM_DATA end
#pragma explicit_zero_data off
