#include "Collision/cell_terrain.h"
#include "Character/character_destructors.h"
#include "Yakumono/yakumono_setup.h"
#include "Pokemon/segment_trail_extend_old.h"
#include "Pokemon/segment_chain.h"
#include "Pokemon/segment_chain_destruct.h"
#include "Map/map.h"
#include "Sprite/billboard_pool_free.h"
#include "Yakumono/yakumono.h"
#include "Yakumono/yakumono_reactions.h"
#include "Script/script_threads.h"
#include "Yakumono/map_object_records.h"
#include "Yakumono/yakumono_commands.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Character/outline_and_character_defaults.h"
#include "Player/player_states_and_movement.h"
#include "Player/player_state_update.h"
#include "Map/map_special.h"
#include "Map/spawn_slot_setup_and_spawns.h"
#include "Yakumono/yakumono_state_update.h"
#include "Character/character_forward_declaration_and_defaults.h"
#include "Graphics/shadow_settings.h"
#include "Sprite/billboard_get_texture.h"
#include "Sprite/billboard_set_color.h"
#include "Sprite/billboard_desc_texture.h"
#include "Character/turning_and_obj_desc_load.h"
#include "Sound/fgm_handle_class.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Graphics/color_fade_class.h"
#include "Input/tp_target_and_mgr_classes.h"
#include "Yakumono/yakumono_totals_clear.h"
#include "Math/random_below.h"
#include "Math/vector_arithmetic.h"
#include "Yakumono/yakumono_spawns_and_extras.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Pokemon/segment_trail_points.h"
#include "Yakumono/yakumono_csv.h"
#include "Menu/menu_screens.h"
#include "Map/spawn_slot.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Character/direction_anim_index.h"

#pragma thumb off

static char gYakumonoStandObjDescName[] = "standObjDesc";
static char gYakumonoShakeObjDescName[] = "shakeObjDesc";
static char gYakumonoCut2ObjDescName[] = "cut2ObjDesc";
static char gYakumonoPushObjDescName[] = "pushObjDesc";
static char gYakumonoAliveObjDescName[] = "aliveObjDesc";
static char gYakumonoCut1ObjDescName[] = "cut1ObjDesc";
static char gYakumonoActionObjDescName[] = "actionObjDesc";
static char gYakumonoBreakObjDescName[] = "breakObjDesc";
static char gYakumonoAttack1ObjDescName[] = "attack1ObjDesc";
static char gYakumonoSleepObjDescName[] = "sleepObjDesc";
static char gYakumonoHoverObjDescName[] = "hoverObjDesc";
static char gYakumonoBoroObjDescName[] = "boroObjDesc";
static char gYakumonoPukaObjDescName[] = "pukaObjDesc";
static char gYakumonoDislikeObjDescName[] = "dislikeObjDesc";
static char gYakumonoAction2ObjDescName[] = "action2ObjDesc";
static char gYakumonoAction3ObjDescName[] = "action3ObjDesc";
static char gYakumonoAbilityObjDescName[] = "abilityObjDesc";
static const ObjDescName gYakumonoObjDescNames[19] = {
    {0, gYakumonoStandObjDescName},    {1, gYakumonoShakeObjDescName},    {2, gYakumonoCut1ObjDescName},
    {3, gYakumonoCut2ObjDescName},     {4, gYakumonoAliveObjDescName},    {5, gYakumonoPushObjDescName},
    {6, gYakumonoBreakObjDescName},    {7, gYakumonoActionObjDescName},   {8, gYakumonoActionObjDescName},
    {9, gYakumonoHoverObjDescName},    {10, gYakumonoAttack1ObjDescName}, {11, gYakumonoBoroObjDescName},
    {12, gYakumonoPukaObjDescName},    {13, gYakumonoSleepObjDescName},   {14, gYakumonoDislikeObjDescName},
    {15, gYakumonoAction2ObjDescName}, {16, gYakumonoAction2ObjDescName}, {17, gYakumonoAction3ObjDescName},
    {18, gYakumonoAction3ObjDescName},
};
char *gCharacterObjDescNames[8] = {gYakumonoStandObjDescName,   "stand_abilityObjDesc", gYakumonoAbilityObjDescName,
                                   gYakumonoAbilityObjDescName, "ability_standObjDesc", "stand_hoverObjDesc",
                                   gYakumonoHoverObjDescName,   "hover_standObjDesc"};

MapObjectSpawnView *FindMapObjectSpawn(Map *map, s32 spawnId) {
    if (map != NULL && map->mSpawnMgr != NULL) {
        return (MapObjectSpawnView *) GetObjectSpawn(map->mSpawnMgr, spawnId);
    }
    return NULL;
}

BOOL IsMapSpawnYakumono(Map *map, s32 spawnId) {
    if (spawnId != -1 && map->mSpawnMgr != NULL) {
        return IsYakumonoSpawn(map->mSpawnMgr, spawnId);
    }
    return FALSE;
}

inline Shadow::Shadow(s32 size) {
    InitShadow(this, size);
}

inline YakumonoCommandRunner::YakumonoCommandRunner() {
    ResetYakumonoCommands(this);
}

static inline YakumonoListEntry *GetYakumonoListEntry(YakumonoCsv *csv, EnumInt index) {
    return csv->mYakumonoList[index].mEntry;
}

static inline YakumonoRow *GetYakumonoRow(YakumonoCsv *csv, EnumInt index) {
    return &csv->mYakumono[index];
}

// Builds a map object from its tables: pictures, size, collision, touch shape, commands and first action.
Yakumono::Yakumono(MapObjectSpawnParams *spawnParams, Map *map)
    : Character(map), mListHead(0), mPrev(0), mNext(0), mShadow(0), mHitEnabled(0), mTriggeredByPlayer(0),
      mSpawnsChosen(0), mAutoReactTimerDisabled(0), mSegmentChain(0), mActionId(0), mHelpDoneScriptId(0),
      mHitTypeBits(0), mState(YAKUMONO_STATE_REST), mAutoReactTimer(0), mReaction(0), mShakeX(0), mShakeZ(0),
      mSecondBillboard(0), mScatterFrames(0), mCellOverrides(0), mAbilityPokemonId(0) {
    mYakumonoId = spawnParams->mObjectId;
    mSpawnMapId = spawnParams->mSpawnMapId;
    mSpawnId = spawnParams->mSpawnId;
    for (int i = 0; i < 3; i++) {
        mScatterBillboards[i] = 0;
    }
    if (map != NULL) {
        Yakumono **head = &map->mYakumonoList.mHead;
        mNext = *head;
        if (mNext != NULL) {
            mNext->mPrev = this;
        }
        mPrev = NULL;
        mListHead = head;
        *head = this;
    }
    // What is already on record for this spot wins over the id asked for.
    mObjectData = FindMapObjectData(gMapObjectRecords, mSpawnMapId, mSpawnId);
    if (mObjectData != NULL) {
        if (mYakumonoId != mObjectData->mYakumonoId) {
            mYakumonoId = mObjectData->mYakumonoId;
        }
    } else {
        mObjectData = FindOrAddMapObjectData(gMapObjectRecords, mSpawnMapId, mSpawnId);
        if (mObjectData != NULL) {
            mObjectData->mYakumonoId = mYakumonoId;
            mObjectData->mYakumonoStatus = 0;
        }
    }
    mListEntry = GetYakumonoListEntry(gYakumonoCsv, (EnumInt) mYakumonoId);
    if (mListEntry != NULL && mListEntry->mYakumonoIndex != 0) {
        mYakumonoData = &gYakumonoCsv->mYakumono[mListEntry->mYakumonoIndex];
    } else {
        mYakumonoData = NULL;
    }
    if (mYakumonoData != NULL && mYakumonoData->mDrawDesc != NULL) {
        mDrawDesc = mYakumonoData->mDrawDesc;
    } else if (mListEntry != NULL) {
        mDrawDesc = mListEntry->mDrawDesc;
    } else {
        mDrawDesc = NULL;
    }
    if (mDrawDesc != NULL && mDrawDesc->mUsesLargePalette != 0) {
        GetBillboardTexture(*this)->mFlags |= TEXTURE_VRAM_LARGE_PALETTE;
    }
    YakumonoListEntry *listEntry = gYakumonoCsv->mYakumonoList[mYakumonoId].mEntry;
    const char *fileName;
    if (listEntry == NULL) {
        fileName = NULL;
    } else {
        YakumonoDrawDesc *drawDesc = GetYakumonoRow(gYakumonoCsv, (EnumInt) listEntry->mYakumonoIndex)->mDrawDesc;
        fileName = drawDesc != NULL ? drawDesc->mFileName : 0;
        if (fileName == NULL) {
            drawDesc = listEntry->mDrawDesc;
            fileName = drawDesc != NULL ? drawDesc->mFileName : 0;
        }
    }
    if (fileName != NULL) {
        // The signboard pictures stand in when the file of the object gives none.
        if (LoadObjDescEntries((CachedDataFileRef *) &mDataFileRef, fileName, gYakumonoObjDescNames, 19,
                               GetObjDescs()) == FALSE) {
            LoadObjDescEntries((CachedDataFileRef *) &mDataFileRef, "kanban.dat", gYakumonoObjDescNames, 19,
                               GetObjDescs());
        }
        ObjDescEntry **objDescs = GetObjDescs();
        AllocBillboardDescTexture(this, objDescs, 19, 1);
    } else {
        for (int i = 0; i < 19; i++) {
            mObjDescs[i] = 0;
        }
    }
    SetBillboardColor(*this, 0x7fff);
    if (mDrawDesc != NULL) {
        if (mDrawDesc->mAlpha != 31) {
            mAlpha = mDrawDesc->mAlpha;
        }
    }
    mPaletteRow = mYakumonoData != NULL ? mYakumonoData->mPaletteRow : mListEntry != NULL ? mListEntry->mPaletteRow : 0;
    if (mDrawDesc != NULL) {
        if (mDrawDesc->mDrawsPartsInOrder != 0) {
            mDrawFlags = mDrawFlags & ~BILLBOARD_FLAG_REVERSE_PARTS;
        }
    }
    s32 scaleFactor;
    if (mDrawDesc != NULL && mDrawDesc->mScalePercent != 100) {
        scaleFactor = (mDrawDesc->mScalePercent << 12) / 100;
    } else {
        scaleFactor = 0x1000;
    }
    Vec3 scale;
    SetVec(&scale, scaleFactor << 4, scaleFactor << 4, 0x1000);
    mScale.x = scale.x;
    mScale.y = scale.y;
    Billboard::mScale.z = scale.z;
    Vec3 position = spawnParams->mPosition;
    SetPosition(&position);
    mPrevPos.x = position.x;
    mPrevPos.y = position.y;
    mPrevPos.z = position.z;
    if (mDrawDesc != NULL) {
        if (mDrawDesc->mAngleDegrees != 0) {
            mAngle = -((mDrawDesc->mAngleDegrees << 16) / 360);
        }
    }
    SetHeading(RADIANS_HALF_TURN);
    mTurnPerFrame = RADIANS_FULL_TURN;
    InitYakumonoSegmentChain(this);
    mCharacterFlags = mCharacterFlags | CHARACTER_FLAG_IN_PLAY;
    CollCommon::mFlags &= ~COLLISION_FLAG_ENABLED;
    mHitEnabled = 0;
    if (mListEntry != NULL && mListEntry->mBodyRadius != 0) {
        mBodyRadiusScale = 0x1000;
        mBodyRadius = mListEntry->mBodyRadius << 9;
        if (mListEntry->mCollisionEnabled != 0) {
            CollCommon::mTargetMask = 1;
            CollCommon::mFlags |= COLLISION_FLAG_ENABLED;
        }
        u32 *hitType = mListEntry->mHitTypes;
        if (hitType != NULL) {
            for (; *hitType != 0; hitType++) {
                mHitTypeBits = mHitTypeBits | *hitType;
            }
            if (mHitTypeBits != 0) {
                mHitEnabled = 1;
            }
        }
    }
    if (IsInitSelfSpawning(this)) {
        mAutoReactTimer = RandomBelow(&gMapMgr->mRandom, 300) + 300;
    }
    if (mListEntry != NULL) {
        if (mListEntry->mYakumonoIndex == 0 && mListEntry->mInitCommands != NULL) {
            TryStartYakumonoCommands(this, 0, mListEntry->mInitCommands);
        } else if (mYakumonoData != NULL && mYakumonoData->mStartCommands != NULL) {
            TryStartYakumonoCommands(this, 0, mYakumonoData->mStartCommands);
        }
    }
    mFacingMode = FACING_MODE_NONE;
    if (mYakumonoData != NULL) {
        SetYakumonoAction(this, mYakumonoData->mActionId);
    } else if (mListEntry != NULL) {
        SetYakumonoAction(this, mListEntry->mRestActionId);
    }
    TPTargetCharacter &base = *this;
    base.SetTouchOwner(this);
    TPTarget::mTouchPriority = 4;
    if (mDrawDesc != NULL) {
        switch (mDrawDesc->mTouchShape) {
            case YAKUMONO_TOUCH_NONE:
            default:
                SetTouchListed(*this, FALSE);
                TPTarget::mTouchFlags = TPTarget::mTouchFlags & ~TOUCH_TARGET_FLAG_TOUCHABLE;
                break;
            case YAKUMONO_TOUCH_CIRCLE: {
                SetTouchListed(*this, TRUE);
                TPTarget::mTouchFlags = TPTarget::mTouchFlags | TOUCH_TARGET_FLAG_TOUCHABLE;
                u32 touchWidth = mDrawDesc->mTouchWidth;
                TPTarget::mTouchShape = TOUCH_SHAPE_ROUND;
                TPTarget::mTouchExtent = touchWidth >> 1;
                break;
            }
            case YAKUMONO_TOUCH_RECT: {
                SetTouchListed(*this, TRUE);
                TPTarget::mTouchFlags = TPTarget::mTouchFlags | TOUCH_TARGET_FLAG_TOUCHABLE;
                u32 halfHeight = (u32) mDrawDesc->mTouchHeight >> 1;
                u32 halfWidth = (u32) mDrawDesc->mTouchWidth >> 1;
                TPTarget::mTouchShape = TOUCH_SHAPE_RECT;
                TPTarget::mTouchExtentX = halfWidth;
                TPTarget::mTouchExtentY = halfHeight;
                break;
            }
        }
    } else {
        SetTouchListed(*this, FALSE);
        TPTarget::mTouchFlags = TPTarget::mTouchFlags & ~TOUCH_TARGET_FLAG_TOUCHABLE;
    }
    ClearYakumonoTotals(this);
    if (mDrawDesc != NULL && mDrawDesc->mHasShadow == 1) {
        SetShadowSize(&mShadow, MUL_FIXED12_ROUNDED((mDrawDesc->mShadowSize << 9) / 2, scaleFactor));
        mShadow.mHidden = 0;
    } else {
        mShadow.mHidden = 1;
    }
    OverrideYakumonoCells(this);
}

// Frees what the object owns, takes it off the map's list and gives back the cells it overrode.
Yakumono::~Yakumono() {
    Yakumono **listHead;
    s32 hasRestoredCells;
    YakumonoObjectData *objectData = mObjectData;
    listHead = mListHead;
    // A record that was never changed, from an object outside the spawn slots, is dropped.
    if (objectData != 0 && objectData->mYakumonoStatus == 0) {
        s32 yakumonoId = objectData->mYakumonoId;
        if (yakumonoId == GetCharacterId() && mObjectData->mSpawnSlotId == -1) {
            RemoveMapObjectData(gMapObjectRecords, mObjectData);
        }
    }
    if (mSecondBillboard != 0) {
        FreeBillboard(gBillboardPool, mSecondBillboard);
    }
    SegmentChain *segmentChain = mSegmentChain;
    if (segmentChain != NULL) {
        delete segmentChain;
    }
    for (s32 i = 0; i < 3; i++) {
        if (mScatterBillboards[i] != 0) {
            FreeBillboard(gBillboardPool, mScatterBillboards[i]);
        }
    }
    hasRestoredCells = RestoreYakumonoCells(this);
    if (listHead != 0) {
        if (mPrev != 0) {
            mPrev->mNext = mNext;
        }
        if (mNext != 0) {
            mNext->mPrev = mPrev;
        }
        if (*mListHead == this) {
            *mListHead = mNext;
        }
        mListHead = 0;
    }
    // Objects still on the map put their own cells back over the restored ones.
    if (hasRestoredCells != 0 && listHead != 0) {
        for (Yakumono *other = *listHead; other != 0; other = other->mNext) {
            OverrideYakumonoCells(other);
        }
    }
    ResetYakumonoCommands(&mCommandRunner);
}

BOOL Yakumono::IsPointInView(Vec3 *position, s32 radius) {
    if (MapAccess::mAccessMap != 0) {
        if (mDrawDesc != NULL) {
            Vec3 boxCenter = *position;
            boxCenter.x += mDrawDesc->mViewOffsetX << 9;
            boxCenter.z -= mDrawDesc->mViewOffsetZ << 9;
            return IsBoxInMapView(MapAccess::mAccessMap, &boxCenter, mDrawDesc->mViewExtentX, mDrawDesc->mViewExtentY);
        }
        return Character::IsPointInView(position, 0x9470);
    }
    return TRUE;
}

Vec3 *GetYakumonoMovePosition(Yakumono *yakumono) {
    if (HasYakumonoSegmentChain(yakumono) == FALSE) {
        return &yakumono->mPos;
    }
    return GetOldestTrailPoint(yakumono->mSegmentChain);
}

void SetYakumonoMovePosition(Yakumono *yakumono, Vec3 *position) {
    if (HasYakumonoSegmentChain(yakumono)) {
        ExtendTrailOldEndTo(yakumono->mSegmentChain, position);
    } else {
        yakumono->SetPosition(position);
    }
}
