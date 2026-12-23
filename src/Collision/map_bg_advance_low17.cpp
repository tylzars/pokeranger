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

static inline s32 ComputeAbs(s32 x) {
    return x < 0 ? -x : x;
}

static inline s32 GetBgCellTiles(const MapBgParams *info) {
    return info->mCellTiles;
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

#pragma define_section ITCM_DATA ".text"                                                                               \
                                 ".bss" abs32 RWX
#pragma section ITCM_DATA begin
#pragma explicit_zero_data on

Matrix2x2 gBg2Matrix = {0, 0, 0, 0};
Matrix2x2 gBg3Matrix = {0, 0, 0, 0};

#pragma section ITCM_DATA end

#pragma explicit_zero_data off
