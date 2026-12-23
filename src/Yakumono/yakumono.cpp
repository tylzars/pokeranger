#pragma thumb off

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
#include "Character/character_mgr.h"
#include "Save/game_data.h"
#include "Pokemon/pokemon_data.h"
#include "Sprite/billboard_create.h"
#include "Sprite/billboard_position_colors.h"
#include "Pokemon/segment_trail_record.h"
#include "Pokemon/segment_chain_alloc.h"
#include "types.h"
#include "Sprite/billboard_anim_restart.h"
#include "Sprite/billboard_animator_reset.h"
#include "Map/map_screen_position.h"
#include "Sprite/anim_player.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "Message/message_window.h"
#include "Map/map_base_and_mgr_parts.h"
#include "fixed_divide_and_square_root.h"
#include "fixed_vector_operations.h"
#include "Player/player_data.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Trial/trial.h"
#include "Pokemon/hit_rate.h"
#include "Math/random_next.h"
#include "Mission/mission_load_and_play_stats.h"
#include "Character/character_draw.h"
#include "Character/character_tint_and_velocity.h"
#include "Pokemon/states_grow_and_attack.h"
#include "Pokemon/pokemon.h"
#include "Character/character_handle_set.h"
#include "Character/control_remove.h"
#include "Character/character_talk.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Mode/capture_request_and_factory_calls.h"
#include "Yakumono/yakumono_draw_and_hit_checks.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Pokemon/segment_position.h"
#include "Pokemon/segment_chain_draw.h"
#include "Pokemon/segment_chain_animate.h"
#include "Math/hardware_divide.h"
#include "Collision/shape_refresh_and_pushing.h"
#include "Collision/hit_area_pool.h"
#include "Collision/hit_area_owner_call.h"
#include "Collision/shape_init.h"
#include "Graphics/line_scroll_and_shape_overlap.h"
#include "Character/character_in_view.h"
#include "Character/character_update_and_draw.h"
#include "Sprite/billboard_get_color.h"
#include "Character/character_touch_default.h"
#include "Character/character_obj_desc.h"
#include "Sprite/billboard_set_data_restart.h"
#include "Message/text_printer.h"
#include "Collision/probe_terrain.h"
#include "Mode/mode_mgr_classes.h"
#include "Pokemon/pokemon_data_file_ref.h"
#include "Sprite/anim_player_set.h"
#include "Character/character_visibility.h"
#include "Collision/hit_area_find.h"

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
        AllocBillboardDescTexture(this, objDescs, 19, TRUE);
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

s32 Yakumono::GetShownKind() {
    if (mListEntry != NULL && mListEntry->mSpecies != 0) {
        return 3;
    }
    return GetCharacterKind();
}

s32 Yakumono::GetShownId() {
    if (mListEntry != NULL && mListEntry->mSpecies != 0) {
        return mListEntry->mSpecies;
    }
    return GetCharacterId();
}

s32 Yakumono::GetZukanNo() {
    if (mListEntry != NULL && mListEntry->mSpecies != 0) {
        return gPokemonDataTable->mEntries[mListEntry->mSpecies].mRecord->mSpeciesNo;
    }
    return GetNoInKind();
}

s32 Yakumono::GetMapIconKind() {
    if (IsCharacterShownOnMap(this) != FALSE && mListEntry != NULL) {
        switch (mListEntry->mMapIconKind) {
            case 1:
                if (mListEntry->mSpecies != 0) {
                    return 3;
                }
                return 5;
            case 2:
                return 2;
            case 3:
                return 3;
            case 4:
                return 4;
            case 5:
                return 5;
            case 6:
                return 6;
        }
    }
    return Character::GetMapIconKind();
}

BOOL Yakumono::HasMapIcon() {
    if (mListEntry != NULL && mListEntry->mMapIconKind != 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL HasYakumonoSegmentChain(Yakumono *yakumono) {
    return yakumono->mSegmentChain != NULL;
}

static inline BOOL HasYakumonoExtras(Yakumono *yakumono) {
    int result = 0;
    YakumonoListEntry *info = yakumono->mListEntry;
    if (info != NULL) {
        if (info->mExtraKind == YAKUMONO_EXTRA_KIND_SCATTER) {
            result = 1;
        }
    }
    return result;
}

// Points behind the depth set with the segment chain are not shown
BOOL IsYakumonoPointHidden(Yakumono *yakumono, Vec3 *point) {
    return point->z < yakumono->mClipZ;
}

// For the kind that has a segment chain, builds it and lays its first trail
void InitYakumonoSegmentChain(Yakumono *yakumono) {
    s32 i;
    s32 j;
    s32 z;
    if (yakumono->mListEntry != NULL && yakumono->mListEntry->mExtraKind != 4 &&
        yakumono->mListEntry->mExtraKind == YAKUMONO_EXTRA_KIND_SEGMENT_CHAIN) {
        Vec3 start = *yakumono->GetPosition();
        yakumono->mSegmentChain = new SegmentChain((Pokemon *) yakumono, SPECIES_HAGANEIL);
        if (yakumono->mSegmentChain->mData != 0) {
            yakumono->mSegmentChain->mFlags |= SEGMENT_CHAIN_ENABLED;
        } else {
            yakumono->mSegmentChain->mFlags &= ~SEGMENT_CHAIN_ENABLED;
        }
        Vec3 point = start;
        z = start.z;
        i = 5;
        if (i >= 0) {
            z = start.z;
            do {
                for (j = 3; j >= 0; j--) {
                    s32 angle = j * RADIANS_QUARTER_TURN;
                    s32 sine;
                    sine = LookupSin(angle);
                    point.x = start.x + MUL_FIXED12_ROUNDED(sine, 0x800);
                    point.z = z - (j + (i << 2)) * 0x1800;
                    ExtendTrailTo(yakumono->mSegmentChain, &point);
                }

                i--;
            } while (i >= 0);
        }
        yakumono->mClipZ = z - 0xc000;
    }
}

static inline Map *FindYakumonoMap(Yakumono *yakumono) {
    MapMgr *mapMgr = gMapMgr;
    Vec3 *position = yakumono->GetPosition();
    s32 i;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] != 0) {
            if (mapMgr->mMaps[i]->ContainsPoint(position) != FALSE) {
                return mapMgr->mMaps[i];
            }
        }
    }
    return NULL;
}

// Fills the spawn slots: a weighted pick where the map object lists choices, else a fixed species
void InitYakumonoSpawns(Yakumono *yakumono) {
    MapObjectSpawnView *spawn;
    s32 i;
    s32 k;
    spawn = NULL;
    if (yakumono->mSpawnId != -1) {
        Map *map = yakumono->MapAccess::mAccessMap;
        if (map == NULL) {
            map = FindYakumonoMap(yakumono);
        }
        spawn = FindMapObjectSpawn(map, yakumono->mSpawnId);
    }
    for (i = 0; i < 4; i++) {
        yakumono->mReactionSpawns[i].mSpecies = 0;
        yakumono->mReactionSpawns[i].mUnk_12 = 0;
        yakumono->mReactionSpawns[i].mTriggerDistance = 0;
        yakumono->mReactionSpawns[i].mDirection = 0;
        yakumono->mReactionSpawns[i].mUnk_1b = 0;
        yakumono->mReactionSpawns[i].mStartKind = 0;
        if (yakumono->mListEntry != NULL) {
            YakumonoReaction *action = &yakumono->mListEntry->mReactions[i];
            if (action->mSpawnsPokemon != 0) {
                if (spawn != NULL && spawn->mOption != NULL) {
                    YakumonoSpawnTable *table = &spawn->mOption[i];
                    if (table->mEntryCount != 0 && (u32) table->mEntries > 0x2000000) {
                        s32 roll = RandomBelow(&gMapMgr->mRandom, table->mTotalWeight);
                        YakumonoSpawnEntry *entry = table->mEntries;
                        for (k = 0; k < table->mEntryCount; entry++, k++) {
                            if (roll > entry->mWeight) {
                                roll -= entry->mWeight;
                            } else {
                                yakumono->mReactionSpawns[i].mSpecies = entry->mPokemonId;
                                yakumono->mReactionSpawns[i].mUnk_12 = entry->mUnk_02;
                                yakumono->mReactionSpawns[i].mTriggerDistance = table->mTriggerDistance << 9;
                                yakumono->mReactionSpawns[i].mDirection = entry->mDirection;
                                yakumono->mReactionSpawns[i].mUnk_1b = entry->mUnk_09;
                                yakumono->mReactionSpawns[i].mStartKind = entry->mStartKind;
                                break;
                            }
                        }
                    }
                } else {
                    s32 fixedId = action->mSpecies;
                    if (fixedId != 0) {
                        yakumono->mReactionSpawns[i].mSpecies = fixedId;
                    }
                }
                if (yakumono->mReactionSpawns[i].mSpecies != 0) {
                    PokemonRecord *record = gPokemonDataTable->mEntries[yakumono->mReactionSpawns[i].mSpecies].mRecord;
                    if (yakumono->MapAccess::mAccessMap != 0) {
                        u16 speciesNo = record->mSpeciesNo;
                        u8 *speciesNoCounts = yakumono->MapAccess::mAccessMap->mSpeciesNoCaptureCounts;
                        if (speciesNoCounts != NULL) {
                            speciesNoCounts[speciesNo] &= 1;
                        }
                    }
                }
            }
        }
    }
    yakumono->mSpawnsChosen = 1;
}

void Yakumono::UpdateMoveInput() {
    mMoveInputX = 0;
    mMoveInputY = 0;
}

void StartYakumonoSpawnAction(Yakumono *yakumono) {
    s32 i;
    if (yakumono->mState == YAKUMONO_STATE_REST && yakumono->mListEntry != NULL && yakumono->mYakumonoData != NULL) {
        if (IsInitSelfSpawning(yakumono) != FALSE) {
            for (i = 0; i < 4; i++) {
                YakumonoReaction *action = &yakumono->mListEntry->mReactions[i];
                if (action->mSpecies != 0) {
                    StartYakumonoReaction(yakumono, action, -1);
                    break;
                }
            }
        }
    }
}

// Gives a corner of the entry's cell rectangle as an offset with z negated; zero without one.
Vec3 Yakumono::GetCellRectCorner(s32 corner) {
    Vec3 offset;
    YakumonoListEntry *entry;
    offset.z = 0;
    offset.y = 0;
    offset.x = 0;
    entry = mListEntry;
    if (entry != NULL && entry->mCellRectKind != 0) {
        switch (corner) {
            case 0:
                offset.x = entry->mCellRectMinX << 9;
                offset.z = -(entry->mCellRectMaxZ << 9);
                break;
            case 1:
                offset.x = entry->mCellRectMinX << 9;
                offset.z = -(entry->mCellRectMinZ << 9);
                break;
            case 2:
                offset.x = entry->mCellRectMaxX << 9;
                offset.z = -(entry->mCellRectMinZ << 9);
                break;
            case 3:
                offset.x = entry->mCellRectMaxX << 9;
                offset.z = -(entry->mCellRectMaxZ << 9);
                break;
        }
    }
    return offset;
}

// Starts the action of the first filled slot when a party is near enough
BOOL TryStartNearbyYakumonoAction(Yakumono *yakumono) {
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        if (yakumono->mReactionSpawns[i].mTriggerDistance > 0 && yakumono->mReactionSpawns[i].mSpecies != 0) {
            s32 playerCount = gGameData->mPlayerCount;
            for (j = 0; j < playerCount; j++) {
                Vec3 offset;
                Party *party = &gGameData->mParties[j];
                Vec3 *partyPosition = &party->mPosition;
                offset.x = partyPosition->x;
                offset.y = partyPosition->y;
                offset.z = partyPosition->z;
                SubtractVec(&offset, yakumono->GetPosition());
                if (VEC_Mag(&offset) < yakumono->mReactionSpawns[i].mTriggerDistance) {
                    YakumonoReaction *action = &yakumono->mListEntry->mReactions[i];
                    ClearYakumonoTotals(yakumono);
                    StartYakumonoReaction(yakumono, action, j);
                    yakumono->mTriggeredByPlayer = 1;
                    return TRUE;
                }
            }
            return FALSE;
        }
    }
    return FALSE;
}

// For the kind with extras, adds a billboard about once a second until there are three
void AdvanceYakumonoExtraSpawn(Yakumono *yakumono) {
    s32 i;
    Billboard *billboard;
    if (HasYakumonoExtras(yakumono) != FALSE) {
        yakumono->mScatterFrames++;
        if (yakumono->mScatterFrames > 60) {
            for (i = 0; i < 3; i++) {
                if (yakumono->mScatterBillboards[i] == 0) {
                    break;
                }
            }
            if (i < 3) {
                billboard = CreateBillboard(gBillboardPool, yakumono->mObjDescs[0]);
                yakumono->mScatterBillboards[i] = billboard;
                if (billboard != NULL) {
                    s32 percent;
                    s32 scale;
                    Vec3 scaleVec;
                    SetBillboardColor(*billboard, 0x7fff);
                    percent = yakumono->mDrawDesc->mScalePercent;
                    if (percent == 100) {
                        scale = 0x1000;
                    } else {
                        scale = (percent << 12) / 100;
                    }
                    SetVec(&scaleVec, scale << 4, scale << 4, 0x1000);
                    billboard->mScale.x = scaleVec.x;
                    billboard->mScale.y = scaleVec.y;
                    billboard->mScale.z = scaleVec.z;
                    Vec3 position = *yakumono->GetPosition();
                    position.x += NextRandomBelow(&gMapMgr->mRandom, 0x7fff) - 0x3fff;
                    position.z += NextRandomBelow(&gMapMgr->mRandom, 0x7fff) - 0x3fff;
                    SetBillboardPosition(*billboard, position);
                    billboard->mPaletteRow = yakumono->mPaletteRow;
                }
            }
            yakumono->mScatterFrames = 0;
        }
    }
}

void AdvanceYakumonoExtras(Yakumono *yakumono) {
    s32 i;
    if (HasYakumonoExtras(yakumono) != FALSE && (yakumono->mCharacterFlags & CHARACTER_FLAG_ANIM_ADVANCES) != 0) {
        for (i = 0; i < 3; i++) {
            Billboard *billboard = yakumono->mScatterBillboards[i];
            if (billboard != NULL) {
                AdvanceBillboardAnim(billboard);
                if (billboard->mAnim.IsAnimEnding(billboard->Billboard::mData) != FALSE) {
                    Vec3 position = *yakumono->GetPosition();
                    position.x += NextRandomBelow(&gMapMgr->mRandom, 0x3fff) - 0x1fff;
                    position.z += NextRandomBelow(&gMapMgr->mRandom, 0x3fff) - 0x1fff;
                    SetBillboardPosition(*billboard, position);
                }
            }
        }
        if (yakumono->mAnim.IsAnimEnding(yakumono->Billboard::mData) != FALSE) {
            yakumono->mShakeX = NextRandomBelow(&gMapMgr->mRandom, 0x3fff) - 0x1fff;
            yakumono->mShakeZ = NextRandomBelow(&gMapMgr->mRandom, 0x3fff) - 0x1fff;
        }
    }
}

void DrawYakumonoExtras(Yakumono *yakumono) {
    s32 i;
    if (HasYakumonoExtras(yakumono) != FALSE) {
        for (i = 0; i < 3; i++) {
            if (yakumono->mScatterBillboards[i] != 0) {
                yakumono->mScatterBillboards[i]->Billboard::Draw();
            }
        }
    }
}

void RecordPlayerYakumonoReaction(Yakumono *yakumono, s32 partyIndex) {
    PlayerRecord *player;
    if (partyIndex == -1) {
        return;
    }
    if (yakumono->GetNoInKind() == 0) {
        return;
    }
    player = &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[partyIndex]];
    NopRecordYakumonoReaction(player, yakumono->GetNoInKind());
    if (yakumono->mYakumonoData != NULL && yakumono->mYakumonoData->mSecondYakumonoId != 0) {
        NopRecordYakumonoReaction(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[partyIndex]],
                                  yakumono->mYakumonoData->mSecondYakumonoId);
    }
}

void PlayYakumonoSound(Yakumono *yakumono, s32 number) {
    if (number < 200) {
        yakumono->mFgmHandle.Play(number);
    } else {
        PlaySharedStream(&yakumono->mStreamSound, number, TRUE);
    }
}

void StopYakumonoSound(Yakumono *yakumono, s32 fadeFrames) {
    yakumono->mFgmHandle.Stop(fadeFrames);
    StopSharedStream(&yakumono->mStreamSound, fadeFrames);
}

// Volume falls off with the screen distance from the centre
void SetYakumonoVolumeByDistance(Yakumono *yakumono) {
    ScreenPoint screenPoint = GetMapScreenPosition(&yakumono->MapAccess::mAccessMap, yakumono->GetPosition());
    s32 x = screenPoint.mX - 128;
    s32 y;
    if (x < 0) {
        x = -x;
    }
    y = screenPoint.mY - 96;
    if (y < 0) {
        y = -y;
    }
    if (x <= y) {
        x = y;
    }
    if (x < 80) {
        x = 127;
    } else if (x > 200) {
        x = 0;
    } else {
        EnumInt scale = (EnumInt) 10000;
        x = (x - 200) * 127 * scale / -1200000;
    }
    yakumono->mFgmHandle.SetVolume(x);
}

static inline BOOL IsSelfSpawning(Yakumono *yakumono) {
    int result = 0;
    YakumonoListEntry *info = yakumono->mListEntry;
    if (info != NULL) {
        if (info->mAutoReacts != 0) {
            result = 1;
        }
    }
    return result;
}

static inline BOOL CanCountSelfSpawnTimer(const Yakumono *yakumono) {
    if (yakumono == NULL) {
        return FALSE;
    }
    if (yakumono->mControl != NULL) {
        return FALSE;
    }
    if (!IsInitSelfSpawning(yakumono)) {
        return FALSE;
    }
    if (gModeMgr->IsDraggingOrHelping() != FALSE) {
        return FALSE;
    }
    return TRUE;
}

// Runs once a frame: the object's commands, its own timed reactions and the end of a reaction.
void Yakumono::UpdateCurrentState() {
    BOOL isControlled = mControl != NULL;
    if (mSpawnsChosen == 0) {
        InitYakumonoSpawns(this);
    }
    SetYakumonoVolumeByDistance(this);
    // At rest, unless flagged to keep running, it only updates whether it is in view.
    if (mState == YAKUMONO_STATE_REST) {
        if ((mCharacterFlags & (CHARACTER_FLAG_NEAR_VIEW | CHARACTER_FLAG_ALWAYS_UPDATE)) == 0) {
            UpdateCharacterInView(this);
            return;
        }
    }
    UpdateCharacterTintAndEffects(this);
    Character::UpdateVelocity();
    if ((mCharacterFlags & CHARACTER_FLAGS_HIDDEN) == 0) {
        AdvanceYakumonoCommands(&mCommandRunner, this, isControlled);
    }
    if (mSegmentChain != NULL) {
        AdvanceSegmentChain(mSegmentChain);
    }
    AdvanceYakumonoExtraSpawn(this);
    // An object under control takes no state action.
    if (isControlled != 0) {
        return;
    }
    switch (mState) {
        case 0:
        case YAKUMONO_STATE_DONE:
            break;
        case YAKUMONO_STATE_REST: {
            // Some objects react on their own after a timer, unless a spawn point of the map placed them.
            if (IsSelfSpawning(this)) {
                if (CanCountSelfSpawnTimer(this)) {
                    if (mAutoReactTimerDisabled == 0) {
                        if (IsMapSpawnYakumono(MapAccess::mAccessMap, mSpawnId) == FALSE) {
                            if (mAutoReactTimer != 0) {
                                mAutoReactTimer = mAutoReactTimer - 1;
                            } else {
                                StartYakumonoSpawnAction(this);
                            }
                        }
                    }
                }
            }
            TryStartNearbyYakumonoAction(this);
            break;
        }
        case YAKUMONO_STATE_REACTION_0:
        case YAKUMONO_STATE_REACTION_1:
        case YAKUMONO_STATE_REACTION_2:
        case YAKUMONO_STATE_REACTION_3: {
            int isCommandDone;
            AnimChannelCommand *command = mCommandRunner.mChannels[1].mCommand;
            // Wait until the reaction's commands are over, then its animation.
            if (command == NULL) {
                isCommandDone = 1;
            } else if (mCommandRunner.mChannels[1].mWaitTimer == -1) {
                isCommandDone = 1;
                if (command->mOp != 2) {
                    if (command->mOp != 24) {
                        isCommandDone = 0;
                    }
                }
            } else {
                isCommandDone = 0;
            }
            if (isCommandDone == 0) {
                break;
            }
            if (mReaction->mActionId != 0) {
                if (mAnim.IsAnimEnding(Billboard::mData) == FALSE) {
                    break;
                }
            }
            Yakumono *newYakumono = 0;
            Pokemon *newPokemon = 0;
            int pokemonId = 0;
            if (mPlayerIndex != -1) {
                RecordPlayerYakumonoReaction(this, mPlayerIndex);
            }
            // Then remove the object, or swap another one in its place.
            if (mReaction->mAfterKind == YAKUMONO_AFTER_REMOVE) {
                if (!IsSelfSpawning(this)) {
                    if (mObjectData != NULL) {
                        mObjectData->mYakumonoStatus = YAKUMONO_STATUS_REMOVED;
                    }
                }
                mCharacterFlags = mCharacterFlags | CHARACTER_FLAG_DELETE_REQUESTED;
                if (RestoreYakumonoCells(this) != FALSE) {
                    Yakumono *other = *mListHead;
                    while (other != NULL) {
                        OverrideYakumonoCells(other);
                        other = other->mNext;
                    }
                }
            } else if (mReaction->mAfterKind == YAKUMONO_AFTER_REPLACE) {
                MapObjectSpawnParams spawnParams;
                if (mObjectData != NULL) {
                    mObjectData->mYakumonoStatus = YAKUMONO_STATUS_REPLACED;
                    mObjectData->mYakumonoId = mReaction->mReplacementYakumonoId;
                }
                mCharacterFlags = mCharacterFlags | CHARACTER_FLAG_DELETE_REQUESTED;
                spawnParams.mObjectId = mReaction->mReplacementYakumonoId;
                Vec3 *position = GetPosition();
                spawnParams.mPosition.x = position->x;
                spawnParams.mPosition.y = position->y;
                spawnParams.mPosition.z = position->z;
                spawnParams.mPosition.x = spawnParams.mPosition.x + (mCommandRunner.mOffsetX << 9);
                spawnParams.mPosition.y = spawnParams.mPosition.y + (mCommandRunner.mOffsetY << 9);
                spawnParams.mPosition.z = spawnParams.mPosition.z + (mCommandRunner.mOffsetZ << 9);
                spawnParams.mSpawnMapId = mSpawnMapId;
                spawnParams.mSpawnId = mSpawnId;
                newYakumono = ::new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&spawnParams, MapAccess::mAccessMap);
                if (mCommandRunner.mCarriedCommands != NULL) {
                    TryStartYakumonoCommands(newYakumono, 1, mCommandRunner.mCarriedCommands);
                }
                mCommandRunner.mCarriedCommands = NULL;
                RecordPlayerYakumonoReaction(newYakumono, mPlayerIndex);
            }
            s16 spawnId;
            MapSpawnMgr *spawnManager = MapAccess::mAccessMap->mSpawnMgr;
            // Some reactions release a Pokemon, chosen by which of the four reactions played.
            if (mReaction->mSpawnsPokemon != 0) {
                int i;
                if (mState == YAKUMONO_STATE_REACTION_0) {
                    i = 0;
                } else if (mState == YAKUMONO_STATE_REACTION_1) {
                    i = 1;
                } else if (mState == YAKUMONO_STATE_REACTION_2) {
                    i = 2;
                } else if (mState == YAKUMONO_STATE_REACTION_3) {
                    i = 3;
                } else {
                    i = 0;
                }
                if (mReactionSpawns[i].mSpecies != 0) {
                    pokemonId = mReactionSpawns[i].mSpecies;
                }
                spawnId = mSpawnId;
                // Take a spawn slot so that the same Pokemon is not released twice.
                if ((mCharacterFlags & CHARACTER_FLAG_DELETE_REQUESTED) == 0) {
                    if (spawnManager != NULL) {
                        if (mObjectData != NULL) {
                            if (mObjectData->mSpawnSlotId == -1) {
                                mObjectData->mSpawnSlotId = TakeObjectSpawnSlot(spawnManager);
                            }
                            spawnId = mObjectData->mSpawnSlotId;
                        }
                    }
                }
                if (!(mObjectData != NULL && mObjectData->mSpawnSlotId != -1 &&
                      GetSpawnedCharacter(spawnManager, mObjectData->mSpawnSlotId) != NULL) &&
                    pokemonId != 0) {
                    Vec3 spawnPosition = *GetPosition();
                    spawnPosition.x = spawnPosition.x + (mReaction->mSpawnOffsetX << 9);
                    spawnPosition.y = spawnPosition.y + (mReaction->mSpawnOffsetY << 9);
                    spawnPosition.z = spawnPosition.z + (mReaction->mSpawnOffsetZ << 9);
                    PokemonSpawnParams pokemonParams;
                    pokemonParams.mSpecies = pokemonId;
                    pokemonParams.mKind = POKEMON_KIND_FIELD;
                    pokemonParams.mPokemonFlags = 0;
                    pokemonParams.mPosition.mVec = spawnPosition;
                    pokemonParams.mHeading = RADIANS_HALF_TURN;
                    pokemonParams.mSpawnMapId = mSpawnMapId;
                    pokemonParams.mSpawnId = spawnId;
                    pokemonParams.mPartyIndex = 1;
                    pokemonParams.mSourcePokemon = NULL;
                    pokemonParams.mUnk_2a = 0;
                    newPokemon = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&pokemonParams, MapAccess::mAccessMap);
                    if (IsSelfSpawning(this)) {
                        newPokemon->SetState42();
                    } else if (mReactionSpawns[i].mStartKind == REACTION_SPAWN_START_JUMP) {
                        newPokemon->StartJumpAheadStateWithAngle(GetDirectionAngle(mReactionSpawns[i].mDirection));
                    } else if (mReactionSpawns[i].mStartKind == REACTION_SPAWN_START_FALL) {
                        newPokemon->StartFallStateAhead(GetDirectionAngle(mReactionSpawns[i].mDirection));
                    }
                    // When a player caused it, the Pokemon can go straight into a capture.
                    if (IsTriggeredByPlayer() != FALSE) {
                        if (mReaction->mStartsCapture != 0) {
                            ModeMgr *modeMgr = gModeMgr;
                            CaptureRequest request = modeMgr->MakeCaptureRequest(GetPosition(), newPokemon);
                            request.mPartyIndex = mPlayerIndex;
                            if (request.mPokemonCount < 7) {
                                request.mPokemon.mEntries[request.mPokemonCount].mSpecies = pokemonId;
                                SetCharacterHandle(&request.mPokemon.mEntries[request.mPokemonCount].mHandle,
                                                   newPokemon);
                                request.mPokemon.mEntries[request.mPokemonCount].mHeading = newPokemon->GetHeading();
                                request.mPokemon.mEntries[request.mPokemonCount].mNotRemovable = 0;
                                request.mPokemonCount = request.mPokemonCount + 1;
                            } else {
                                request.mPokemon.mEntries[0].mSpecies = pokemonId;
                                SetCharacterHandle(&request.mPokemon.mEntries[0].mHandle, newPokemon);
                                request.mPokemon.mEntries[0].mHeading = newPokemon->GetHeading();
                                request.mPokemon.mEntries[0].mNotRemovable = 0;
                            }
                            gModeMgr->RequestCapture(&request);
                        }
                    }
                }
                // Give the new character the spawn slot, inheriting this one's when the object is being removed.
                Character *spawned = newYakumono != NULL ? (Character *) newYakumono : newPokemon;
                if (spawned != NULL) {
                    if (spawnManager != NULL) {
                        if ((mCharacterFlags & CHARACTER_FLAG_DELETE_REQUESTED) != 0) {
                            int slotIndex = FindSpawnId(spawnManager, this);
                            if (slotIndex != -1) {
                                SetSpawnSlotCharacter(spawnManager, spawned, slotIndex);
                            }
                            if (mSpawnCharacterId != 0) {
                                spawned->mSpawnCharacterId = mSpawnCharacterId;
                            }
                        } else {
                            int slotIndex = -1;
                            if (mObjectData != NULL) {
                                slotIndex = mObjectData->mSpawnSlotId;
                            }
                            if (slotIndex != -1) {
                                SetSpawnSlotCharacter(spawnManager, spawned, slotIndex);
                            }
                        }
                    }
                }
            }
            // Show the player the reaction's message and set the script that is to run after it.
            if (IsTriggeredByPlayer() != FALSE) {
                gModeMgr->SetHelpMessage(mPlayerIndex, mReaction->mReactionMessageId, this, newYakumono, newPokemon);
                if (mHelpDoneScriptId != 0) {
                    gModeMgr->SetHelpDoneScript(mPlayerIndex, mHelpDoneScriptId);
                } else if (gMissionState != NULL) {
                    s32 scriptId = FindYakuHelpDoneScriptId(gMissionData, this);
                    if (scriptId != 0) {
                        gModeMgr->SetHelpDoneScript(mPlayerIndex, scriptId);
                    }
                }
            }
            mPlayerIndex = -1;
            // Rest again, or stay finished.
            if (mReaction->mAfterKind == YAKUMONO_AFTER_REST) {
                if (mYakumonoData != NULL) {
                    SetYakumonoAction(this, mYakumonoData->mActionId);
                } else if (mListEntry != NULL) {
                    SetYakumonoAction(this, mListEntry->mRestActionId);
                }
                mTriggeredByPlayer = 0;
                mState = YAKUMONO_STATE_REST;
            } else {
                mTriggeredByPlayer = 0;
                mState = YAKUMONO_STATE_DONE;
            }
            break;
        }
    }
}

static inline BOOL IsOneShotYakumonoAction(s32 actionId) {
    if (actionId == 3 || actionId == 4 || actionId == 5 || actionId == 6 || actionId == 7 || actionId == 19 ||
        actionId == 21 || actionId == 27 || actionId == 25 || actionId == 24 || actionId == 30 || actionId == 28) {
        return TRUE;
    }
    return FALSE;
}

void CheckYakumonoHits(Yakumono *yakumono) {
    HitAreaList *list;
    HitArea *area;
    Character *none;
    if ((yakumono->mCharacterFlags & (CHARACTER_FLAG_NEAR_VIEW | CHARACTER_FLAG_ALWAYS_UPDATE)) == 0) {
        return;
    }
    if (yakumono->mHitEnabled == FALSE) {
        return;
    }
    list = &gMapMgr->mCurrentMap->mHitAreas.mActiveList;
    if (list == NULL) {
        return;
    }
    none = NULL;
    for (area = list->mHead; area != NULL; area = GetNextHitArea(area)) {
        if ((area->mFlags & HIT_AREA_FLAG_ENABLED) != 0) {
            if ((area->mTargetMask & HIT_AREA_TARGET_YAKUMONO) != 0) {
                if (area->mOwner.GetCharacter() != yakumono) {
                    CollCommon &coll = *yakumono;
                    RefreshCollisionShape(coll);
                    if (DoShapesOverlap(area, &yakumono->CollCommon::mShape) != FALSE) {
                        CallOwnerOnHit(area, yakumono);
                        yakumono->ApplyHitArea(area);
                    }
                }
            }
        }
    }
}

// Advances the pictures of a map object and moves a finished one-time action on to what follows it.
void Yakumono::UpdateAnim() {
    // Some objects hold still while they rest out of view.
    if (mListEntry != NULL && mListEntry->mAnimInViewOnly != 0 && mState == YAKUMONO_STATE_REST &&
        IsInView() == FALSE) {
        return;
    }
    if (mObjDescs[mAnimation] == NULL) {
        return;
    }
    Character::UpdateAnim();
    if (mSecondBillboard != NULL && (mCharacterFlags & CHARACTER_FLAG_ANIM_ADVANCES) != 0) {
        AdvanceBillboardAnim(mSecondBillboard);
    }
    if (mSegmentChain != NULL) {
        AnimateSegmentChain(mSegmentChain, 0);
    }
    AdvanceYakumonoExtras(this);
    if (IsOneShotYakumonoAction(mActionId) != FALSE) {
        if (mAnim.IsAnimEnding(Billboard::mData) != FALSE) {
            mAnim.mFlags |= ANIM_FLAG_PAUSED;
        }
        if (IsYakumonoSecondAnimDone(this) == FALSE) {
            return;
        }
        if (mActionId == 27) {
            SetYakumonoAction(this, 23);
        } else if (mActionId == 24) {
            SetYakumonoAction(this, 26);
        } else if (mActionId == 30) {
            SetYakumonoAction(this, 23);
        } else if (mActionId == 28) {
            SetYakumonoAction(this, 29);
        } else {
            SetYakumonoSecondAnimPaused(this, TRUE);
        }
    } else {
        if ((u32) (mActionId - 8) > 1) {
            return;
        }
        mAnim.mFlags |= ANIM_FLAG_PAUSED;
        SetYakumonoSecondAnimPaused(this, TRUE);
    }
}

static inline void SetBillboardWhiteWeights(Billboard *billboard, u16 color) {
    billboard->mPaletteBlend.mWhiteWeights = color;
    billboard->mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
}

static inline void SetBillboardTint(Billboard *billboard, u16 value, u8 value2) {
    billboard->mPaletteBlend.mTintColor = value;
    billboard->mPaletteBlend.mTintWeight = value2;
    billboard->mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
}

static inline u16 AddColors(s32 color, s32 color2) {
    s32 red = color & 31;
    s32 green = (color & 0x3e0) >> 5;
    s32 blue = (color & 0x7c00) >> 10;
    s32 red2 = color2 & 31;
    s32 green2 = (color2 & 0x3e0) >> 5;
    s32 blue2 = (color2 & 0x7c00) >> 10;
    red += red2;
    if (red > 31) {
        red = 31;
    }
    green += green2;
    if (green > 31) {
        green = 31;
    }
    blue += blue2;
    if (blue > 31) {
        blue = 31;
    }
    return red | (green << 5) | (blue << 10);
}

// Draws a field object with its colour, fade and offset effects, depth order and segments.
void Yakumono::DrawCharacter() {
    s32 alpha;
    u32 i;
    if (IsInView() == FALSE) {
        SetBillboardPosition(*this, *GetPosition());
        return;
    }
    if ((mCharacterFlags & CHARACTER_FLAGS_HIDDEN) == 0) {
        if (mDrawDesc != NULL) {
            u16 color;
            u16 vertexColor;
            u8 value;
            s16 clipHeight;
            s32 baseColor = mColorOffset;
            s32 tint = mCommandRunner.mAddColorFade.mColor;
            color = AddColors(baseColor, tint);
            Billboard::mPaletteBlend.mWhiteWeights = color;
            mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
            if (mSecondBillboard != NULL) {
                SetBillboardWhiteWeights(mSecondBillboard, color);
            }
            s32 vertexBase = mVertexColor;
            s32 vertexTint = mCommandRunner.mMultiplyColorFade.mColor;
            vertexColor = MultiplyColors(vertexBase, vertexTint);
            SetBillboardColor(*this, vertexColor);
            if (mSecondBillboard != NULL) {
                SetBillboardColor(*mSecondBillboard, vertexColor);
            }
            color = mTintColor;
            value = mTintAlpha;
            Billboard::mPaletteBlend.mTintColor = color;
            Billboard::mPaletteBlend.mTintWeight = value;
            mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
            if (mSecondBillboard != NULL) {
                SetBillboardTint(mSecondBillboard, color, value);
            }
            // Opacity is the script's level out of 30, scaled by the object's own.
            mAlpha = (((mCommandRunner.mAlphaLevel << 8) / 30) * mDrawDesc->mAlpha) >> 8;
            clipHeight = mCommandRunner.mClipHeight;
            if (clipHeight == 0) {
                mDrawFlags &= ~BILLBOARD_FLAG_CLIPPED;
            } else {
                mDrawFlags |= BILLBOARD_FLAG_CLIPPED;
                mClipHeight = clipHeight;
            }
            Vec3 pos = *GetPosition();
            pos.x += mDrawDesc->mOffsetX << 9;
            pos.z -= mDrawDesc->mOffsetZ << 9;
            pos.x += mShakeX;
            pos.z += mShakeZ;
            pos.x += mCommandRunner.mOffsetX << 9;
            pos.y += (mCommandRunner.mOffsetY - clipHeight) << 9;
            SetBillboardPosition(*this, pos);
            if (mSecondBillboard != NULL) {
                SetBillboardPosition(*mSecondBillboard, pos);
            }
            alpha = mAlpha;
            if (mSegmentChain != NULL) {
                if (IsYakumonoPointHidden(this, GetPosition()) != FALSE) {
                    alpha = 0;
                }
            }
            if (alpha > 0) {
                SetZSortPolygonAttr(*this, 0, 0, 3, 1, alpha, 0);
                if (mSecondBillboard != NULL) {
                    SetZSortPolygonAttr(*mSecondBillboard, 0, 0, 3, 1, alpha, 0);
                }
                // Some objects sort as if far behind or far in front of where they stand.
                if (mDrawDesc->mSortMode == YAKUMONO_SORT_BY_Z) {
                    DrawOrAddZSort(*this, pos.z, 3);
                    if (mSecondBillboard != NULL) {
                        DrawOrAddZSort(*mSecondBillboard, pos.z, 3);
                    }
                } else if (mDrawDesc->mSortMode == YAKUMONO_SORT_Z_MINUS) {
                    DrawOrAddZSort(*this, pos.z - 0x1f4000, 3);
                    if (mSecondBillboard != NULL) {
                        DrawOrAddZSort(*mSecondBillboard, pos.z - 0x1f4000, 3);
                    }
                } else if (mDrawDesc->mSortMode == YAKUMONO_SORT_Z_PLUS) {
                    DrawOrAddZSort(*this, pos.z + 0x1f4000, 3);
                    if (mSecondBillboard != NULL) {
                        DrawOrAddZSort(*mSecondBillboard, pos.z + 0x1f4000, 3);
                    }
                }
            }
            if (mSegmentChain != NULL) {
                for (i = 0; i < mSegmentChain->mData->mSegmentCount; i++) {
                    Vec3 *segmentPos = GetSegmentPosition(mSegmentChain, i);
                    if (segmentPos != NULL) {
                        BOOL hidden = IsYakumonoPointHidden(this, segmentPos);
                        if (mSegmentChain->mData != NULL && i <= mSegmentChain->mData->mSegmentCount) {
                            Billboard *billboard = mSegmentChain->mSegments[i].mBillboard;
                            if (hidden != FALSE) {
                                billboard->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
                            } else {
                                billboard->mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
                            }
                        }
                    }
                }
                DrawSegmentChain(mSegmentChain);
            }
        }
        SetYakumonoEffectsHidden(&mCommandRunner, FALSE);
    } else {
        SetYakumonoEffectsHidden(&mCommandRunner, TRUE);
    }
}

// draws the billboard four times around its place with the given palette
void DrawBillboardOutline(Billboard *billboard, s32 outlinePalette, s32 offset) {
    u16 oldColor;
    billboard->mPaletteOverride = outlinePalette;
    Vec3 center = billboard->mBillboardPos;
    Vec3 shifted = center;
    oldColor = GetBillboardColor(*billboard);
    SetBillboardColor(*billboard, COLOR15_WHITE);
    shifted.x += offset;
    SetBillboardPosition(*billboard, shifted);
    billboard->Billboard::Draw();
    shifted.x = center.x;
    shifted.y = center.y;
    shifted.z = center.z;
    shifted.y += offset;
    SetBillboardPosition(*billboard, shifted);
    billboard->Billboard::Draw();
    shifted.x = center.x;
    shifted.y = center.y;
    shifted.z = center.z;
    shifted.x -= offset;
    SetBillboardPosition(*billboard, shifted);
    billboard->Billboard::Draw();
    shifted.x = center.x;
    shifted.y = center.y;
    shifted.z = center.z;
    shifted.y -= offset;
    SetBillboardPosition(*billboard, shifted);
    billboard->Billboard::Draw();
    SetBillboardColor(*billboard, oldColor);
    billboard->mPaletteOverride = 0;
    SetBillboardPosition(*billboard, center);
}

void Yakumono::Draw() {
    s32 outlinePalette;
    s32 i;
    BOOL outlineExtras;
    DrawYakumonoExtras(this);
    Character::Draw();
    if ((mCharacterFlags & CHARACTER_FLAGS_OUTLINES) == 0) {
        return;
    }
    outlinePalette = GetCharacterOutlinePalette(this);
    if (outlinePalette == 0) {
        return;
    }
    if (mSecondBillboard != NULL) {
        DrawBillboardOutline(mSecondBillboard, outlinePalette, mOutlineOffset);
    }
    outlineExtras = FALSE;
    if (mListEntry != NULL) {
        if (mListEntry->mExtraKind == YAKUMONO_EXTRA_KIND_SCATTER) {
            outlineExtras = TRUE;
        }
    }
    if (outlineExtras == FALSE) {
        return;
    }
    for (i = 0; i < 3; i++) {
        if (mScatterBillboards[i] != 0) {
            DrawBillboardOutline(mScatterBillboards[i], outlinePalette, mOutlineOffset);
        }
    }
}

void DrawYakumonoShadow(Yakumono *yakumono) {
    s32 alpha;
    s32 shadowAlpha;
    if (yakumono->IsInView() != FALSE) {
        if ((yakumono->mCharacterFlags & CHARACTER_FLAGS_HIDDEN) == 0) {
            Vec3 ground = *yakumono->GetPosition();
            ground.y = 0;
            if (yakumono->mDrawDesc != NULL) {
                ground.x += yakumono->mDrawDesc->mShadowOffsetX << 9;
                ground.z -= yakumono->mDrawDesc->mShadowOffsetZ << 9;
            }
            yakumono->mShadow.mPosition = ground;
            alpha = yakumono->mCommandRunner.mAlphaLevel;
            shadowAlpha = (alpha - 1) * ((GetShadowFullAlpha(&yakumono->mShadow) - 1) * 10000) / 29 / 10000 + 1;
            if (shadowAlpha > 30) {
                shadowAlpha = 30;
            } else if (shadowAlpha < 1) {
                shadowAlpha = 1;
            }
            yakumono->mShadow.mAlpha = shadowAlpha;
            DrawShadowQuad(&yakumono->mShadow);
            SetYakumonoEffectsHidden(&yakumono->mCommandRunner, FALSE);
        } else {
            SetYakumonoEffectsHidden(&yakumono->mCommandRunner, TRUE);
        }
    }
}

YakumonoReaction *FindYakumonoEntryById(Yakumono *yakumono, s32 entryId) {
    s32 i;
    YakumonoRequirement *requirement;
    s32 j;
    if (yakumono->mYakumonoData != NULL && yakumono->mListEntry != NULL) {
        for (i = 0; i < 4; i++) {
            requirement = &(*(YakumonoRow **) &yakumono->mYakumonoData)->mRequirements[i];
            for (j = 0; j < 4; j++) {
                if (entryId == requirement->mRequiredAmounts[j].mId) {
                    return &yakumono->mListEntry->mReactions[i];
                }
            }
        }
    }
    return NULL;
}

s32 Yakumono::CheckRequirement(s32 entryId, u32 amount, BOOL includeSingle) {
    s32 result = -1;
    s32 i;
    if (mState != YAKUMONO_STATE_REST) {
        return -1;
    }
    if (entryId == 0) {
        return -1;
    }
    YakumonoRow *data = mYakumonoData;
    if (data != NULL && mListEntry != NULL) {
        for (i = 0; i < 4; i++) {
            YakumonoRequirement *group = &data->mRequirements[i];
            s32 j;
            for (j = 0; j < 4; j++) {
                if (entryId == group->mRequiredAmounts[j].mId) {
                    if (amount >= group->mRequiredAmounts[j].mAmount) {
                        if (group->mAccumulates != FALSE || includeSingle == TRUE) {
                            return 1;
                        }
                    }
                    result = 0;
                }
            }
        }
    }
    return result;
}

void ClearYakumonoTotals(Yakumono *view) {
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            view->mReactionSpawns[i].mTotals[j] = 0;
        }
    }
}

// Returns the met reaction that requires the most for this id; some requirements add amounts up.
YakumonoReaction *AddAndFindYakumonoReaction(Yakumono *yakumono, s32 listId, s32 amount) {
    YakumonoReaction *found;
    s32 foundAmount;
    BOOL isEmpty;
    s32 i;
    s32 j;
    if (yakumono->mYakumonoData != NULL && yakumono->mListEntry != NULL) {
        found = NULL;
        foundAmount = 0;
        for (i = 0; i < 4; i++) {
            YakumonoReaction *reaction = &yakumono->mListEntry->mReactions[i];
            YakumonoRequirement *requirement = &yakumono->mYakumonoData->mRequirements[i];
            isEmpty = TRUE;
            for (j = 0; j < 4; j++) {
                if (requirement->mRequiredAmounts[j].mId != 0) {
                    isEmpty = FALSE;
                    break;
                }
            }

            if (isEmpty == FALSE) {
                s32 k;
                for (k = 0; k < 4; k++) {
                    if (listId == requirement->mRequiredAmounts[k].mId) {
                        if (requirement->mAccumulates != 0) {
                            yakumono->mReactionSpawns[i].mTotals[k] += amount;
                            if (yakumono->mReactionSpawns[i].mTotals[k] >= requirement->mRequiredAmounts[k].mAmount) {
                                if (foundAmount < requirement->mRequiredAmounts[k].mAmount) {
                                    foundAmount = requirement->mRequiredAmounts[k].mAmount;
                                    found = reaction;
                                }
                            }
                        } else {
                            if (amount >= requirement->mRequiredAmounts[k].mAmount) {
                                if (foundAmount < requirement->mRequiredAmounts[k].mAmount) {
                                    foundAmount = requirement->mRequiredAmounts[k].mAmount;
                                    found = reaction;
                                }
                            }
                        }
                    }
                }
            }
        }

        return found;
    }
    return NULL;
}

BOOL Yakumono::TryStartReaction(s32 listId, s32 amount, s32 playerIndex) {
    s32 unused;
    YakumonoReaction *reaction;
    if (mState != YAKUMONO_STATE_REST) {
        return FALSE;
    }
    if (CheckRequirement(listId, amount, TRUE) == -1) {
        gModeMgr->SetHelpMessage(playerIndex, 0x12e0063, this, 0, 0);
        mTriggeredByPlayer = 0;
        return FALSE;
    }
    reaction = AddAndFindYakumonoReaction(this, listId, amount);
    if (reaction != NULL) {
        gModeMgr->RequestHelpDone(playerIndex);
        ClearYakumonoTotals(this);
        StartYakumonoReaction(this, reaction, playerIndex);
        mTriggeredByPlayer = 1;
    } else {
        reaction = FindYakumonoEntryById(this, listId);
        gModeMgr->SetHelpMessage(playerIndex, reaction->mNoReactionMessageId, this, 0, 0);
        mTriggeredByPlayer = 0;
    }
    return TRUE;
}

BOOL Yakumono::StartApproachAction() {
    return TRUE;
}

BOOL Yakumono::HasFinishedApproachAction() {
    if (IsTriggeredByPlayer() != FALSE || mState - YAKUMONO_STATE_REACTION_0 <= 3U) {
        return FALSE;
    }
    return TRUE;
}

// A spawn reaction override wins over the list entry; without either the value is 1.
s32 Yakumono::GetReactionValue(s32 listId) {
    YakumonoReaction *reaction;
    if (MapAccess::mAccessMap != NULL) {
        switch (GetSpawnReactionOverride(MapAccess::mAccessMap->mSpawnMgr, mSpawnId)) {
            case 0:
                return YAKUMONO_REACTION_VALUE_ABOVE;
            case 1:
                return YAKUMONO_REACTION_VALUE_UPPER_RIGHT;
            case 2:
                return YAKUMONO_REACTION_VALUE_RIGHT;
            case 3:
                return YAKUMONO_REACTION_VALUE_LOWER_RIGHT;
            case 4:
                return YAKUMONO_REACTION_VALUE_BELOW;
            case 5:
                return YAKUMONO_REACTION_VALUE_LOWER_LEFT;
            case 6:
                return YAKUMONO_REACTION_VALUE_LEFT;
            case 7:
                return YAKUMONO_REACTION_VALUE_UPPER_LEFT;
            case 8:
                return 0;
            case 9:
                return YAKUMONO_REACTION_VALUE_ON_SPOT;
            case 10:
                return YAKUMONO_REACTION_VALUE_NEARER_SIDE;
        }
    }
    reaction = FindYakumonoEntryById(this, listId);
    if (reaction != NULL) {
        return reaction->mReactionValue;
    }
    return YAKUMONO_REACTION_VALUE_ON_SPOT;
}

Vec3 GetYakumonoReactionOffset(Yakumono *yakumono) {
    Vec3 offset;
    SetVec(&offset, 0, 0, 0);
    if (yakumono->mReaction != NULL) {
        offset.x = yakumono->mReaction->mPointOffsetX << 9;
        offset.y = yakumono->mReaction->mPointOffsetY << 9;
        offset.z = 0;
    }
    return offset;
}

Vec3 Yakumono::GetReactionPointOffset(s32 listId) {
    Vec3 offset;
    YakumonoReaction *reaction;
    SetVec(&offset, 0, 0, 0);
    reaction = FindYakumonoEntryById(this, listId);
    if (reaction != NULL) {
        offset.x = reaction->mPointOffsetX << 9;
        offset.y = reaction->mPointOffsetY << 9;
        offset.z = 0;
    }
    return offset;
}

Vec3 Yakumono::GetReactionPoint(s32 listId) {
    Vec3 position;
    Vec3 offset;
    Vec3 *origin = GetPosition();
    position.x = origin->x;
    position.y = origin->y;
    position.z = origin->z;
    offset = GetReactionPointOffset(listId);
    AddToVec(&position, offset);
    return position;
}

Vec3 Yakumono::GetTargetPoint() {
    Vec3 position = *GetPosition();
    if (mListEntry != NULL) {
        position.x += mListEntry->mOffsetX << 9;
        position.y += mListEntry->mOffsetY << 9;
    }
    return position;
}

BOOL Yakumono::TryTouch(s32 playerIndex, s32 mode) {
    Character::TryTouch(playerIndex, mode);
    return TRUE;
}

BOOL Yakumono::TryStartTalkOrScript(s32 playerIndex) {
    return Character::TryStartTalkOrScript(playerIndex);
}

void Yakumono::UpdateTouchArea() {
    ScreenPoint *screenView;
    if (MapAccess::mAccessMap != NULL) {
        ScreenPoint screen = GetMapScreenPosition(&this->MapAccess::mAccessMap, GetPosition());
        s32 x = screen.mX;
        screenView = (ScreenPoint *) (&screen);
        s32 y = screenView->mY;
        s32 offsetX = mDrawDesc->mTouchOffsetX;
        s32 offsetY = mDrawDesc->mTouchOffsetY;
        TPTarget::mScreenX = x + offsetX;
        TPTarget::mScreenY = y - offsetY;
        TPTarget::mTouchDepth = GetPosition()->z;
    }
}

void StartYakumonoReaction(Yakumono *yakumono, YakumonoReaction *reaction, s32 playerIndex) {
    switch (reaction - yakumono->mListEntry->mReactions) {
        case 0:
        default:
            yakumono->mState = YAKUMONO_STATE_REACTION_0;
            break;
        case 1:
            yakumono->mState = YAKUMONO_STATE_REACTION_1;
            break;
        case 2:
            yakumono->mState = YAKUMONO_STATE_REACTION_2;
            break;
        case 3:
            yakumono->mState = YAKUMONO_STATE_REACTION_3;
            break;
    }
    yakumono->mReaction = reaction;
    yakumono->mPlayerIndex = playerIndex;
    if (yakumono->mReaction->mCommands != 0) {
        TryStartYakumonoCommands(yakumono, 1, yakumono->mReaction->mCommands);
    }
    if (yakumono->mReaction->mActionId != 0) {
        SetYakumonoAction(yakumono, yakumono->mReaction->mActionId);
    }
}

void StartYakumonoReactionByIndex(Yakumono *yakumono, s32 reactionIndex, s32 playerIndex) {
    if (yakumono->mState == YAKUMONO_STATE_REST || yakumono->mState == YAKUMONO_STATE_DONE) {
        StartYakumonoReaction(yakumono, &yakumono->mListEntry->mReactions[reactionIndex], playerIndex);
    }
}

BOOL SetYakumonoObjDesc(Yakumono *yakumono, s32 descIndex) {
    s32 i;
    if (SetCharacterObjDesc(yakumono, descIndex) == FALSE) {
        for (i = 0; i < 19; i++) {
            if (yakumono->mObjDescs[i] != NULL) {
                SetCharacterObjDesc(yakumono, i);
                break;
            }
        }
    }
    return TRUE;
}

void SetupYakumonoSecondBillboard(Yakumono *yakumono, s32 descIndex) {
    if (yakumono->mSecondBillboard == 0) {
        if (yakumono->mObjDescs[descIndex] != NULL) {
            yakumono->mSecondBillboard = CreateBillboard(gBillboardPool, yakumono->mObjDescs[descIndex]);
        }
    }
    if (yakumono->mAbilityPokemonId != 0) {
        if (yakumono->mAbilityObjDescs[descIndex] != NULL) {
            SetBillboardDataAndRestart(*yakumono->mSecondBillboard, yakumono->mAbilityObjDescs[descIndex]);
        }
    }
    if (yakumono->mSecondBillboard != NULL) {
        Vec3 scale;
        s32 scaleFactor;
        SetBillboardColor(*yakumono->mSecondBillboard, 0x7fff);
        scaleFactor = yakumono->mDrawDesc->mScalePercent;
        if (scaleFactor == 100) {
            scaleFactor = 0x1000;
        } else {
            scaleFactor = (scaleFactor << 12) / 100;
        }
        SetVec(&scale, scaleFactor << 4, scaleFactor << 4, 0x1000);
        Billboard *billboard = yakumono->mSecondBillboard;
        billboard->mScale.x = scale.x;
        billboard->mScale.y = scale.y;
        billboard->mScale.z = scale.z;
        SetBillboardPosition(*yakumono->mSecondBillboard, *yakumono->GetPosition());
        yakumono->mSecondBillboard->mPaletteRow = yakumono->mPaletteRow;
    }
}

// TRUE when there is no second billboard or its animation is ending.
BOOL IsYakumonoSecondAnimDone(Yakumono *yakumono) {
    Billboard *billboard = yakumono->mSecondBillboard;
    if (billboard == NULL) {
        return TRUE;
    }
    return billboard->mAnim.IsAnimEnding(billboard->mData);
}

void SetYakumonoSecondAnimPaused(Yakumono *yakumono, BOOL paused) {
    Billboard *billboard = yakumono->mSecondBillboard;
    if (billboard == NULL) {
        return;
    }
    if (paused != 0) {
        billboard->mAnim.mFlags |= ANIM_FLAG_PAUSED;
    } else {
        billboard->mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
    }
}

// Switches a yakumono to an action, setting its sprite set, heading or second sprite.
void SetYakumonoAction(Yakumono *yakumono, s32 actionId) {
    yakumono->mActionId = actionId;
    yakumono->mFacingMode = FACING_MODE_NONE;
    yakumono->mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
    if (actionId == 1) {
        SetYakumonoObjDesc(yakumono, 0);
        if (yakumono->mSegmentChain != NULL) {
            yakumono->mSegmentChain->mFlags &= ~SEGMENT_CHAIN_ANIM_PAUSED;
        }
    } else if (actionId == 2) {
        SetYakumonoObjDesc(yakumono, 1);
    } else if (actionId == 3) {
        SetYakumonoObjDesc(yakumono, 2);
        SetupYakumonoSecondBillboard(yakumono, 3);
    } else if (actionId == 4) {
        SetYakumonoObjDesc(yakumono, 4);
    } else if (actionId == 5) {
        SetYakumonoObjDesc(yakumono, 5);
    } else if (actionId == 6) {
        SetYakumonoObjDesc(yakumono, 6);
    } else if (actionId == 7) {
        SetYakumonoObjDesc(yakumono, 7);
    } else if (actionId == 19) {
        SetYakumonoObjDesc(yakumono, 15);
    } else if (actionId == 21) {
        SetYakumonoObjDesc(yakumono, 17);
    } else if (actionId == 10) {
        SetYakumonoObjDesc(yakumono, 8);
    } else if (actionId == 20) {
        SetYakumonoObjDesc(yakumono, 16);
    } else if (actionId == 22) {
        SetYakumonoObjDesc(yakumono, 18);
    } else if (actionId == 8) {
        yakumono->mFacingMode = FACING_MODE_FOUR_WAY_FROM_PREV;
        yakumono->SetHeading(RADIANS_QUARTER_TURN);
        SetYakumonoObjDesc(yakumono, 0);
    } else if (actionId == 9) {
        yakumono->mFacingMode = FACING_MODE_FOUR_WAY_FROM_PREV;
        yakumono->SetHeading(-RADIANS_QUARTER_TURN);
        SetYakumonoObjDesc(yakumono, 0);
    } else if (actionId == 11) {
        yakumono->mFacingMode = FACING_MODE_FOUR_WAY_FROM_PREV;
        yakumono->SetHeading(RADIANS_QUARTER_TURN);
        SetYakumonoObjDesc(yakumono, 9);
    } else if (actionId == 12) {
        yakumono->mFacingMode = FACING_MODE_FOUR_WAY_FROM_PREV;
        yakumono->SetHeading(-RADIANS_QUARTER_TURN);
        SetYakumonoObjDesc(yakumono, 9);
    } else if (actionId == 13) {
        yakumono->mFacingMode = FACING_MODE_FOUR_WAY_FROM_PREV;
        yakumono->SetHeading(RADIANS_QUARTER_TURN);
        SetYakumonoObjDesc(yakumono, 10);
    } else if (actionId == 14) {
        yakumono->mFacingMode = FACING_MODE_FOUR_WAY_FROM_PREV;
        yakumono->SetHeading(-RADIANS_QUARTER_TURN);
        SetYakumonoObjDesc(yakumono, 10);
    } else if (actionId == 15) {
        SetYakumonoObjDesc(yakumono, 11);
    } else if (actionId == 16) {
        SetYakumonoObjDesc(yakumono, 12);
    } else if (actionId == 17) {
        SetYakumonoObjDesc(yakumono, 13);
        if (yakumono->mSegmentChain != NULL) {
            yakumono->mSegmentChain->mFlags |= SEGMENT_CHAIN_ANIM_PAUSED;
        }
    } else if (actionId == 18) {
        SetYakumonoObjDesc(yakumono, 14);
        if (yakumono->mSegmentChain != NULL) {
            yakumono->mSegmentChain->mFlags &= ~SEGMENT_CHAIN_ANIM_PAUSED;
        }
    } else if (actionId == 23) {
        SetupYakumonoSecondBillboard(yakumono, 0);
    } else if (actionId == 24) {
        SetupYakumonoSecondBillboard(yakumono, 1);
    } else if (actionId == 25) {
        SetupYakumonoSecondBillboard(yakumono, 2);
    } else if (actionId == 26) {
        SetupYakumonoSecondBillboard(yakumono, 2);
    } else if (actionId == 27) {
        SetupYakumonoSecondBillboard(yakumono, 4);
    } else if (actionId == 28) {
        SetupYakumonoSecondBillboard(yakumono, 5);
    } else if (actionId == 29) {
        SetupYakumonoSecondBillboard(yakumono, 6);
    } else if (actionId == 30) {
        SetupYakumonoSecondBillboard(yakumono, 7);
    }
}

BOOL TryStartYakumonoCommands(Yakumono *yakumono, s32 channel, AnimChannelCommand *commands) {
    if (commands == NULL) {
        return FALSE;
    }
    StartYakumonoCommands(&yakumono->mCommandRunner, channel, commands, yakumono);
    return TRUE;
}

BOOL TryStartYakumonoAnim(Yakumono *yakumono, s32 channel, s32 animId) {
    if (animId > 0 && animId < 23) {
        AnimChannelCommand *commands = gYakumonoCsv->mAnimList[animId].mCommands;
        if (commands == NULL) {
            return FALSE;
        }
        TryStartYakumonoCommands(yakumono, channel, commands);
        return TRUE;
    }
    return FALSE;
}

void StartYakumonoAnim(Yakumono *yakumono, s32 animId) {
    TryStartYakumonoAnim(yakumono, 0, animId);
}

// TRUE when the first command channel has nothing left to run.
BOOL IsYakumonoAnimFinished(Yakumono *yakumono) {
    if (yakumono->mCommandRunner.mChannels[0].mCommand == NULL) {
        return TRUE;
    }
    if (yakumono->mCommandRunner.mChannels[0].mWaitTimer == -1) {
        s32 commandOp = yakumono->mCommandRunner.mChannels[0].mCommand->mOp;
        BOOL finished = TRUE;
        if (commandOp != 2 && commandOp != 24) {
            finished = FALSE;
        }
        return finished;
    }
    return FALSE;
}

static inline Map *FindOverrideYakumonoMap(Yakumono *yakumono) {
    MapMgr *mapMgr = gMapMgr;
    Vec3 *position = yakumono->GetPosition();
    s32 i;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] != NULL && mapMgr->mMaps[i]->ContainsPoint(position) != FALSE) {
            return mapMgr->mMaps[i];
        }
    }
    return NULL;
}

// Overrides the map cells the object covers.
BOOL OverrideYakumonoCells(Yakumono *yakumono) {
    Map *map;
    if ((yakumono->mCharacterFlags & CHARACTER_FLAG_DELETE_REQUESTED) != 0) {
        return FALSE;
    }
    if (yakumono->mListHead == NULL) {
        return FALSE;
    }
    if (yakumono->mListEntry != NULL && yakumono->mListEntry->mCellRectKind == CELL_RECT_KIND_OVERRIDE) {
        map = yakumono->MapAccess::mAccessMap;
        if (map == NULL) {
            map = FindOverrideYakumonoMap(yakumono);
        }
        if (yakumono->mCellOverrides == NULL) {
            Vec3 center = *yakumono->GetPosition();
            MapCellOverride *cellOverride;
            s32 minCellX;
            s32 maxCellX;
            s32 minCellZ;
            s32 maxCellZ;
            s32 cellZ;
            s32 cellX;
            yakumono->mCellAttr.mCollision = yakumono->mListEntry->mCellCollision;
            yakumono->mCellAttr.mTerrain = yakumono->mListEntry->mCellTerrain;
            minCellX = (center.x + (yakumono->mListEntry->mCellRectMinX << 9)) / 0x1000;
            maxCellX = (center.x + (yakumono->mListEntry->mCellRectMaxX << 9)) / 0x1000;
            minCellZ = (center.z - (yakumono->mListEntry->mCellRectMinZ << 9)) / 0x1000;
            maxCellZ = (center.z - (yakumono->mListEntry->mCellRectMaxZ << 9)) / 0x1000;
            yakumono->mCellOverrides = AllocMapCellOverrides(yakumono->MapAccess::mAccessMap,
                                                             (maxCellZ - minCellZ + 1) * (maxCellX - minCellX + 1));
            cellOverride = yakumono->mCellOverrides;
            for (cellZ = minCellZ; cellZ <= maxCellZ; cellZ++) {
                for (cellX = minCellX; cellX <= maxCellX; cellX++) {
                    cellOverride->mCol = cellX;
                    cellOverride->mRow = cellZ;
                    cellOverride->mAttr = &yakumono->mCellAttr;
                    cellOverride = cellOverride->mNext;
                }
            }
        }
        {
            MapCellOverride *entry;
            MapCellAttr cell;
            for (entry = yakumono->mCellOverrides; entry != NULL; entry = entry->mNext) {
                cell.mCollision = entry->mCol;
                cell.mTerrain = entry->mRow;
                yakumono->OverrideMapCell(map, &cell, entry);
            }
        }
        return TRUE;
    }
    return FALSE;
}

static inline Map *FindRestoreYakumonoMap(Yakumono *yakumono) {
    MapMgr *mapMgr = gMapMgr;
    Vec3 *position = yakumono->GetPosition();
    s32 i;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] != NULL && mapMgr->mMaps[i]->ContainsPoint(position) != FALSE) {
            return mapMgr->mMaps[i];
        }
    }
    return NULL;
}

BOOL RestoreYakumonoCells(Yakumono *yakumono) {
    Map *map;
    MapCellAttr cell;
    MapCellOverride *cellOverride;
    if (yakumono->mListHead == NULL) {
        return FALSE;
    }
    if (yakumono->mListEntry != NULL && yakumono->mListEntry->mCellRectKind == CELL_RECT_KIND_OVERRIDE &&
        yakumono->mCellOverrides != NULL) {
        map = yakumono->MapAccess::mAccessMap;
        if (map == NULL) {
            map = FindRestoreYakumonoMap(yakumono);
        }
        for (cellOverride = yakumono->mCellOverrides; cellOverride != NULL; cellOverride = cellOverride->mNext) {
            cell.mCollision = cellOverride->mCol;
            cell.mTerrain = cellOverride->mRow;
            yakumono->RestoreMapCell(map, &cell, cellOverride);
        }
        FreeMapCellOverrides(yakumono->MapAccess::mAccessMap, yakumono->mCellOverrides);
        yakumono->mCellOverrides = NULL;
        return TRUE;
    }
    return FALSE;
}

void Yakumono::OnCollide(CollCommon *other) {}

void Yakumono::ApplyHitArea(HitArea *area) {
    if (area != NULL) {
        BOOL isSelfSpawning = FALSE;
        if (mListEntry != NULL) {
            if (mListEntry->mAutoReacts != 0) {
                isSelfSpawning = TRUE;
            }
        }
        if (isSelfSpawning != FALSE) {
            if ((mHitTypeBits & area->mKindBits) != 0) {
                StartYakumonoSpawnAction(this);
            }
        }
    }
}

// Loads what the object needs to work with the Pokemon using it and returns where the Pokemon goes.
Vec3 InitYakumonoAbility(Yakumono *yakumono, Pokemon *pokemon) {
    Vec3 scale;
    Billboard *billboard;
    s32 i;
    yakumono->mAbilityPokemonId = pokemon->GetCharacterId();
    for (i = 0; i < 8; i++) {
        yakumono->mAbilityObjDescs[i] = pokemon->FindPokemonDataFileRefEntry(gCharacterObjDescNames[i]);
    }
    yakumono->mSecondBillboard = CreateBillboard(gBillboardPool, yakumono->mAbilityObjDescs[0]);
    SetBillboardColor(*yakumono->mSecondBillboard, 0x7fff);
    SetVec(&scale, 0x10000, 0x10000, 0x1000);
    billboard = yakumono->mSecondBillboard;
    billboard->mScale.x = scale.x;
    billboard->mScale.y = scale.y;
    billboard->mScale.z = scale.z;
    SetBillboardPosition(*yakumono->mSecondBillboard, *yakumono->GetPosition());
    yakumono->mSecondBillboard->mPaletteRow = pokemon->mPaletteRow;
    Vec3 userPosition = *yakumono->GetPosition();
    if (yakumono->mAbilityPokemonId == SPECIES_UTSUDON || yakumono->mAbilityPokemonId == SPECIES_UTSUBOT) {
        SetYakumonoAction(yakumono, 23);
        userPosition.z -= 0x1000;
    } else if (yakumono->mAbilityPokemonId == SPECIES_KABIGON) {
        SetYakumonoAction(yakumono, 28);
        userPosition.z -= 0x3000;
    } else if (yakumono->mAbilityPokemonId == SPECIES_BANEBOO) {
        SetYakumonoAction(yakumono, 23);
        userPosition.z -= 0x1000;
    }
    return userPosition;
}

void StartYakumonoAbility(Yakumono *yakumono, Character *user) {
    if (yakumono->mAbilityPokemonId == SPECIES_UTSUDON || yakumono->mAbilityPokemonId == SPECIES_UTSUBOT) {
        SetYakumonoAction(yakumono, 24);
        user->SetPosition(yakumono->GetPosition());
        SetCharacterHidden(user, 1);
    }
}

BOOL IsYakumonoAbilityDone(Yakumono *yakumono) {
    return IsYakumonoSecondAnimDone(yakumono);
}

void FinishYakumonoAbility(Yakumono *yakumono, Character *user) {
    if (yakumono->mAbilityPokemonId == SPECIES_UTSUDON || yakumono->mAbilityPokemonId == SPECIES_UTSUBOT) {
        SetAnim(&yakumono->mSecondBillboard->mAnim, yakumono->mSecondBillboard->mData, 1);
        SetYakumonoAction(yakumono, 27);
        SetCharacterHidden(user, 0);
    } else if (yakumono->mAbilityPokemonId == SPECIES_KABIGON || yakumono->mAbilityPokemonId == SPECIES_BANEBOO) {
        SetYakumonoAction(yakumono, 25);
    }
}

void ReleaseYakumonoAbility(Yakumono *yakumono) {
    if (yakumono->mSecondBillboard != NULL) {
        FreeBillboard(gBillboardPool, yakumono->mSecondBillboard);
        yakumono->mSecondBillboard = NULL;
    }
}

MapYakumonoList::MapYakumonoList() {
    mHead = NULL;
}

MapYakumonoList::~MapYakumonoList() {
    Yakumono *yakumono;
    while ((yakumono = mHead) != NULL) {
        delete yakumono;
    }
}

void AdvanceAllYakumono(MapYakumonoList *list) {
    Yakumono *yakumono;
    for (yakumono = list->mHead; yakumono != NULL; yakumono = yakumono->mNext) {
        yakumono->UpdateCurrentState();
    }
    for (yakumono = list->mHead; yakumono != NULL; yakumono = yakumono->mNext) {
        CheckYakumonoHits(yakumono);
    }
}

void AnimateAllYakumono(MapYakumonoList *list) {
    Yakumono *yakumono;
    for (yakumono = list->mHead; yakumono != NULL; yakumono = yakumono->mNext) {
        yakumono->UpdateAnim();
    }
}

void DrawAllYakumono(MapYakumonoList *list) {
    Yakumono *yakumono;
    for (yakumono = list->mHead; yakumono != NULL; yakumono = yakumono->mNext) {
        yakumono->DrawCharacter();
    }
}

void DrawAllYakumonoShadows(MapYakumonoList *list) {
    Yakumono *yakumono;
    for (yakumono = list->mHead; yakumono != NULL; yakumono = yakumono->mNext) {
        DrawYakumonoShadow(yakumono);
    }
}

BOOL Yakumono::IsTriggeredByPlayer() {
    return mTriggeredByPlayer;
}

void Yakumono::SetHelpDoneScriptId(s32 scriptId) {
    mHelpDoneScriptId = scriptId;
}

Vec3 Yakumono::GetEffectOffset() {
    Vec3 offset;
    SetVec(&offset, 0, 0x5000, 0);
    return offset;
}

ObjDescEntry **Yakumono::GetObjDescs() {
    return mObjDescs;
}

s32 Yakumono::GetNameNo() {
    if (mYakumonoData != NULL) {
        return mYakumonoData->mNameTextId;
    }
    return 0;
}

s32 Yakumono::GetNoInKind() {
    if (mListEntry != NULL) {
        return mListEntry->mYakumonoIndex;
    }
    return 0;
}
