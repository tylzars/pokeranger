#include "Capture/flash_palette_and_table_includes.h"
#include "Mission/mission_state.h"
#include "Map/map_special.h"
#include "Map/spawn_slot_setup_and_spawns.h"
#include "Character/character_mgr.h"
#include "Character/character_handle_set.h"
#include "Mission/mission_condition.h"
#include "Mission/mission_variables.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Map/map_base_and_mgr_parts.h"
#include "Camera/map_camera.h"
#include "Camera/map_camera_class.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Weather/kaze_switch.h"
#include "Math/vector_length_xz.h"
#include "Math/vector_arithmetic.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "Runtime/array_cleanup.h"
#include "Runtime/array_construct.h"
#include "fixed_vector_operations.h"
#include "fixed_divide_and_square_root.h"
#include "fixed_arctangent.h"
#include "Map/map.h"
#include "Map/dragon_fire_entries_106.h"
#include "Map/dragon_fire_71_and_arrows.h"
#include "Mission/mission_load_and_play_stats.h"
#include "Character/script_control_create.h"
#include "Character/character_talk.h"
#include "Character/character_script_set.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Weather/pulse_kiri_switch.h"
#include "Save/game_data.h"
#include "Yakumono/yakumono_reactions.h"
#include "Yakumono/yakumono_state_update.h"
#include "Yakumono/map_object_records.h"
#include "Math/vector_resize.h"
#include "Math/random_below.h"
#include "Map/spawn_slot.h"
#include "Menu/menu_screens.h"
#include "Player/player_states_and_movement.h"
#include "Player/player.h"
#include "Map/map_point_spawns.h"
#include "Pokemon/pokemon_data.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Map/terrain_params_and_gene_lists.h"
#include "Runtime/memory_clear.h"
#include "Map/scroll_path.h"
#include "Weather/map_weather_layers.h"
#include "Effect/effect_spawn.h"
#include "Effect/emitter_alloc.h"
#include "Math/random.h"
#include "Message/text_printer.h"
#include "Item/item.h"
#include "Mode/mode_mgr_classes.h"

#pragma thumb on
// states of the Kiri layers of MapSpecialMountain and MapSpecialForest2
#define KIRI_STATE_HIDDEN 0
#define KIRI_STATE_SHOWING 1
#define KIRI_STATE_SHOWN 2
#define KIRI_STATE_HIDING 3
#define DRAGON_WIND_STATE_START 0
#define DRAGON_WIND_STATE_CALM 1
#define DRAGON_WIND_STATE_RISE 2
#define DRAGON_WIND_STATE_FULL 3
#define DRAGON_WIND_STATE_FALL 4
#define SENSOR_STATE_OFF 0
#define SENSOR_STATE_STARTING 1
#define SENSOR_STATE_ON 2
#define SENSOR_YAKUMONO_OFF 79
#define SENSOR_YAKUMONO_ON 80
#define MAP_FGM_VOLUME_SCALE_FULL 127
// mission state variables the map specials read and set
#define VARIABLE_MAP_FGM_STOPPED 0x100078
#define VARIABLE_KIRI_WHITE_SHOWN 0x100064
#define VARIABLE_KIRI_BLACK_SHOWN 0x100073
#define VARIABLE_ENEMYBASE_SENSOR_STATE 0x1000f

static const DragonFireTiming gDragonFireTimingTable[9] = {
    {0, 120, 120, 30, 60},   {30, 120, 120, 30, 60},  {60, 120, 120, 30, 60},
    {110, 120, 120, 30, 60}, {140, 120, 120, 30, 60}, {170, 120, 120, 30, 60},
    {220, 120, 120, 30, 60}, {250, 120, 120, 30, 60}, {280, 120, 120, 30, 60},
};

static const SunlightCell gSunlightCellsForestA[2] = {{0x474, 0x288}, {0, 0}};

static const SunlightCell gSunlightCellsForest2A[2] = {{0x80, 0xa4}, {0, 0}};

static const SunlightCell gSunlightCellsForest2G[2] = {{0x1ca, 0xfd}, {0, 0}};

// The middle of the white mist on the tide map, from the map's origin.
static const Vec3 gSeaTideKiriCenter = {0xd8c00, 0, 0x9d200};

// The only row is all zero, so no tide point is built.
static const SeaTidePointRow gSeaTidePointTable[1] = {{0, 0, 0, 0, 0}};

// Every row has a starting frame count of 0, so the starting state is skipped.
static const EnemybaseSensorRow gEnemybaseSensorTable[5] = {
    {0x4000, 0, {0}, 120, 150, 210, 0},
    {0x4001, 0, {0}, 210, 150, 210, 0},
    {0x4002, 1, {0}, 90, 150, 210, 0},
    {0x4003, 0, {0}, 30, 150, 210, 0},
    {0, 0, {0}, 0, 0, 0, 0},
};


inline MapSpecialLaplace::~MapSpecialLaplace() {}

static inline BOOL IsMapWithoutExtras(Map *map) {
    if (map->mParams != NULL) {
        if (map->mParams->mExtrasDisabled != 0) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

// Makes the object that runs the special features of a map and restores what was saved of it.
MapSpecial *CreateMapSpecial(Map *map, SaveData *savedMap) {
    MapSpecial *mapSpecial = NULL;
    switch (map->mMapId) {
        case MAP_DRAGON_B:
            mapSpecial = new MapSpecialDragonWind(map);
            break;
        case MAP_DRAGON_N:
            mapSpecial = new MapSpecialDragonFire(map, GetDragonFireEntriesDragonN(), GetDragonFireEntryCountDragonN());
            break;
        case MAP_VOLCANO_L:
            mapSpecial =
                new MapSpecialDragonFire(map, GetDragonFireEntriesVolcanoL(), GetDragonFireEntryCountVolcanoL());
            break;
        case MAP_FOREST_A:
        case MAP_FOREST2_A:
        case MAP_FOREST2_G:
            mapSpecial = new MapSpecialForestSunlight(map);
            break;
        case MAP_MOUNTAIN_M:
            mapSpecial = new MapSpecialMountain(map);
            break;
        case MAP_FOREST2_H:
            mapSpecial = new MapSpecialForest2(map);
            break;
        case MAP_ENEMYBASE_C:
        case MAP_ENEMYBASE_G:
            mapSpecial = new MapSpecialEnemybaseSensor(map);
            break;
        case MAP_HARBOR_A:
            mapSpecial = new MapSpecialHarbor(map);
            break;
        case MAP_SOUTH_A:
            mapSpecial = new MapSpecialSouth(map);
            break;
        case MAP_WATERWORKS_N:
        case MAP_CAVE2_A:
            mapSpecial = new MapSpecialZero1(map);
            break;
        case MAP_SEA_C:
            mapSpecial = new MapSpecialSeaTide(map);
            break;
        case MAP_SUBMARINE_A:
            mapSpecial = new MapSpecialSubmarine(map, 0, 0x3000, 0);
            break;
        default:
            if (IsMapWithoutExtras(map) == FALSE) {
                mapSpecial = new MapSpecial(map);
            }
            break;
    }
    if (mapSpecial != NULL && savedMap != NULL && savedMap->mMapState.mIsWritten != 0 &&
        savedMap->mMapState.mMapId == map->mMapId) {
        mapSpecial->RestoreState(&savedMap->mMapState.mSpecialState);
    }
    return mapSpecial;
}

MapSpecialFgmPoint::MapSpecialFgmPoint(Map *map, MapFgmPointParams *params, s32 count) {
    s32 i;
    mMap = map;
    mPointCount = count;
    mVolumeScale = MAP_FGM_VOLUME_SCALE_FULL;
    mFgmHandles = new MapFgmHandle[mPointCount];
    mPoints = (MapFgmPoint *) AllocBlock(mPointCount * 0x30);
    for (i = 0; i < mPointCount; i++) {
        MapFgmPointParams *param;
        mFgmHandles[i].SetVolume(0);
        param = &params[i];
        mFgmHandles[i].Play(param->mFgmId);
        Vec3 originForX = map->mOrigin;
        mPoints[i].mX = (param->mX << 9) + originForX.x;
        Vec3 originForZ = map->mOrigin;
        mPoints[i].mZ = (param->mZ << 9) + originForZ.z;
        mPoints[i].mNearExtent = param->mNearExtent << 9;
        mPoints[i].mFarExtent = param->mFarExtent << 9;
        mPoints[i].mNearVolume = param->mNearVolume;
        mPoints[i].mFarVolume = param->mFarVolume;
        mPoints[i].mFgmId = param->mFgmId;
        mPoints[i].mFirstCondition = param->mConditions.mConditions[0];
        mPoints[i].mSecondCondition = param->mConditions.mConditions[1];
    }
}

MapSpecialFgmPoint::~MapSpecialFgmPoint() {
    s32 i;
    for (i = 0; i < mPointCount; i++) {
        mFgmHandles[i].Stop(0);
    }
    delete[] mFgmHandles;
    FreeBlock(mPoints);
}

void MapSpecialFgmPoint::SetVolumeScale(s32 scale) {
    if (scale < 0) {
        scale = 0;
    } else if (scale > MAP_FGM_VOLUME_SCALE_FULL) {
        scale = MAP_FGM_VOLUME_SCALE_FULL;
    }
    mVolumeScale = scale;
}

// Runs each frame: keeps the sounds tied to places on the map playing, with volume set by distance.
void MapSpecialFgmPoint::Update() {
    s32 i;
    s32 stopped = GetVariable(gMissionState, VARIABLE_MAP_FGM_STOPPED) > 0 ? 1 : 0;
    s32 listenerX = mMap->GetLookAt()->x;
    s32 listenerZ = mMap->GetLookAt()->z;
    Vec3 delta;
    s32 noFade;
    delta.z = 0;
    delta.y = 0;
    delta.x = 0;
    delta.y = 0;
    noFade = 0;
    for (i = 0; i < mPointCount; i++) {
        s32 volume;
        s32 distance;
        if (stopped != 0) {
            mFgmHandles[i].Stop(noFade);
            continue;
        }
        if (CheckCondition(gMissionState, &mPoints[i].mFirstCondition) == FALSE) {
            continue;
        }
        if (CheckCondition(gMissionState, &mPoints[i].mSecondCondition) == FALSE) {
            continue;
        }
        if (mFgmHandles[i].IsPlaying() == FALSE) {
            mFgmHandles[i].Play(mPoints[i].mFgmId);
        }
        // A zero coordinate is left out of the distance; with both zero the volume is fixed.
        if (mPoints[i].mX == 0 && mPoints[i].mZ == 0) {
            volume = mPoints[i].mNearVolume;
        } else {
            if (mPoints[i].mZ == 0) {
                distance = mPoints[i].mX - listenerX;
                if (distance < 0) {
                    distance = -distance;
                }
            } else if (mPoints[i].mX == 0) {
                distance = mPoints[i].mZ - listenerZ;
                if (distance < 0) {
                    distance = -distance;
                }
            } else {
                delta.x = mPoints[i].mX - listenerX;
                delta.z = mPoints[i].mZ - listenerZ;
                distance = GetVecLengthXZ(&delta);
            }
            if (distance <= mPoints[i].mNearExtent) {
                volume = mPoints[i].mNearVolume;
            } else if (distance >= mPoints[i].mFarExtent) {
                volume = mPoints[i].mFarVolume;
            } else {
                s32 ratio =
                    DivideFixed(distance - mPoints[i].mNearExtent, mPoints[i].mFarExtent - mPoints[i].mNearExtent);
                volume =
                    ((mPoints[i].mNearVolume << 12) + ratio * (mPoints[i].mFarVolume - mPoints[i].mNearVolume)) >> 12;
            }
        }
        if (mVolumeScale != MAP_FGM_VOLUME_SCALE_FULL) {
            volume = ((volume * mVolumeScale) << 12) / MAP_FGM_VOLUME_SCALE_FULL >> 12;
        }
        if (volume != GetMapFgmVolume(&mFgmHandles[i])) {
            mFgmHandles[i].SetVolume(volume);
        }
    }
}

// Takes the flows and the sound places of the map from the game's tables.
MapSpecial::MapSpecial(Map *map)
    : mDisabled(0), mPaused(0), mSunlightPaused(0), mMap(map), mUnk_0c(7), mUnk_10(7), mFgmPoints(NULL) {
    s32 i;
    MapParams *record;
    EnumInt mapId;
    mapId = (EnumInt) mMap->mMapId;
    record = &gMapMgr->mMapParams[mapId];
    mBaseFlow.x = mBaseFlow.y = mBaseFlow.z = 0;
    mBaseFlowSpeed = 0;
    mBaseFlowMode = 2;
    if (record != NULL) {
        // Degrees to fixed point radians.
        s32 angle = record->mBaseFlowDegrees * 71;
        s32 cosine;
        s32 sine;
        Vec3 direction;
        if (angle < 0) {
            angle += RADIANS_FULL_TURN;
        } else if (angle > RADIANS_FULL_TURN) {
            angle -= RADIANS_FULL_TURN;
        }
        cosine = gSinCosTable[RADIANS_SIN_COS_INDEX(angle < 0 ? -angle : angle) + 1];
        sine = LookupSin(angle);
        SetVec(&direction, -sine, 0, -cosine);
        SetBaseFlowDirection(&direction);
        SetBaseFlowSpeed((record->mBaseFlowSpeed << 9) / 60);
    }
    if (record != NULL) {
        for (i = 0; i < 4; i++) {
            if (record->mFlowKinds[i].mMode == 1) {
                mFlowKinds[i].mMode = 2;
            } else if (record->mFlowKinds[i].mMode == 2) {
                mFlowKinds[i].mMode = 3;
            } else {
                mFlowKinds[i].mMode = 1;
            }
            mFlowKinds[i].mLock = record->mFlowKinds[i].mLock != 0;
            mFlowKinds[i].mCentering = record->mFlowKinds[i].mCentering != 0;
            ResetFlowKindSpeed(i);
        }
    } else {
        for (i = 0; i < 4; i++) {
            mFlowKinds[i].mMode = 2;
            mFlowKinds[i].mLock = FALSE;
            mFlowKinds[i].mCentering = FALSE;
            SetFlowKindSpeed(i, 0);
        }
    }
    MapEnvEntry *source = gMapMgr->mMapEnvs;
    if (source != NULL) {
        MapFgmPointParams params[4];
        for (i = 0; source->mMapId != 0; source++) {
            if (source->mMapId == mMap->mMapId) {
                params[i].mX = source->mX;
                params[i].mZ = source->mZ;
                params[i].mFgmId = source->mFgmId;
                params[i].mNearExtent = source->mNearExtent;
                params[i].mFarExtent = source->mFarExtent;
                params[i].mNearVolume = source->mNearVolume;
                params[i].mFarVolume = source->mFarVolume;
                params[i].mConditions = source->mConditions;
                i++;
                if (i == 4) {
                    break;
                }
            }
        }
        if (i > 0) {
            mFgmPoints = new MapSpecialFgmPoint(map, params, i);
        }
    }
    mScriptFgms[0].mFgmId = 0;
}

MapSpecial::~MapSpecial() {
    if (mFgmPoints != NULL) {
        delete mFgmPoints;
    }
}

void MapSpecial::Update() {
    if (mFgmPoints != NULL) {
        mFgmPoints->Update();
    }
    UpdateScriptFgm();
}

void MapSpecial::ResetFlowKindSpeed(s32 kind) {
    EnumInt mapId = (EnumInt) mMap->mMapId;
    MapParams *record = &gMapMgr->mMapParams[mapId];
    if (record != NULL) {
        SetFlowKindSpeed(kind, (record->mFlowKinds[kind].mSpeed << 9) / 60);
    }
}

void MapSpecial::SaveState(StoredMapSpecial *saved) {
    s32 i;
    saved->mPaused = mPaused;
    saved->mDisabled = mDisabled;
    saved->mSunlightPaused = mSunlightPaused;
    saved->mUnk_08 = mUnk_10;
    saved->mBaseFlowX = mBaseFlow.x;
    saved->mBaseFlowY = mBaseFlow.y;
    saved->mBaseFlowZ = mBaseFlow.z;
    saved->mBaseFlowSpeed = mBaseFlowSpeed;
    saved->mBaseFlowMode = mBaseFlowMode;
    for (i = 0; i < 4; i++) {
        saved->mFlowKinds[i].mSpeed = mFlowKinds[i].mSpeed;
        saved->mFlowKinds[i].mMode = mFlowKinds[i].mMode;
        saved->mFlowKinds[i].mLock = mFlowKinds[i].mLock;
        saved->mFlowKinds[i].mCentering = mFlowKinds[i].mCentering;
    }
    saved->mScriptFgmId = mScriptFgms[0].mFgmId;
}

// Restores the saved fields except mPaused.
void MapSpecial::RestoreState(StoredMapSpecial *saved) {
    s32 i;
    mDisabled = saved->mDisabled;
    mSunlightPaused = saved->mSunlightPaused;
    mUnk_10 = saved->mUnk_08;
    mUnk_0c = mUnk_10;
    mBaseFlow.x = saved->mBaseFlowX;
    mBaseFlow.y = saved->mBaseFlowY;
    mBaseFlow.z = saved->mBaseFlowZ;
    mBaseFlowSpeed = saved->mBaseFlowSpeed;
    mBaseFlowMode = saved->mBaseFlowMode;
    for (i = 0; i < 4; i++) {
        mFlowKinds[i].mSpeed = saved->mFlowKinds[i].mSpeed;
        mFlowKinds[i].mMode = saved->mFlowKinds[i].mMode;
        mFlowKinds[i].mLock = saved->mFlowKinds[i].mLock;
        mFlowKinds[i].mCentering = saved->mFlowKinds[i].mCentering;
    }
    mScriptFgms[0].mFgmId = saved->mScriptFgmId;
}

void MapSpecial::AddScriptFgm(s32 fgmId) {
    s32 i;
    s32 slot;
    for (i = 0; i < 1; i++) {
        if (fgmId == mScriptFgms[i].mFgmId) {
            return;
        }
    }
    for (slot = 0; slot < 1; slot++) {
        if (mScriptFgms[slot].mFgmId == 0) {
            mScriptFgms[slot].mFgmId = fgmId;
            UpdateScriptFgm();
            return;
        }
    }
}

void MapSpecial::StopScriptFgm(s32 fgmId, s32 fadeFrames) {
    if (fgmId != 0) {
        if (fgmId == mScriptFgms[0].mFgmId) {
            mScriptFgms[0].mFgmId = 0;
            mScriptFgms[0].mFgmHandle.Stop(fadeFrames);
        }
    } else if (mScriptFgms[0].mFgmId != 0) {
        mScriptFgms[0].mFgmId = 0;
        mScriptFgms[0].mFgmHandle.Stop(fadeFrames);
    }
}

void MapSpecial::UpdateScriptFgm() {
    if (mMap != NULL) {
        Map *currentMap = gMapMgr->mCurrentMap;
        if (currentMap == NULL) {
            mMap->BindFgmList();
        }
        if (mScriptFgms[0].mFgmId != 0) {
            MapFgmHandle *handle = &mScriptFgms[0].mFgmHandle;
            if (handle->IsPlaying() == FALSE) {
                handle->Play(mScriptFgms[0].mFgmId);
            }
        }
        if (currentMap == NULL) {
            mMap->UnbindFgmList();
        }
    }
}

void MapSpecialDragonWind::ResetWind() {
    mDirectionIndex = 0;
    mState = DRAGON_WIND_STATE_START;
    mStateFrames = 0;
    mWindLevel = 0;
}

MapSpecialDragonWind::MapSpecialDragonWind(Map *map) : MapSpecial(map) {
    Vec3 direction;
    SetVec(&direction, 0x1000, 0, 0);
    SetBaseFlowDirection(&direction);
    SetBaseFlowSpeed(0);
    ResetWind();
}

MapSpecialDragonWind::~MapSpecialDragonWind() {}

void MapSpecialDragonWind::SaveState(StoredMapSpecial *saved) {
    MapSpecial::SaveState(saved);
    saved->mWindState = mState;
    saved->mWindDirectionIndex = mDirectionIndex;
    saved->mWindStateFrames = mStateFrames;
    saved->mWindLevel = mWindLevel;
}

void MapSpecialDragonWind::RestoreState(StoredMapSpecial *saved) {
    MapSpecial::RestoreState(saved);
    mState = saved->mWindState;
    mDirectionIndex = saved->mWindDirectionIndex;
    mStateFrames = saved->mWindStateFrames;
    mWindLevel = saved->mWindLevel;
}

// Runs the gusting wind: builds, holds, dies down, then starts again, mostly from a new direction.
void MapSpecialDragonWind::Update() {
    s32 blowing;
    MapWeatherSet *weather;
    MapSpecial::Update();
    if (mPaused == 0 && mDisabled == 0) {
        blowing = FALSE;
        weather = &mMap->mWeather;
        mStateFrames = mStateFrames + 1;
        switch (mState) {
            case DRAGON_WIND_STATE_START:
                mWindLevel = 0;
                if (mStateFrames == 60) {
                    mState = DRAGON_WIND_STATE_RISE;
                    mStateFrames = 0;
                    blowing = TRUE;
                }
                break;
            case DRAGON_WIND_STATE_RISE:
                if (mStateFrames == 300) {
                    mState = DRAGON_WIND_STATE_FULL;
                    mStateFrames = 0;
                    mWindLevel = 0x1000;
                } else {
                    mWindLevel = (mStateFrames << 12) / 300;
                }
                blowing = TRUE;
                break;
            case DRAGON_WIND_STATE_FULL:
                mWindLevel = 0x1000;
                if (mStateFrames >= 180) {
                    mState = DRAGON_WIND_STATE_FALL;
                    mStateFrames = 0;
                }
                blowing = TRUE;
                break;
            case DRAGON_WIND_STATE_FALL:
                if (mStateFrames >= 300) {
                    mState = DRAGON_WIND_STATE_CALM;
                    mStateFrames = 0;
                    mWindLevel = 0;
                } else {
                    mWindLevel = 0x1000 - (mStateFrames << 12) / 300;
                    blowing = TRUE;
                }
                break;
            case DRAGON_WIND_STATE_CALM:
                if (mStateFrames >= 60) {
                    // Move on through a round of four directions; the fourth step leaves the wind as it was.
                    s32 turn = mDirectionIndex;
                    mDirectionIndex++;
                    if (mDirectionIndex == 4) {
                        mDirectionIndex = 0;
                    }
                    switch (turn) {
                        case 0: {
                            Vec3 direction;
                            SetVec(&direction, 0, 0, 0x1000);
                            if (mMap->mSpecial != NULL) {
                                mMap->mSpecial->SetBaseFlowDirection(&direction);
                            }
                            break;
                        }
                        case 1: {
                            Vec3 direction;
                            SetVec(&direction, -0x1000, 0, 0);
                            if (mMap->mSpecial != NULL) {
                                mMap->mSpecial->SetBaseFlowDirection(&direction);
                            }
                            break;
                        }
                        case 2: {
                            Vec3 direction;
                            SetVec(&direction, 0, 0, -0x1000);
                            if (mMap->mSpecial != NULL) {
                                mMap->mSpecial->SetBaseFlowDirection(&direction);
                            }
                            break;
                        }
                    }
                    mState = DRAGON_WIND_STATE_RISE;
                    mStateFrames = 0;
                    mWindLevel = 0;
                    blowing = TRUE;
                }
                break;
        }
        if (mWindLevel > 0) {
            s32 speed = MUL_FIXED12_ROUNDED(mWindLevel, 0x133);
            if (mMap->mSpecial != NULL) {
                mMap->mSpecial->SetBaseFlowSpeed(speed);
            }
        } else {
            if (mMap->mSpecial != NULL) {
                mMap->mSpecial->SetBaseFlowSpeed(0);
            }
        }
        // Show the wind weather while blowing, turned to the wind's direction.
        if (blowing != 0) {
            s32 x;
            s32 angle;
            if (weather->mKazeOn == 0) {
                SetMapWeatherKaze(weather, TRUE, 0);
            }
            x = GetBaseFlowDirection()->x;
            angle = FX_Atan2(GetBaseFlowDirection()->z, x);
            weather->mKaze.mAngle = angle;
            weather->mKaze.mSin = LookupSin(angle);
            weather->mKaze.mCos = LookupCos(angle);
        } else {
            if (weather->mKazeOn != 0) {
                SetMapWeatherKaze(weather, FALSE, 0);
            }
        }
    }
}

void MapSpecialDragonWind::UpdateWeather() {
    if (mPaused == 0 && mDisabled == 0) {
        MapCamera *camera = gMapMgr->mMainCamera;
        if (camera != NULL) {
            Vec3 flow;
            s32 localSpeed;
            s32 baseSpeed;
            s32 strength;
            const Vec3 &flowAtView = GetBaseFlowVelocity(&GetCameraLookAt(camera));
            flow.x = flowAtView.x;
            flow.y = flowAtView.y;
            flow.z = flowAtView.z;
            localSpeed = VEC_Mag(&flow);
            baseSpeed = GetBaseFlowSpeed();
            if (localSpeed == 0 || baseSpeed == 0) {
                strength = 0;
            } else if (localSpeed >= baseSpeed) {
                strength = 30;
            } else {
                strength = DivideFixed(localSpeed * 30, baseSpeed) >> 12;
            }
            mMap->mWeather.mKaze.mStrength = (strength * mWindLevel) >> 12;
        }
    }
}

Vec3 MapSpecialDragonWind::GetBaseFlowVelocity(const Vec3 *position) {
    Vec3 origin = mMap->mOrigin;
    Vec3 ramped;
    Vec3 still;
    s32 minX = origin.x + 0x24400;
    s32 maxX = origin.x + 0x32000;
    s32 zoneStart = origin.z + 0x19000;
    s32 zoneEnd = origin.z + 0x1e000;
    if (position->x > minX && position->x < maxX) {
        if (position->z < zoneStart) {
            still.z = 0;
            still.y = 0;
            still.x = 0;
            return still;
        }
        if (position->z < zoneEnd) {
            s32 ratio = DivideFixed(position->z - zoneStart, zoneEnd - zoneStart);
            if (ratio < 0) {
                ratio = 0;
            } else if (ratio > 0x1000) {
                ratio = 0x1000;
            }
            ramped = MapSpecial::GetBaseFlowVelocity(position);
            ScaleVec(&ramped, ratio);
            return ramped;
        }
    }
    return MapSpecial::GetBaseFlowVelocity(position);
}

MapSpecialDragonFire::MapSpecialDragonFire(Map *map, const DragonFireEntry *entries, s32 count) : MapSpecial(map) {
    MissionData *mission;
    s32 i;
    s32 recordIndex;
    s32 missionId;
    SetDisabled(TRUE);
    MissionData *const missionData = gMissionData;
    mission = missionData;
    missionId = mission->mMissionId;
    if (missionId >= 0x1000) {
        recordIndex = missionId - 0x1000;
        if (recordIndex < 0) {
            recordIndex = 0;
        }
        missionId = mission->mScenarioList[recordIndex].mMapMissionId;
    }
    if (missionId < 1) {
        SetDisabled(FALSE);
    }
    mEntryCount = count;
    mEntries = entries;
    mEntryHandles = new ClearedCharacterHandle[mEntryCount];
    for (i = 0; i < mEntryCount; i++) {
        SetCharacterHandle(&mEntryHandles[i], FindCharacter(gCharacterMgr, mEntries[i].mSpawnCharacterId));
    }
    for (i = 0; i < 9; i++) {
        mFires[i].mTimer = gDragonFireTimingTable[i].mStartDelayFrameCount;
        mFires[i].mState = 0;
    }
}

MapSpecialDragonFire::~MapSpecialDragonFire() {
    FreeBlock(mEntryHandles);
}

void MapSpecialDragonFire::SaveState(StoredMapSpecial *saved) {
    s32 i;
    MapSpecial::SaveState(saved);
    for (i = 0; i < 9; i++) {
        saved->mFireTimers[i] = mFires[i].mTimer;
        saved->mFireStates[i] = mFires[i].mState;
    }
}

void MapSpecialDragonFire::RestoreState(StoredMapSpecial *saved) {
    s32 i;
    MapSpecial::RestoreState(saved);
    for (i = 0; i < 9; i++) {
        mFires[i].mTimer = saved->mFireTimers[i];
        mFires[i].mState = saved->mFireStates[i];
        ApplyFireState(i);
    }
}

void MapSpecialDragonFire::ApplyFireState(s32 fire) {
    s32 anim = 0;
    Character *noObject = NULL;
    s32 i;
    if (mFires[fire].mState == 1) {
        anim = 2;
    } else if (mFires[fire].mState == 2) {
        anim = 3;
    } else if (mFires[fire].mState == 3) {
        anim = 4;
    } else if (mFires[fire].mState == 4) {
        anim = 5;
    }
    if (anim != 0) {
        for (i = 0; i < mEntryCount; i++) {
            if (fire == mEntries[i].mGroup) {
                if (IsCharacterHandleValid(&mEntryHandles[i]) != FALSE) {
                    CharacterHandle *handle = &mEntryHandles[i];
                    Character *object = handle->GetCharacter();
                    TryStartYakumonoAnim((Yakumono *) object, 1, anim);
                }
            }
        }
    }
}

void MapSpecialDragonFire::Update() {
    s32 i;
    MapSpecial::Update();
    if (mPaused == 0 && mDisabled == 0) {
        for (i = 0; i < 9; i++) {
            if (mFires[i].mTimer > 0) {
                mFires[i].mTimer--;
            } else {
                s32 state = mFires[i].mState + 1;
                if (state == 5) {
                    state = 1;
                }
                mFires[i].mState = state;
                if (mFires[i].mState == 1) {
                    mFires[i].mTimer = gDragonFireTimingTable[i].mState1FrameCount;
                } else if (mFires[i].mState == 2) {
                    mFires[i].mTimer = gDragonFireTimingTable[i].mState2FrameCount;
                } else if (mFires[i].mState == 3) {
                    mFires[i].mTimer = gDragonFireTimingTable[i].mState3FrameCount;
                } else if (mFires[i].mState == 4) {
                    mFires[i].mTimer = gDragonFireTimingTable[i].mState4FrameCount;
                }
                ApplyFireState(i);
            }
        }
    }
}

void MapSpecialDragonFire::UpdateWeather() {}

// Returns the light strength at a position and an offset toward the middle of the spot it stands in.
s32 ComputeSunlightLevel(Vec3 *position, SunlightSpot *spots, s32 count, Vec3 *offset) {
    s32 level = 0;
    s32 i;
    offset->z = 0;
    offset->y = offset->z;
    offset->x = offset->y;
    for (i = 0; i < count; i++) {
        SunlightSpot *spot = &spots[i];
        s32 outer = spot->mOuterExtent;
        s32 inner = spot->mInnerExtent;
        Vec3 toCenter;
        s32 distance;
        toCenter.x = spot->mX;
        toCenter.y = spot->mY;
        toCenter.z = spot->mZ;
        SubtractVec(&toCenter, position);
        distance = VEC_Mag(&toCenter);
        if (distance < outer) {
            if (distance < inner) {
                level = 0x1000;
            } else {
                level = 0x1000 - DivideFixed(distance - inner, outer - inner);
                if (level > 0x1000) {
                    level = 0x1000;
                } else if (level < 0) {
                    level = 0;
                }
            }
            if (distance > 0) {
                s32 ratio = DivideFixed(distance, outer);
                if (ratio > 0x1000) {
                    ratio = 0x1000;
                }
                ResizeVec(&toCenter, ratio * 24);
                offset->x = toCenter.x;
                offset->y = toCenter.y;
                offset->z = toCenter.z;
            }
            break;
        }
    }
    return level;
}

// Places the sunlight spots of this map and shrinks them where neighbours would overlap.
MapSpecialForestSunlight::MapSpecialForestSunlight(Map *map) : MapSpecial(map) {
    const SunlightCell *cells = NULL;
    s32 mapId = mMap->mMapId;
    s32 i;
    s32 first;
    s32 j;
    s32 value;
    if (mapId == MAP_FOREST_A) {
        cells = gSunlightCellsForestA;
    } else if (mapId == MAP_FOREST2_A) {
        cells = gSunlightCellsForest2A;
    } else if (mapId == MAP_FOREST2_G) {
        cells = gSunlightCellsForest2G;
    }
    i = 0;
    mSpotCount = 0;
    for (;;) {
        if (cells[i].mX == 0 && cells[i].mZ == 0) {
            break;
        }
        i++;
        mSpotCount++;
    }
    Vec3 origin = mMap->mOrigin;
    mSpots = (SunlightSpot *) AllocBlock(mSpotCount * 20);
    for (value = 0; value < mSpotCount; value++) {
        mSpots[value].mX = origin.x + (cells[value].mX << 9);
        mSpots[value].mY = 0;
        mSpots[value].mZ = origin.z + (cells[value].mZ << 9);
        mSpots[value].mOuterExtent = 0x18000;
        mSpots[value].mInnerExtent = 0x5000;
    }
    for (first = 0; first < mSpotCount - 1; first++) {
        for (j = first + 1; j < mSpotCount; j++) {
            Vec3 delta;
            Vec3 other;
            s32 gap;
            s32 *center = &mSpots[first].mX;
            s32 *otherCenter;
            delta.x = center[0];
            delta.y = center[1];
            delta.z = center[2];
            otherCenter = &mSpots[j].mX;
            other.x = otherCenter[0];
            other.y = otherCenter[1];
            other.z = otherCenter[2];
            SubtractFromVec(&delta, other);
            gap = VEC_Mag(&delta) - 0x1000;
            if (gap < mSpots[first].mOuterExtent + mSpots[j].mOuterExtent) {
                value = gap / 2;
                if (mSpots[first].mOuterExtent > value) {
                    mSpots[first].mOuterExtent = value;
                }
                if (mSpots[j].mOuterExtent > value) {
                    mSpots[j].mOuterExtent = value;
                }
            }
        }
    }
    for (i = 0; i < mSpotCount; i++) {
        value = mSpots[i].mOuterExtent / 2;
        if (mSpots[i].mInnerExtent > value) {
            mSpots[i].mInnerExtent = value;
        }
    }
}

MapSpecialForestSunlight::~MapSpecialForestSunlight() {
    FreeBlock(mSpots);
}

void MapSpecialForestSunlight::Update() {
    MapSpecial::Update();
}

void MapSpecialForestSunlight::UpdateWeather() {
    if (mSunlightPaused == 0) {
        MapCamera *camera = gMapMgr->mMainCamera;
        MapWeatherLayers *weather = &mMap->mWeather;
        if (camera != NULL && weather != NULL) {
            Vec3 lookAt = GetCameraLookAt(camera);
            Vec3 offset;
            s32 level = ComputeSunlightLevel(&lookAt, mSpots, mSpotCount, &offset);
            SetMapWeatherKomorebiLevel(weather, level);
            SetMapWeatherKomorebiOffset(weather, offset.x >> 12, -(offset.z >> 12));
        }
    }
}

MapSpecialMountain::MapSpecialMountain(Map *map) : MapSpecial(map) {
    if (GetVariable(gMissionState, VARIABLE_KIRI_WHITE_SHOWN) > 0) {
        SetMapWeatherKiriWhiteVisible(&mMap->mWeather, TRUE);
        mState = KIRI_STATE_SHOWN;
    } else {
        SetMapWeatherKiriWhiteVisible(&mMap->mWeather, FALSE);
        mState = KIRI_STATE_HIDDEN;
    }
}

MapSpecialMountain::~MapSpecialMountain() {}

void MapSpecialMountain::ShowKiriWhite(s32 frames) {
    if (mState == KIRI_STATE_HIDDEN) {
        if (frames == 0) {
            mState = KIRI_STATE_SHOWN;
        } else {
            mState = KIRI_STATE_SHOWING;
            mFadeFrameCount = frames;
            mFadeFrames = 0;
        }
        SetMapWeatherKiriWhiteVisible(&mMap->mWeather, TRUE);
        SetVariable(gMissionState, VARIABLE_KIRI_WHITE_SHOWN, 1);
    }
}

void MapSpecialMountain::HideKiriWhite(s32 frames) {
    if (mState == KIRI_STATE_SHOWN) {
        if (frames == 0) {
            mState = KIRI_STATE_HIDDEN;
            SetMapWeatherKiriWhiteVisible(&mMap->mWeather, FALSE);
        } else {
            mState = KIRI_STATE_HIDING;
            mFadeFrameCount = frames;
            mFadeFrames = 0;
        }
        SetVariable(gMissionState, VARIABLE_KIRI_WHITE_SHOWN, 0);
    }
}

void MapSpecialMountain::Update() {
    MapSpecial::Update();
    switch (mState) {
        case KIRI_STATE_HIDING:
            if (mFadeFrames < mFadeFrameCount) {
                mFadeFrames++;
            } else {
                SetMapWeatherKiriWhiteVisible(&mMap->mWeather, FALSE);
                mState = KIRI_STATE_HIDDEN;
            }
            break;
        case KIRI_STATE_SHOWING:
            if (mFadeFrames < mFadeFrameCount) {
                mFadeFrames++;
            } else {
                mState = KIRI_STATE_SHOWN;
            }
            break;
    }
}

void MapSpecialMountain::UpdateWeather() {
    if (gMapMgr->mMainCamera != NULL) {
        s32 level;
        GetCameraLookAt(gMapMgr->mMainCamera);
        if (mState == KIRI_STATE_HIDDEN) {
            level = 0;
        } else if (mState == KIRI_STATE_HIDING) {
            level = 0x1000 - (mFadeFrames << 12) / mFadeFrameCount;
        } else if (mState == KIRI_STATE_SHOWING) {
            level = (mFadeFrames << 12) / mFadeFrameCount;
        } else {
            level = 0x1000;
        }
        SetMapWeatherKiriWhiteLevel(&mMap->mWeather, MUL_FIXED12_ROUNDED(level, 0x1000));
    }
}

MapSpecialForest2::MapSpecialForest2(Map *map) : MapSpecial(map) {
    if (GetVariable(gMissionState, VARIABLE_KIRI_BLACK_SHOWN) > 0) {
        SetMapWeatherKiriBlackVisible(&mMap->mWeather, TRUE);
        mState = KIRI_STATE_SHOWN;
    } else {
        SetMapWeatherKiriBlackVisible(&mMap->mWeather, FALSE);
        mState = KIRI_STATE_HIDDEN;
    }
}

MapSpecialForest2::~MapSpecialForest2() {}

void MapSpecialForest2::ShowKiriBlack(s32 frames) {
    if (mState == KIRI_STATE_HIDDEN) {
        if (frames == 0) {
            mState = KIRI_STATE_SHOWN;
        } else {
            mState = KIRI_STATE_SHOWING;
            mFadeFrameCount = frames;
            mFadeFrames = 0;
        }
        SetMapWeatherKiriBlackVisible(&mMap->mWeather, TRUE);
        SetVariable(gMissionState, VARIABLE_KIRI_BLACK_SHOWN, 1);
    }
}

void MapSpecialForest2::HideKiriBlack(s32 frames) {
    if (mState == KIRI_STATE_SHOWN) {
        if (frames == 0) {
            mState = KIRI_STATE_HIDDEN;
            SetMapWeatherKiriBlackVisible(&mMap->mWeather, FALSE);
        } else {
            mState = KIRI_STATE_HIDING;
            mFadeFrameCount = frames;
            mFadeFrames = 0;
        }
        SetVariable(gMissionState, VARIABLE_KIRI_BLACK_SHOWN, 0);
    }
}

void MapSpecialForest2::Update() {
    MapSpecial::Update();
    switch (mState) {
        case KIRI_STATE_HIDING:
            if (mFadeFrames < mFadeFrameCount) {
                mFadeFrames++;
            } else {
                SetMapWeatherKiriBlackVisible(&mMap->mWeather, FALSE);
                mState = KIRI_STATE_HIDDEN;
            }
            break;
        case KIRI_STATE_SHOWING:
            if (mFadeFrames < mFadeFrameCount) {
                mFadeFrames++;
            } else {
                mState = KIRI_STATE_SHOWN;
            }
            break;
    }
}

void MapSpecialForest2::UpdateWeather() {
    if (gMapMgr->mMainCamera != NULL) {
        s32 level;
        GetCameraLookAt(gMapMgr->mMainCamera);
        if (mState == KIRI_STATE_HIDDEN) {
            level = 0;
        } else if (mState == KIRI_STATE_HIDING) {
            level = 0x1000 - (mFadeFrames << 12) / mFadeFrameCount;
        } else if (mState == KIRI_STATE_SHOWING) {
            level = (mFadeFrames << 12) / mFadeFrameCount;
        } else {
            level = 0x1000;
        }
        SetMapWeatherKiriBlackLevel(&mMap->mWeather, MUL_FIXED12_ROUNDED(level, 0x1000));
    }
}

MapSpecialUnused::MapSpecialUnused(Map *map) : MapSpecial(map) {}

MapSpecialUnused::~MapSpecialUnused() {}

void MapSpecialUnused::NopMapSpecialUnused() {}

MapSpecialEnemybaseSensor::MapSpecialEnemybaseSensor(Map *map) : MapSpecial(map) {
    s32 i;
    mTriggeredSpawnId = -1;
    if (GetVariable(gMissionState, VARIABLE_ENEMYBASE_SENSOR_STATE) == 2) {
        mSensorsDisabled = TRUE;
    } else {
        mSensorsDisabled = FALSE;
    }
    for (i = 0; i < 4; i++) {
        const EnemybaseSensorRow *row = &gEnemybaseSensorTable[i];
        if (row->mSpawnCharacterId != 0) {
            mSensors[i].mTimer = row->mStartDelayFrameCount;
            if (mSensorsDisabled == 0 && row->mStartsOn != 0) {
                mSensors[i].mState = SENSOR_STATE_ON;
            } else {
                mSensors[i].mState = SENSOR_STATE_OFF;
            }
            ApplySensorState(i, mSensors[i].mState);
        }
    }
}

void MapSpecialEnemybaseSensor::SaveState(StoredMapSpecial *saved) {
    s32 i;
    MapSpecial::SaveState(saved);
    saved->mKindValue = mTriggeredSpawnId;
    saved->mKindSecondValue = mSensorsDisabled;
    for (i = 0; i < 4; i++) {
        saved->mKindData[i].mState = mSensors[i].mState;
        saved->mKindData[i].mTimer = mSensors[i].mTimer;
    }
}

void MapSpecialEnemybaseSensor::RestoreState(StoredMapSpecial *saved) {
    s32 i;
    MapSpecial::RestoreState(saved);
    mTriggeredSpawnId = saved->mKindValue;
    mSensorsDisabled = saved->mKindSecondValue;
    for (i = 0; i < 4; i++) {
        mSensors[i].mState = saved->mKindData[i].mState;
        mSensors[i].mTimer = saved->mKindData[i].mTimer;
        ApplySensorState(i, mSensors[i].mState);
    }
}

// Replaces the object with another Yakumono in place, keeping its spawn slot and recording the new id.
Yakumono *MapSpecialEnemybaseSensor::RespawnSensor(Yakumono *object, s32 yakumonoId) {
    MapSpawnMgr *spawnMgr = mMap->mSpawnMgr;
    u16 spawnCharacterId = object->mSpawnCharacterId;
    MapObjectSpawnParams spawn;
    Vec3 *position;
    Yakumono *created;
    YakumonoObjectData *objectData;
    spawn.mObjectId = yakumonoId;
    position = object->GetPosition();
    spawn.mPosition.x = position->x;
    spawn.mPosition.y = position->y;
    spawn.mPosition.z = position->z;
    spawn.mSpawnMapId = mMap->mMapId;
    spawn.mSpawnId = FindSpawnId(spawnMgr, object);
    objectData = FindMapObjectData(gMapObjectRecords, spawn.mSpawnMapId, spawn.mSpawnId);
    if (objectData != NULL && yakumonoId != objectData->mYakumonoId) {
        objectData->mYakumonoId = yakumonoId;
    }
    delete object;
    created = ::new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&spawn, mMap);
    created->mSpawnCharacterId = spawnCharacterId;
    SetSpawnSlotCharacter(spawnMgr, created, spawn.mSpawnId);
    return created;
}

void MapSpecialEnemybaseSensor::ApplySensorState(s32 sensor, s32 state) {
    u16 spawnCharacterId;
    s32 yakumonoId;
    s32 anim;
    Yakumono **listHead;
    Yakumono *next;
    MapSpawnMgr *spawnMgr;
    Yakumono *triggered;
    Yakumono *object;
    spawnMgr = mMap->mSpawnMgr;
    listHead = &mMap->mYakumonoList.mHead;
    triggered = NULL;
    if (mTriggeredSpawnId != -1) {
        triggered = (Yakumono *) GetSpawnedCharacter(spawnMgr, mTriggeredSpawnId);
    }
    spawnCharacterId = gEnemybaseSensorTable[sensor].mSpawnCharacterId;
    object = *listHead;
    while (object != NULL) {
        next = object->mNext;
        if (spawnCharacterId == object->mSpawnCharacterId) {
            if (state == SENSOR_STATE_ON || object == triggered) {
                yakumonoId = SENSOR_YAKUMONO_ON;
                anim = 0;
            } else if (state == SENSOR_STATE_OFF) {
                yakumonoId = SENSOR_YAKUMONO_OFF;
                anim = 0;
            } else if (state == SENSOR_STATE_STARTING) {
                yakumonoId = SENSOR_YAKUMONO_OFF;
                anim = 6;
            }
            if (yakumonoId != object->GetCharacterId()) {
                object = RespawnSensor(object, yakumonoId);
            }
            if (anim != 0) {
                StartYakumonoAnim(object, anim);
            }
        }
        object = next;
    }
}

s32 Yakumono::GetCharacterId() {
    return mYakumonoId;
}

// Runs the base's sensors: switches each on and off on a timer; the player at a live one trips it.
void MapSpecialEnemybaseSensor::Update() {
    s32 found;
    s32 sameSensor;
    u16 spawnCharacterId;
    Yakumono *triggered;
    MapSpawnMgr *spawnMgr;
    MapSpecial::Update();
    triggered = NULL;
    spawnMgr = mMap->mSpawnMgr;
    if (mTriggeredSpawnId != -1) {
        triggered = (Yakumono *) GetSpawnedCharacter(spawnMgr, mTriggeredSpawnId);
    }
    // A cleared alarm turns the tripped sensor back off.
    if (triggered != NULL) {
        if (GetVariable(gMissionState, VARIABLE_ENEMYBASE_SENSOR_STATE) == 0) {
            if (triggered->GetCharacterId() == SENSOR_YAKUMONO_ON) {
                triggered = RespawnSensor(triggered, SENSOR_YAKUMONO_OFF);
            }
        }
    }
    if (mPaused == 0 && mDisabled == 0 && mSensorsDisabled == 0) {
        s32 i;
        s32 zero = 0;
        for (i = 0; i < 4; i++) {
            if (mSensors[i].mTimer > 0) {
                mSensors[i].mTimer--;
            } else {
                // Each sensor cycles through off, a warm-up where the table gives one, and on.
                if (mSensors[i].mState == SENSOR_STATE_OFF) {
                    const EnemybaseSensorRow *row = &gEnemybaseSensorTable[i];
                    u16 startingFrames = row->mStartingFrameCount;
                    if (startingFrames != 0) {
                        mSensors[i].mState = SENSOR_STATE_STARTING;
                        mSensors[i].mTimer = startingFrames;
                    } else {
                        mSensors[i].mState = SENSOR_STATE_ON;
                        mSensors[i].mTimer = row->mOnFrameCount;
                    }
                } else if (mSensors[i].mState == SENSOR_STATE_STARTING) {
                    mSensors[i].mState = SENSOR_STATE_ON;
                    mSensors[i].mTimer = gEnemybaseSensorTable[i].mOnFrameCount;
                } else if (mSensors[i].mState == SENSOR_STATE_ON) {
                    mSensors[i].mState = zero;
                    mSensors[i].mTimer = gEnemybaseSensorTable[i].mOffFrameCount;
                }
                ApplySensorState(i, mSensors[i].mState);
            }
        }
        // While no alarm is up, look for a live sensor within reach of the player.
        if (GetVariable(gMissionState, VARIABLE_ENEMYBASE_SENSOR_STATE) == 0) {
            found = FALSE;
            sameSensor = FALSE;
            Vec3 playerPos = gGameData->mParties[gGameData->mLocalPlayerIndex].mPosition;
            Yakumono **listHead = &mMap->mYakumonoList.mHead;
            s32 sensor = found;
            s32 playerZ = playerPos.z;
            for (; sensor < 4; sensor++) {
                if (mSensors[sensor].mState == SENSOR_STATE_ON) {
                    spawnCharacterId = gEnemybaseSensorTable[sensor].mSpawnCharacterId;
                    Yakumono *object = *listHead;
                    while (object != NULL) {
                        if (spawnCharacterId == object->mSpawnCharacterId &&
                            object->GetCharacterId() == SENSOR_YAKUMONO_ON) {
                            Vec3 *view = object->GetPosition();
                            s32 deltaX = playerPos.x - view->x;
                            s32 deltaZ = playerZ - view->z;
                            s32 isNear;
                            if (deltaX < 0) {
                                deltaX = -deltaX;
                            }
                            if (deltaX < 0x2000 && (deltaZ < 0 ? -deltaZ : deltaZ) < 0x2000) {
                                isNear = TRUE;
                            } else {
                                isNear = zero;
                            }
                            if (isNear != 0) {
                                found = TRUE;
                                if (triggered == object) {
                                    sameSensor = TRUE;
                                    break;
                                }
                                mTriggeredSpawnId = FindSpawnId(spawnMgr, object);
                                break;
                            }
                        }
                        if (triggered == object) {
                            Vec3 *objectPos = object->GetPosition();
                            s32 keptDeltaX = playerPos.x - objectPos->x;
                            s32 keptDeltaZ = playerZ - objectPos->z;
                            s32 isStillNear;
                            if (keptDeltaX < 0) {
                                keptDeltaX = -keptDeltaX;
                            }
                            if (keptDeltaX < 0x2000 && (keptDeltaZ < 0 ? -keptDeltaZ : keptDeltaZ) < 0x2000) {
                                isStillNear = TRUE;
                            } else {
                                isStillNear = FALSE;
                            }
                            if (isStillNear == 0) {
                                mTriggeredSpawnId = -1;
                            }
                        }
                        object = object->mNext;
                    }
                }
                if (found != 0) {
                    break;
                }
            }
            if (found != 0 && sameSensor == 0) {
                SetVariable(gMissionState, VARIABLE_ENEMYBASE_SENSOR_STATE, 1);
            }
        }
    }
}

s32 MapSpecialSeaTide::FindTidePoint(const Vec3 *position) {
    s32 best = 0x7fffffff;
    s32 bestIndex = -1;
    s32 zero = 0;
    s32 i;
    for (i = 0; i < mTidePointCount; i++) {
        Vec3 delta;
        s32 distance;
        SetVec(&delta, mTidePoints[i].mX - position->x, zero, mTidePoints[i].mZ - position->z);
        distance = GetVecLengthXZ(&delta);
        if (distance < best && distance < gSeaTidePointTable[mTidePoints[i].mRowIndex].mExtent) {
            best = distance;
            bestIndex = i;
        }
    }
    return bestIndex;
}

Vec3 MapSpecialSeaTide::GetTidePoint(const Vec3 *position) {
    s32 i = FindTidePoint(position);
    Vec3 point;
    if (i == -1) {
        return *position;
    }
    SetVec(&point, mTidePoints[i].mX, 0, mTidePoints[i].mZ);
    return point;
}

// Places the tide points of the map and picks the kind of tide.
MapSpecialSeaTide::MapSpecialSeaTide(Map *map) : MapSpecial(map) {
    s32 freeMode = gMissionState->mIsFreeMode;
    s32 rows = 0;
    EnumInt i;
    EnumInt j;
    s32 k;
    for (i = ENUM_INT_ZERO; (u32) i < 1; i = (EnumInt) (i + 1)) {
        const SeaTidePointRow *row = &gSeaTidePointTable[i];
        if (row->mSkippedInFreeMode == 0 || freeMode == 0) {
            if (row->mX != 0 || row->mZ != 0) {
                rows++;
            }
        }
    }
    mTidePointCount = rows;
    if (mTidePointCount > 0) {
        mTidePoints = (SeaTidePoint *) AllocBlock(mTidePointCount * 12);
        k = 0;
        for (j = ENUM_INT_ZERO; (u32) j < 1; j = (EnumInt) (j + 1)) {
            const SeaTidePointRow *source = &gSeaTidePointTable[j];
            if (source->mSkippedInFreeMode == 0 || freeMode == 0) {
                s32 x = source->mX;
                if (x != 0 || source->mZ != 0) {
                    Vec3 originForX = map->mOrigin;
                    mTidePoints[k].mX = (x << 9) + originForX.x;
                    Vec3 originForZ = map->mOrigin;
                    mTidePoints[k].mZ = (source->mZ << 9) + originForZ.z;
                    mTidePoints[k].mRowIndex = j;
                    k++;
                }
            }
        }
    } else {
        mTidePoints = NULL;
    }
    // Only a free mode contest picks the kind at random.
    if (freeMode != 0 && map->mIsCompe != 0) {
        mTideKind = RandomBelow(&gMapMgr->mRandom, 3);
    } else {
        mTideKind = 1;
    }
    SetMapWeatherKiriWhiteVisible(&mMap->mWeather, TRUE);
}

MapSpecialSeaTide::~MapSpecialSeaTide() {
    if (mTidePoints != NULL) {
        FreeBlock(mTidePoints);
    }
}

void MapSpecialSeaTide::Update() {
    s32 i;
    MapSpecial::Update();
    if (mPaused == 0 && mDisabled == 0) {
        s32 playerCount = gGameData->mPlayerCount;
        i = 0;
        for (; i < playerCount; i++) {
            Party *party = &gGameData->mParties[i];
            s32 point = FindTidePoint(&party->mPosition);
            if (point != -1) {
                EnumInt mapId = (EnumInt) mMap->mMapId;
                gModeMgr->RequestMapChangeByName(i, mapId,
                                                 gSeaTidePointTable[mTidePoints[point].mRowIndex].mDestPointName, 0x68);
                break;
            }
        }
    }
}

// The white kiri thickens as the view nears the sea tide point: full close by, none far off.
void MapSpecialSeaTide::UpdateWeather() {
    if (gMapMgr->mMainCamera != NULL) {
        const Vec3 &lookAt = GetCameraLookAt(gMapMgr->mMainCamera);
        Map *map = mMap;
        Vec3 delta;
        delta = lookAt;
        Vec3 offset = gSeaTideKiriCenter;
        Vec3 origin;
        Vec3 originCopy = map->mOrigin;
        origin = originCopy;
        s32 distance;
        s32 level;
        SubtractFromVec(&delta, origin);
        SubtractVecCopy(&delta, offset);
        distance = GetVecLengthXZ(&delta);
        if (distance < 0x8000) {
            level = 0x1000;
        } else if (distance > 0x40000) {
            level = 0;
        } else {
            level = 0x1000 - DivideFixed(distance - 0x8000, 0x38000);
            level = MUL_FIXED12_ROUNDED(level, 0x1000);
            if (level > 0x1000) {
                level = 0x1000;
            } else if (level < 0) {
                level = 0;
            }
        }
        SetMapWeatherKiriWhiteLevel(&mMap->mWeather, level);
    }
}

Pokemon *SpawnOrMoveLaplace(Map *map, Vec3 *position) {
    Pokemon *laplace = NULL;
    Pokemon *object;
    for (object = map->GetPokemonList()->mFirst; object != NULL; object = object->mNext) {
        if (object->GetCharacterId() == SPECIES_LAPLACE) {
            laplace = object;
            break;
        }
    }
    if (laplace == NULL) {
        PokemonSpawnParams spawn;
        spawn.mSpecies = SPECIES_LAPLACE;
        spawn.mKind = POKEMON_KIND_FIELD;
        spawn.mPokemonFlags = 0;
        spawn.mPosition.mVec.x = position->x;
        spawn.mPosition.mVec.y = position->y;
        spawn.mPosition.mVec.z = position->z;
        spawn.mHeading = RADIANS_HALF_TURN;
        spawn.mUnk_1c = 0;
        spawn.mUnk_20 = 1;
        spawn.mSpawnMapId = map->mMapId;
        spawn.mSpawnId = -1;
        spawn.mPartyIndex = 1;
        spawn.mSourcePokemon = NULL;
        spawn.mUnk_2a = 0;
        laplace = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&spawn, map);
    } else {
        laplace->SetPosition(position);
    }
    laplace->mDisabled = TRUE;
    laplace->mCharacterFlags |= 0x80000;
    laplace->mTalkMessageId = 0x12e0025;
    SetCharacterScript(gCharacterMgr, laplace, CHARACTER_SCRIPT_RANDOM_DIR);
    return laplace;
}

MapSpecialLaplace::MapSpecialLaplace(Map *map, s32 entryIndex) {
    if (GetPartyRideKind(&(*(GameData **) &gGameData)->mParties[gGameData->mLocalPlayerIndex]) !=
        PLAYER_RIDE_KIND_LAPLACE) {
        Vec3 position = GetMapCollEntryCenter(map, entryIndex);
        position.x += 0x6000;
        SpawnOrMoveLaplace(map, &position);
    }
}

Yakumono *SpawnZero1Yakumono(Map *map, Vec3 *position) {
    MapObjectSpawnParams spawn;
    Yakumono *object;
    spawn.mObjectId = YAKUMONO_BGMOGU_PUKA;
    spawn.mPosition.x = position->x;
    spawn.mPosition.y = position->y;
    spawn.mPosition.z = position->z;
    spawn.mSpawnMapId = 0;
    spawn.mSpawnId = -1;
    object = new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&spawn, map);
    object->mDisabled = TRUE;
    object->mCharacterFlags |= 0x80000;
    object->mCharacterFlags |= CHARACTER_FLAG_NOT_SHOWN_ON_MAP;
    object->mTalkMessageId = 0x12e002b;
    SetCharacterScript(gCharacterMgr, object, CHARACTER_SCRIPT_RANDOM_DIR);
    return object;
}

MapSpecialZero1::MapSpecialZero1(Map *map) : MapSpecial(map) {
    mYakumonoHandle.mCharacter = 0;
    if (mMap->mMapId == MAP_SOUTH_A) {
        FindOrSpawnYakumono();
    }
}

static inline BOOL ShouldSpawnZero1Yakumono() {
    return GetVariable(gMissionState, 0x100002) > 0;
}

Character *MapSpecialZero1::FindOrSpawnYakumono() {
    if (IsCharacterHandleValid(&mYakumonoHandle) != FALSE) {
        return mYakumonoHandle.GetCharacter();
    }
    if (ShouldSpawnZero1Yakumono()) {
        Vec3 place;
        Vec3 origin = mMap->mOrigin;
        place.x = origin.x;
        place.y = origin.y;
        place.z = origin.z;
        Character *object;
        if (mMap->mMapId == MAP_SOUTH_A) {
            place.x += 0x44000;
            place.z += 0x75000;
        } else if (mMap->mMapId == MAP_CAVE2_A) {
            place.x += 0x1f000;
            place.z += 0x49800;
        } else if (mMap->mMapId == MAP_WATERWORKS_N) {
            place.x += 0x2e400;
            place.z += 0x12800;
        } else {
            return NULL;
        }
        object = SpawnZero1Yakumono(mMap, &place);
        SetCharacterHandle(&mYakumonoHandle, object);
        return object;
    }
    return NULL;
}

MapSpecialHarbor::MapSpecialHarbor(Map *map) : MapSpecial(map), MapSpecialLaplace(map, 5) {}

void MapSpecialHarbor::Update() {
    MapSpecial::Update();
}

MapSpecialSouth::MapSpecialSouth(Map *map) : MapSpecialZero1(map), MapSpecialLaplace(map, 1) {}

MapSpecialScroll::MapSpecialScroll(Map *map, s32 rootIndex, s32 speed) : MapSpecial(map) {
    mScrolling = FALSE;
    mPath = new ScrollPath(map);
    StartPath(rootIndex);
    UpdatePathPosition();
    mScrollSpeed = speed;
    mScrolling = TRUE;
    mScrollDistance = 0;
}

MapSpecialScroll::~MapSpecialScroll() {
    delete mPath;
}

void MapSpecialScroll::SaveState(StoredMapSpecial *saved) {
    MapSpecial::SaveState(saved);
    saved->mScrollingOrKiriZentaiOn = mScrolling;
    saved->mKindData[0].mState = mScrollSpeed;
    saved->mKindData[0].mTimer = mScrollDistance;
    saved->mKindData[1].mState = mPathPosition.x;
    saved->mKindData[1].mTimer = mPathPosition.y;
    saved->mKindData[2].mState = mPathPosition.z;
}

void MapSpecialScroll::RestoreState(StoredMapSpecial *saved) {
    MapSpecial::RestoreState(saved);
    mScrolling = saved->mScrollingOrKiriZentaiOn;
    mScrollSpeed = saved->mKindData[0].mState;
    mScrollDistance = saved->mKindData[0].mTimer;
    mPathPosition.x = saved->mKindData[1].mState;
    mPathPosition.y = saved->mKindData[1].mTimer;
    mPathPosition.z = saved->mKindData[2].mState;
}

BOOL MapSpecialScroll::TryFollowWithCamera(MapCamera *camera, s32 frames) {
    if (mScrolling != 0) {
        mPath->AdvanceScrollPath(mScrollDistance);
        UpdatePathPosition();
        camera->FollowPoint(&mPathPosition, frames);
        return TRUE;
    }
    return FALSE;
}

void MapSpecialScroll::SpeedUpScroll(s32 steps) {
    mScrollSpeed = mScrollSpeed + (steps << 11);
    if (mScrollSpeed > 0x3000) {
        mScrollSpeed = 0x3000;
    }
}

void MapSpecialScroll::SlowDownScroll(s32 steps) {
    mScrollSpeed = mScrollSpeed - (steps << 11);
    if (mScrollSpeed < 0x1000) {
        mScrollSpeed = 0x1000;
    }
}

void MapSpecialScroll::StartPath(s32 rootIndex) {
    ScrollPath *path = mPath;
    path->mRootIndex = rootIndex;
    path->mNode = path->mPathSet->mRoots[path->mRootIndex];
    path->mPoints = path->mNode->mPoints;
    path->mFlags = 0;
    path->mPosition.x = path->mPoints->mX;
    path->mPosition.y = path->mPoints->mY;
    path->mPosition.z = 0;
}

void MapSpecialScroll::UpdatePathPosition() {
    Vec3 point = mMap->mOrigin;
    Vec3 pathPos = *mPath->ComputeScrollPathPosition();
    Vec3 focus;
    Vec3 originCopy;
    Party *party;
    point.x += pathPos.x;
    point.z += pathPos.y;
    mPathPosition.x = point.x;
    mPathPosition.y = point.y;
    mPathPosition.z = point.z;
    party = &gGameData->mParties[gGameData->mLocalPlayerIndex];
    Vec3 *partyPos = &party->mPosition;
    focus.x = party->mPosition.x;
    focus.y = partyPos->y;
    focus.z = partyPos->z;
    Vec3 origin = mMap->mOrigin;
    originCopy.x = origin.x;
    originCopy.y = origin.y;
    originCopy.z = origin.z;
    SubtractFromVec(&focus, originCopy);
    mPath->SetScrollPathFocus(&focus);
}

void MapSpecialScroll::Update() {
    MapSpecial::Update();
    if (mPaused == 0 && mDisabled == 0 && mScrolling != 0) {
        mScrollDistance = mScrollDistance + mScrollSpeed;
        mPath->AdvanceScrollPath(mScrollDistance);
        UpdatePathPosition();
        if ((mPath->mFlags & SCROLL_PATH_FINISHED) != 0) {
            mScrolling = FALSE;
        }
    }
}

void MapSpecialScroll::UpdateWeather() {}

MapSpecialSubmarine::MapSpecialSubmarine(Map *map, s32 rootIndex, s32 speed, u8 kiriOn)
    : MapSpecialScroll(map, rootIndex, speed) {
    MapBg *firstBg;
    MapBg *secondBg;
    mKiriZentaiOn = kiriOn;
    mUnk_a0 = 0x1000;
    mEffectTimer = 0;
    firstBg = map->mMapBg;
    secondBg = map->mSecondMapBg;
    if (firstBg != NULL) {
        firstBg->mWaveAmplitude = 8;
        firstBg->mWaveFrequencyShift = 2;
        firstBg->mWaveSpeed = 1;
    }
    if (secondBg != NULL) {
        secondBg->mWaveAmplitude = 8;
        secondBg->mWaveFrequencyShift = 2;
        secondBg->mWaveSpeed = 1;
    }
    if (kiriOn != 0) {
        MapWeatherSet *weather = &mMap->mWeather;
        weather->mKiriZentaiOn = TRUE;
        ShowMapWeatherKiriZentai(&weather->mKiriZentai);
    }
}

void MapSpecialSubmarine::SaveState(StoredMapSpecial *saved) {
    MapSpecialScroll::SaveState(saved);
    saved->mScrollingOrKiriZentaiOn = mKiriZentaiOn;
    saved->mKindData[0].mState = mUnk_a0;
}

void MapSpecialSubmarine::RestoreState(StoredMapSpecial *saved) {
    MapSpecialScroll::RestoreState(saved);
    mKiriZentaiOn = saved->mScrollingOrKiriZentaiOn;
    mUnk_a0 = saved->mKindData[0].mState;
    u8 kiriOn = mKiriZentaiOn;
    MapWeatherSet *weather = &mMap->mWeather;
    weather->mKiriZentaiOn = kiriOn;
    if (kiriOn != 0) {
        ShowMapWeatherKiriZentai(&weather->mKiriZentai);
    } else {
        HideMapWeatherKiriZentai(&weather->mKiriZentai);
    }
}

void MapSpecialSubmarine::Update() {
    Vec3 position;
    EffectHandle effect;
    MapSpecial::Update();
    MapSpecialScroll::Update();
    if (mPaused == 0 && mDisabled == 0) {
        if (mEffectTimer > 0) {
            mEffectTimer = mEffectTimer - 1;
        } else {
            Vec3 *listener = mMap->GetLookAt();
            s32 x;
            s32 y;
            position.x = listener->x;
            position.y = listener->y;
            position.z = listener->z;
            x = RandomSigned(&gMapMgr->mRandom, 0x100);
            y = RandomSigned(&gMapMgr->mRandom, 0xc0);
            position.x += x << 9;
            position.z += y << 9;
            SetEffectHandle(&effect, SpawnEffect(&mMap->mEffectMgr, 0x143, 0, &position, 0, 0, 0xffff, 0, 0, 6));
            mEffectTimer = 30;
        }
    }
}

void MapSpecialSubmarine::UpdateWeather() {
    MapSpecialScroll::UpdateWeather();
}
