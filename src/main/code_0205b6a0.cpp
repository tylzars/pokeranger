#include "main/code_0201c424.h"
#include "main/code_0205b6a0.h"
#include "main/code_0205a898.h"
#include "main/code_02003260.h"
#include "main/code_02007818.h"
#include "main/code_0201c184.h"
#include "main/code_0201c21c.h"
#include "main/code_02040018.h"
#include "main/code_02048acc.h"
#include "main/code_02053a20.h"
#include "main/code_02053f40.h"
#include "main/code_02058828.h"
#include "main/code_02006e80.h"
#include "main/code_0205f6f8.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_020dac8c.h"
#include "fixed_vector_math_4.h"
#include "code_020c1734.h"
#include "code_020c1b28.h"
#include "main/code_02047210.h"
#include "main/code_0205e7d4.h"
#include "main/code_0205e7e0.h"
#include "main/code_0201a654.h"
#include "main/code_020027b8.h"
#include "main/code_02003e88.h"
#include "main/code_02002770.h"
#include "main/code_0202cb30.h"
#include "main/code_020346f0.h"
#include "main/code_0205f738.h"
#include "main/code_020148d4.h"
#include "main/code_02091280.h"
#include "main/code_02092d04.h"
#include "main/code_02095958.h"
#include "main/code_020b12fc.h"
#include "main/code_020b2bd4.h"
#include "main/code_02059db8.h"
#include "main/code_0206fd84.h"
#include "main/code_02007bc4.h"
#include "main/code_0200f410.h"
#include "main/code_02002e90.h"
#include "main/code_0202c42c.h"
#include "main/code_0204307c.h"
#include "main/code_0205611c.h"
#include "main/code_020d93b4.h"
#include "main/code_0205ed84.h"
#include "main/code_0205f778.h"
#include "main/code_0206a390.h"
#include "main/code_0206a318.h"
#include "main/code_020b2bb8.h"
#include "main/code_02096248.h"
#include "main/code_020af688.h"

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

static const SunlightCell gSunlightCellsMap262[2] = {{0x1ca, 0xfd}, {0, 0}};

static const SunlightCell gSunlightCellsMap29[2] = {{0x474, 0x288}, {0, 0}};

static const SunlightCell gSunlightCellsMap74[2] = {{0x80, 0xa4}, {0, 0}};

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

static const DragonFireTiming gDragonFireTimingTable[9] = {
    {0, 120, 120, 30, 60},   {30, 120, 120, 30, 60},  {60, 120, 120, 30, 60},
    {110, 120, 120, 30, 60}, {140, 120, 120, 30, 60}, {170, 120, 120, 30, 60},
    {220, 120, 120, 30, 60}, {250, 120, 120, 30, 60}, {280, 120, 120, 30, 60},
};

enum Unk0205dbd4F { Unk0205dbd4F_0 };

inline MapFgmHandle::MapFgmHandle() {
    mList = NULL;
    mPrevHandle = 0;
    mNextHandle = NULL;
    mVolume = 0x7f;
}

inline MapFgmHandle::~MapFgmHandle() {
    RemoveMapFgmHandleFromList(this);
}

inline MapSpecialLaplace::~MapSpecialLaplace() {}

static inline s32 func_0205e488_inline(Map *map) {
    if (map->mParams != NULL) {
        if (map->mParams->mExtrasDisabled != 0) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

MapSpecial *CreateMapSpecial(Map *map, Unk020519ccB *savedMap) {
    MapSpecial *mapSpecial = NULL;
    switch (map->mMapId) {
        case 80:
            mapSpecial = new MapSpecialDragonWind(map);
            break;
        case 106:
            mapSpecial = new MapSpecialDragonFire(map, GetDragonFireEntries106(), GetDragonFireEntryCount106());
            break;
        case 71:
            mapSpecial = new MapSpecialDragonFire(map, GetDragonFireEntries71(), GetDragonFireEntryCount71());
            break;
        case 29:
        case 74:
        case 262:
            mapSpecial = new MapSpecialForestSunlight(map);
            break;
        case 136:
            mapSpecial = new MapSpecialMountain(map);
            break;
        case 263:
            mapSpecial = new MapSpecialForest2(map);
            break;
        case 158:
        case 162:
            mapSpecial = new MapSpecialEnemybaseSensor(map);
            break;
        case 45:
            mapSpecial = new MapSpecialHarbor(map);
            break;
        case 100:
            mapSpecial = new MapSpecialSouth(map);
            break;
        case 28:
        case 48:
            mapSpecial = new MapSpecialZero1(map);
            break;
        case 259:
            mapSpecial = new MapSpecialSeaTide(map);
            break;
        case 204:
            mapSpecial = new MapSpecialSubmarine(map, 0, 0x3000, 0);
            break;
        default:
            if (func_0205e488_inline(map) == 0) {
                mapSpecial = new MapSpecial(map);
            }
            break;
    }
    if (mapSpecial != NULL && savedMap != NULL && savedMap->mIsMapStateWritten != 0 &&
        savedMap->mMapId == map->mMapId) {
        mapSpecial->RestoreState(&savedMap->mSpecialState);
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
        mPoints[i].mFirstCondition = param->mConditions.mUnk_00[0];
        mPoints[i].mSecondCondition = param->mConditions.mUnk_00[1];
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
        if (CheckCondition(gMissionState, &mPoints[i].mFirstCondition) == 0) {
            continue;
        }
        if (CheckCondition(gMissionState, &mPoints[i].mSecondCondition) == 0) {
            continue;
        }
        if (mFgmHandles[i].IsPlaying() == 0) {
            mFgmHandles[i].Play(mPoints[i].mFgmId);
        }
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

MapSpecial::MapSpecial(Map *map)
    : mDisabled(0), mPaused(0), mSunlightPaused(0), mMap(map), mUnk_0c(7), mUnk_10(7), mFgmPoints(NULL) {
    s32 i;
    MapParams *record;
    Unk0205dbd4F mapId;
    mapId = (Unk0205dbd4F) mMap->mMapId;
    record = &gMapMgr->mMapParams[mapId];
    mBaseFlowX.x = mBaseFlowX.y = mBaseFlowX.z = 0;
    mBaseFlowSpeed = 0;
    mBaseFlowMode = 2;
    if (record != NULL) {
        s32 angle = record->mBaseFlowDegrees * 71;
        s32 cosine;
        s32 sine;
        Vec3 direction;
        if (angle < 0) {
            angle += 0x6488;
        } else if (angle > 0x6488) {
            angle -= 0x6488;
        }
        cosine = gSinCosTable[((((angle < 0 ? -angle : angle) << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
        if (angle >= 0) {
            sine = gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            sine = -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        SetVec(&direction, -sine, 0, -cosine);
        SetBaseFlowDirection(&direction);
        SetBaseFlowSpeed((record->mBaseFlowSpeed << 9) / 60);
    }
    if (record != NULL) {
        for (i = 0; i < 4; i++) {
            if (record->mFlowKinds[i].mMode == 1) {
                mFlowKinds[i].mUnk_04 = 2;
            } else if (record->mFlowKinds[i].mMode == 2) {
                mFlowKinds[i].mUnk_04 = 3;
            } else {
                mFlowKinds[i].mUnk_04 = 1;
            }
            mFlowKinds[i].mUnk_08 = record->mFlowKinds[i].mLock != 0;
            mFlowKinds[i].mUnk_09 = record->mFlowKinds[i].mCentering != 0;
            ResetFlowKindSpeed(i);
        }
    } else {
        for (i = 0; i < 4; i++) {
            mFlowKinds[i].mUnk_04 = 2;
            mFlowKinds[i].mUnk_08 = FALSE;
            mFlowKinds[i].mUnk_09 = FALSE;
            SetFlowKindSpeed(i, 0);
        }
    }
    Unk02048accN *source = gMapMgr->mMapEnvs;
    if (source != NULL) {
        MapFgmPointParams params[4];
        for (i = 0; source->mUnk_00 != 0; source++) {
            if (source->mUnk_00 == mMap->mMapId) {
                params[i].mX = source->mUnk_04;
                params[i].mZ = source->mUnk_06;
                params[i].mFgmId = source->mUnk_08;
                params[i].mNearExtent = source->mUnk_0c;
                params[i].mFarExtent = source->mUnk_0e;
                params[i].mNearVolume = source->mUnk_10;
                params[i].mFarVolume = source->mUnk_12;
                params[i].mConditions = source->mUnk_14;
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
    Unk0205dbd4F mapId = (Unk0205dbd4F) mMap->mMapId;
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
    saved->mBaseFlowX = mBaseFlowX.x;
    saved->mBaseFlowY = mBaseFlowX.y;
    saved->mBaseFlowZ = mBaseFlowX.z;
    saved->mBaseFlowSpeed = mBaseFlowSpeed;
    saved->mBaseFlowMode = mBaseFlowMode;
    for (i = 0; i < 4; i++) {
        saved->mFlowKinds[i].mUnk_00 = mFlowKinds[i].mUnk_00;
        saved->mFlowKinds[i].mUnk_04 = mFlowKinds[i].mUnk_04;
        saved->mFlowKinds[i].mUnk_08 = mFlowKinds[i].mUnk_08;
        saved->mFlowKinds[i].mUnk_09 = mFlowKinds[i].mUnk_09;
    }
    saved->mScriptFgmId = mScriptFgms[0].mFgmId;
}

void MapSpecial::RestoreState(StoredMapSpecial *saved) {
    s32 i;
    mDisabled = saved->mDisabled;
    mSunlightPaused = saved->mSunlightPaused;
    mUnk_10 = saved->mUnk_08;
    mUnk_0c = mUnk_10;
    mBaseFlowX.x = saved->mBaseFlowX;
    mBaseFlowX.y = saved->mBaseFlowY;
    mBaseFlowX.z = saved->mBaseFlowZ;
    mBaseFlowSpeed = saved->mBaseFlowSpeed;
    mBaseFlowMode = saved->mBaseFlowMode;
    for (i = 0; i < 4; i++) {
        mFlowKinds[i].mUnk_00 = saved->mFlowKinds[i].mUnk_00;
        mFlowKinds[i].mUnk_04 = saved->mFlowKinds[i].mUnk_04;
        mFlowKinds[i].mUnk_08 = saved->mFlowKinds[i].mUnk_08;
        mFlowKinds[i].mUnk_09 = saved->mFlowKinds[i].mUnk_09;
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
            (&mScriptFgms[0].mFgmHandle)->Stop(fadeFrames);
        }
    } else if (mScriptFgms[0].mFgmId != 0) {
        mScriptFgms[0].mFgmId = 0;
        (&mScriptFgms[0].mFgmHandle)->Stop(fadeFrames);
    }
}

void MapSpecial::UpdateScriptFgm() {
    if (mMap != NULL) {
        s32 g = (s32) gMapMgr->mCurrentMap;
        if (g == 0) {
            mMap->BindFgmList();
        }
        if (mScriptFgms[0].mFgmId != 0) {
            MapFgmHandle *handle = &mScriptFgms[0].mFgmHandle;
            if (handle->IsPlaying() == 0) {
                handle->Play(mScriptFgms[0].mFgmId);
            }
        }
        if (g == 0) {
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
    saved->mKindValue = mState;
    ((u16 *) saved)[0x29] = mDirectionIndex;
    ((u16 *) saved)[0x2c] = mStateFrames;
    saved->mKindData[0].mUnk_00 = mWindLevel;
}

void MapSpecialDragonWind::RestoreState(StoredMapSpecial *saved) {
    MapSpecial::RestoreState(saved);
    mState = ((u16 *) saved)[0x28];
    mDirectionIndex = ((u16 *) saved)[0x29];
    mStateFrames = ((u16 *) saved)[0x2c];
    mWindLevel = saved->mKindData[0].mUnk_00;
}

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
                    s32 turn = mDirectionIndex;
                    mDirectionIndex++;
                    if (mDirectionIndex == 4) {
                        mDirectionIndex = 0;
                    }
                    switch (turn) {
                        case 0: {
                            Vec3 v;
                            SetVec(&v, 0, 0, 0x1000);
                            if (mMap->mSpecial != NULL) {
                                mMap->mSpecial->SetBaseFlowDirection(&v);
                            }
                            break;
                        }
                        case 1: {
                            Vec3 v;
                            SetVec(&v, -0x1000, 0, 0);
                            if (mMap->mSpecial != NULL) {
                                mMap->mSpecial->SetBaseFlowDirection(&v);
                            }
                            break;
                        }
                        case 2: {
                            Vec3 v;
                            SetVec(&v, 0, 0, -0x1000);
                            if (mMap->mSpecial != NULL) {
                                mMap->mSpecial->SetBaseFlowDirection(&v);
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
            s32 speed = ((s64) mWindLevel * 0x133 + 0x800) >> 12;
            if (mMap->mSpecial != NULL) {
                mMap->mSpecial->SetBaseFlowSpeed(speed);
            }
        } else {
            if (mMap->mSpecial != NULL) {
                mMap->mSpecial->SetBaseFlowSpeed(0);
            }
        }
        if (blowing != 0) {
            s32 x;
            s32 angle;
            if (weather->mKazeOn == 0) {
                SetMapWeatherKaze(weather, TRUE, 0);
            }
            x = GetBaseFlowDirection()->x;
            angle = FX_Atan2(GetBaseFlowDirection()->z, x);
            weather->mKaze.mAngle = angle;
            weather->mKaze.mSin = angle >= 0 ? gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2]
                                             : -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
            if (angle < 0) {
                angle = -angle;
            }
            weather->mKaze.mCos = gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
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
    Vec3 copy;
    Vec3 flow;
    Vec3 fullFlow;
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
            fullFlow.x = mBaseFlowX.x;
            fullFlow.y = mBaseFlowX.y;
            fullFlow.z = mBaseFlowX.z;
            ScaleVec(&fullFlow, mBaseFlowSpeed);
            *(Unk02040480A *) &copy = *(Unk02040480A *) &fullFlow;
            ramped.x = copy.x;
            ramped.y = copy.y;
            ramped.z = copy.z;
            ScaleVec(&ramped, ratio);
            return ramped;
        }
    }
    flow.x = mBaseFlowX.x;
    flow.y = mBaseFlowX.y;
    flow.z = mBaseFlowX.z;
    ScaleVec(&flow, mBaseFlowSpeed);
    return flow;
}

MapSpecialDragonFire::MapSpecialDragonFire(Map *map, const DragonFireEntry *entries, s32 count) : MapSpecial(map) {
    Unk020f18b4 *mission;
    s32 i;
    s32 recordIndex;
    s32 missionId;
    SetDisabled(TRUE);
    Unk020f18b4 *const missionData = gMissionData;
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
    mEntryHandles =
        (CharacterHandle *) __cxa_vec_new(mEntryCount, 8, 0, (void (*)(void *)) ConstructCharacterHandle, NULL);
    for (i = 0; i < mEntryCount; i++) {
        SetCharacterHandle(&mEntryHandles[i], FindCharacter(gCharacterMgr, mEntries[i].mCharacterId));
    }
    for (i = 0; i < 9; i++) {
        mFires[i].mUnk_04 = gDragonFireTimingTable[i].mStartDelayFrameCount;
        mFires[i].mUnk_00 = 0;
    }
}

MapSpecialDragonFire::~MapSpecialDragonFire() {
    FreeBlock(mEntryHandles);
}

void MapSpecialDragonFire::SaveState(StoredMapSpecial *saved) {
    s32 i;
    MapSpecial::SaveState(saved);
    for (i = 0; i < 9; i++) {
        u8 *fire = (u8 *) this + i * 8;
        u8 *slot = (u8 *) saved + i * 2;
        *(u16 *) (slot + 0x50) = *(s32 *) (fire + 0x90);
        *(u16 *) (slot + 0x56) = *(s32 *) (fire + 0x8c);
    }
}

void MapSpecialDragonFire::RestoreState(StoredMapSpecial *saved) {
    s32 i;
    MapSpecial::RestoreState(saved);
    for (i = 0; i < 9; i++) {
        u8 *slot = (u8 *) saved + i * 2;
        mFires[i].mUnk_04 = *(u16 *) (slot + 0x50);
        mFires[i].mUnk_00 = *(u16 *) (slot + 0x56);
        ApplyFireState(i);
    }
}

void MapSpecialDragonFire::ApplyFireState(s32 fire) {
    s32 anim = 0;
    Unk02003260A *noObject = NULL;
    s32 i;
    if (mFires[fire].mUnk_00 == 1) {
        anim = 2;
    } else if (mFires[fire].mUnk_00 == 2) {
        anim = 3;
    } else if (mFires[fire].mUnk_00 == 3) {
        anim = 4;
    } else if (mFires[fire].mUnk_00 == 4) {
        anim = 5;
    }
    if (anim != 0) {
        for (i = 0; i < mEntryCount; i++) {
            if (fire == mEntries[i].mGroup) {
                if (IsCharacterHandleValid(&mEntryHandles[i]) != 0) {
                    CharacterHandle *handle = &mEntryHandles[i];
                    Unk02003260A *object = IsCharacterHandleValid(handle) != 0 ? handle->mCharacter : noObject;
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
            if (mFires[i].mUnk_04 > 0) {
                mFires[i].mUnk_04--;
            } else {
                s32 state = mFires[i].mUnk_00 + 1;
                if (state == 5) {
                    state = 1;
                }
                mFires[i].mUnk_00 = state;
                if (mFires[i].mUnk_00 == 1) {
                    mFires[i].mUnk_04 = gDragonFireTimingTable[i].mState1FrameCount;
                } else if (mFires[i].mUnk_00 == 2) {
                    mFires[i].mUnk_04 = gDragonFireTimingTable[i].mState2FrameCount;
                } else if (mFires[i].mUnk_00 == 3) {
                    mFires[i].mUnk_04 = gDragonFireTimingTable[i].mState3FrameCount;
                } else if (mFires[i].mUnk_00 == 4) {
                    mFires[i].mUnk_04 = gDragonFireTimingTable[i].mState4FrameCount;
                }
                ApplyFireState(i);
            }
        }
    }
}

void MapSpecialDragonFire::UpdateWeather() {}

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
        Vec3 from;
        s32 distance;
        toCenter.x = spot->mX;
        toCenter.y = spot->mY;
        toCenter.z = spot->mZ;
        from.x = position->x;
        from.y = position->y;
        from.z = position->z;
        SubtractFromVec(&toCenter, &from);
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

MapSpecialForestSunlight::MapSpecialForestSunlight(Map *map) : MapSpecial(map) {
    const SunlightCell *cells = NULL;
    s32 mapId = mMap->mMapId;
    s32 i;
    s32 first;
    s32 j;
    s32 value;
    if (mapId == 29) {
        cells = gSunlightCellsMap29;
    } else if (mapId == 74) {
        cells = gSunlightCellsMap74;
    } else if (mapId == 0x106) {
        cells = gSunlightCellsMap262;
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
            SubtractFromVec(&delta, &other);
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
        SetMapWeatherKiriWhiteLevel(&mMap->mWeather, ((s64) level * 0x1000 + 0x800) >> 12);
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
        SetMapWeatherKiriBlackLevel(&mMap->mWeather, ((s64) level * 0x1000 + 0x800) >> 12);
    }
}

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
        if (row->mCharacterId != 0) {
            mSensors[i].mUnk_04 = row->mStartDelayFrameCount;
            if (mSensorsDisabled == 0 && row->mStartsOn != 0) {
                mSensors[i].mUnk_00 = SENSOR_STATE_ON;
            } else {
                mSensors[i].mUnk_00 = SENSOR_STATE_OFF;
            }
            ApplySensorState(i, mSensors[i].mUnk_00);
        }
    }
}

void MapSpecialEnemybaseSensor::SaveState(StoredMapSpecial *saved) {
    s32 i;
    MapSpecial::SaveState(saved);
    saved->mKindValue = mTriggeredSpawnId;
    saved->mKindSecondValue = mSensorsDisabled;
    for (i = 0; i < 4; i++) {
        saved->mKindData[i].mUnk_00 = mSensors[i].mUnk_00;
        saved->mKindData[i].mUnk_04 = mSensors[i].mUnk_04;
    }
}

void MapSpecialEnemybaseSensor::RestoreState(StoredMapSpecial *saved) {
    s32 i;
    MapSpecial::RestoreState(saved);
    mTriggeredSpawnId = saved->mKindValue;
    mSensorsDisabled = saved->mKindSecondValue;
    for (i = 0; i < 4; i++) {
        mSensors[i].mUnk_00 = saved->mKindData[i].mUnk_00;
        mSensors[i].mUnk_04 = saved->mKindData[i].mUnk_04;
        ApplySensorState(i, mSensors[i].mUnk_00);
    }
}

Yakumono *MapSpecialEnemybaseSensor::RespawnSensor(Yakumono *object, s32 yakumonoId) {
    MapSpawnMgr *spawnMgr = mMap->mSpawnMgr;
    u16 characterId = object->mSpawnCharacterId;
    MapObjectSpawnParams spawn;
    Vec3 *position;
    Yakumono *created;
    YakumonoObjectData *objectData;
    spawn.mObjectId = yakumonoId;
    position = object->vfunc_08();
    spawn.mPosition.x = position->x;
    spawn.mPosition.y = position->y;
    spawn.mPosition.z = position->z;
    spawn.mSpawnMapId = mMap->mMapId;
    spawn.mSpawnId = FindSpawnId(spawnMgr, (Unk02003260A *) object);
    objectData = FindMapObjectData(gMapObjectRecords, spawn.mSpawnMapId, spawn.mSpawnId);
    if (objectData != NULL && yakumonoId != objectData->mYakumonoId) {
        objectData->mYakumonoId = yakumonoId;
    }
    delete object;
    created = ::new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&spawn, mMap);
    created->mSpawnCharacterId = characterId;
    SetSpawnSlotCharacter(spawnMgr, (Unk02003260A *) created, spawn.mSpawnId);
    return created;
}

void MapSpecialEnemybaseSensor::ApplySensorState(s32 sensor, s32 state) {
    u16 characterId;
    s32 yakumonoId;
    s32 anim;
    Yakumono **listHead;
    Yakumono *next;
    MapSpawnMgr *spawnMgr;
    Yakumono *triggered;
    Yakumono *object;
    spawnMgr = mMap->mSpawnMgr;
    listHead = &mMap->mYakumonoList.mUnk_0000;
    triggered = NULL;
    if (mTriggeredSpawnId != -1) {
        triggered = (Yakumono *) GetSpawnedCharacter(spawnMgr, mTriggeredSpawnId);
    }
    characterId = gEnemybaseSensorTable[sensor].mCharacterId;
    object = *listHead;
    while (object != NULL) {
        next = object->mNext;
        if (characterId == object->mSpawnCharacterId) {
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

void MapSpecialEnemybaseSensor::Update() {
    s32 found;
    s32 sameSensor;
    u16 characterId;
    Yakumono *triggered;
    MapSpawnMgr *spawnMgr;
    MapSpecial::Update();
    triggered = NULL;
    spawnMgr = mMap->mSpawnMgr;
    if (mTriggeredSpawnId != -1) {
        triggered = (Yakumono *) GetSpawnedCharacter(spawnMgr, mTriggeredSpawnId);
    }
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
            if (mSensors[i].mUnk_04 > 0) {
                mSensors[i].mUnk_04--;
            } else {
                if (mSensors[i].mUnk_00 == SENSOR_STATE_OFF) {
                    const EnemybaseSensorRow *row = &gEnemybaseSensorTable[i];
                    u16 startingFrames = row->mStartingFrameCount;
                    if (startingFrames != 0) {
                        mSensors[i].mUnk_00 = SENSOR_STATE_STARTING;
                        mSensors[i].mUnk_04 = startingFrames;
                    } else {
                        mSensors[i].mUnk_00 = SENSOR_STATE_ON;
                        mSensors[i].mUnk_04 = row->mOnFrameCount;
                    }
                } else if (mSensors[i].mUnk_00 == SENSOR_STATE_STARTING) {
                    mSensors[i].mUnk_00 = SENSOR_STATE_ON;
                    mSensors[i].mUnk_04 = gEnemybaseSensorTable[i].mOnFrameCount;
                } else if (mSensors[i].mUnk_00 == SENSOR_STATE_ON) {
                    mSensors[i].mUnk_00 = zero;
                    mSensors[i].mUnk_04 = gEnemybaseSensorTable[i].mOffFrameCount;
                }
                ApplySensorState(i, mSensors[i].mUnk_00);
            }
        }
        if (GetVariable(gMissionState, VARIABLE_ENEMYBASE_SENSOR_STATE) == 0) {
            found = FALSE;
            sameSensor = FALSE;
            Vec3 playerPos = gGameData->mParties[gGameData->mLocalPlayerIndex].mPosition;
            Yakumono **listHead = &mMap->mYakumonoList.mUnk_0000;
            s32 sensor = found;
            s32 playerZ = playerPos.z;
            for (; sensor < 4; sensor++) {
                if (mSensors[sensor].mUnk_00 == SENSOR_STATE_ON) {
                    characterId = gEnemybaseSensorTable[sensor].mCharacterId;
                    Yakumono *object = *listHead;
                    while (object != NULL) {
                        if (characterId == object->mSpawnCharacterId &&
                            object->GetCharacterId() == SENSOR_YAKUMONO_ON) {
                            Vec3 *view = object->vfunc_08();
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
                                mTriggeredSpawnId = FindSpawnId(spawnMgr, (Unk02003260A *) object);
                                break;
                            }
                        }
                        if (triggered == object) {
                            Vec3 *objectPos = object->vfunc_08();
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

s32 MapSpecialSeaTide::FindTidePoint(Vec3 *position) {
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

Vec3 MapSpecialSeaTide::GetTidePoint(Vec3 *position) {
    s32 i = FindTidePoint(position);
    Vec3 point;
    if (i == -1) {
        return *position;
    }
    SetVec(&point, mTidePoints[i].mX, 0, mTidePoints[i].mZ);
    return point;
}

MapSpecialSeaTide::MapSpecialSeaTide(Map *map) {
    s32 freeMode = gMissionState->mIsFreeMode;
    s32 rows = 0;
    enum Unk0205c24cA { Unk0205c24cA_0 } i;
    enum Unk0205c24cA j;
    s32 k;
    for (i = Unk0205c24cA_0; (u32) i < 1; i = (Unk0205c24cA) (i + 1)) {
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
        for (j = Unk0205c24cA_0; (u32) j < 1; j = (Unk0205c24cA) (j + 1)) {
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
                enum SeaTidePoint { Unk0205c1fcA_0 };
                SeaTidePoint mapId = (SeaTidePoint) mMap->mMapId;
                gModeMgr->vfunc_14(i, mapId, gSeaTidePointTable[mTidePoints[point].mRowIndex].mDestPointName, 0x68);
                break;
            }
        }
    }
}

void MapSpecialSeaTide::UpdateWeather() {
    if (gMapMgr->mMainCamera != NULL) {
        const Vec3 &lookAt = GetCameraLookAt(gMapMgr->mMainCamera);
        Map *map = mMap;
        Vec3 delta;
        delta = lookAt;
        Vec3 offset = {0xd8c00, 0, 0x9d200};
        Vec3 origin;
        Vec3 originCopy = map->mOrigin;
        origin = originCopy;
        Vec3 offsetCopy;
        s32 distance;
        s32 level;
        SubtractFromVec(&delta, &origin);
        offsetCopy = offset;
        SubtractFromVec(&delta, &offsetCopy);
        distance = GetVecLengthXZ(&delta);
        if (distance < 0x8000) {
            level = 0x1000;
        } else if (distance > 0x40000) {
            level = 0;
        } else {
            level = 0x1000 - DivideFixed(distance - 0x8000, 0x38000);
            level = ((s64) level * 0x1000 + 0x800) >> 12;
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
        if (object->GetCharacterId() == 90) {
            laplace = object;
            break;
        }
    }
    if (laplace == NULL) {
        PokemonSpawnParams spawn;
        spawn.mSpecies = 90;
        spawn.mKind = 0;
        spawn.mPokemonFlags = 0;
        spawn.mPosition.x = position->x;
        spawn.mPosition.y = position->y;
        spawn.mPosition.z = position->z;
        spawn.mHeading = 0x3244;
        spawn.mUnk_1c = 0;
        spawn.mUnk_20 = 1;
        spawn.mSpawnMapId = map->mMapId;
        spawn.mSpawnId = -1;
        spawn.mPartyIndex = 1;
        spawn.mUnk_2c = 0;
        spawn.mUnk_2a = 0;
        laplace = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&spawn, map);
    } else {
        laplace->SetPosition(position);
    }
    laplace->mDisabled = TRUE;
    laplace->mCharacterFlags |= 0x80000;
    laplace->mTalkMessageId = 0x12e0025;
    SetCharacterScript(gCharacterMgr, (Unk02003260A *) laplace, CHARACTER_SCRIPT_RANDOM_DIR);
    return laplace;
}

MapSpecialLaplace::MapSpecialLaplace(Map *a, s32 b) {
    if (GetPartyRideKind(&(*(GameData **) &gGameData)->mParties[gGameData->mLocalPlayerIndex]) != 3) {
        Vec3 w = GetMapCollEntryCenter(a, b);
        w.x += 0x6000;
        SpawnOrMoveLaplace(a, &w);
    }
}

Yakumono *SpawnZero1Yakumono(Map *map, Vec3 *position) {
    MapObjectSpawnParams spawn;
    Yakumono *object;
    spawn.mObjectId = 0x59;
    spawn.mPosition.x = position->x;
    spawn.mPosition.y = position->y;
    spawn.mPosition.z = position->z;
    spawn.mSpawnMapId = 0;
    spawn.mSpawnId = -1;
    object = new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&spawn, map);
    object->mDisabled = TRUE;
    object->mCharacterFlags |= 0x80000;
    object->mCharacterFlags |= 0x200000;
    object->mTalkMessageId = 0x12e002b;
    SetCharacterScript(gCharacterMgr, (Unk02003260A *) object, CHARACTER_SCRIPT_RANDOM_DIR);
    return object;
}

MapSpecialZero1::MapSpecialZero1(Map *map) : MapSpecial(map) {
    mYakumonoHandle.mCharacter = 0;
    if (mMap->mMapId == 100) {
        FindOrSpawnYakumono();
    }
}

static inline BOOL func_0205bd74_inline() {
    return GetVariable(gMissionState, 0x100002) > 0;
}

Unk02003260A *MapSpecialZero1::FindOrSpawnYakumono() {
    if (IsCharacterHandleValid(&mYakumonoHandle) != 0) {
        if (IsCharacterHandleValid(&mYakumonoHandle) != 0) {
            return mYakumonoHandle.mCharacter;
        }
        return NULL;
    }
    if (func_0205bd74_inline()) {
        Vec3 place;
        Vec3 origin = mMap->mOrigin;
        place.x = origin.x;
        place.y = origin.y;
        place.z = origin.z;
        Unk02003260A *object;
        if (mMap->mMapId == 100) {
            place.x += 0x44000;
            place.z += 0x75000;
        } else if (mMap->mMapId == 48) {
            place.x += 0x1f000;
            place.z += 0x49800;
        } else if (mMap->mMapId == 28) {
            place.x += 0x2e400;
            place.z += 0x12800;
        } else {
            return NULL;
        }
        object = (Unk02003260A *) SpawnZero1Yakumono(mMap, &place);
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
    ScrollPath *path;
    mScrolling = FALSE;
    path = (ScrollPath *) ::operator new(0x44);
    if (path != NULL) {
        path = InitScrollPath(path, map);
    }
    mPath = path;
    StartPath(rootIndex);
    UpdatePathPosition();
    mScrollSpeed = speed;
    mScrolling = TRUE;
    mScrollDistance = 0;
}

MapSpecialScroll::~MapSpecialScroll() {
    ::operator delete(mPath);
}

void MapSpecialScroll::SaveState(StoredMapSpecial *saved) {
    MapSpecial::SaveState(saved);
    *((u8 *) saved + 0x50) = mScrolling;
    saved->mKindData[0].mUnk_00 = mScrollSpeed;
    saved->mKindData[0].mUnk_04 = mScrollDistance;
    saved->mKindData[1].mUnk_00 = mPathX;
    saved->mKindData[1].mUnk_04 = mPathY;
    saved->mKindData[2].mUnk_00 = mPathZ;
}

void MapSpecialScroll::RestoreState(StoredMapSpecial *saved) {
    MapSpecial::RestoreState(saved);
    mScrolling = *((u8 *) saved + 0x50);
    mScrollSpeed = saved->mKindData[0].mUnk_00;
    mScrollDistance = saved->mKindData[0].mUnk_04;
    mPathX = saved->mKindData[1].mUnk_00;
    mPathY = saved->mKindData[1].mUnk_04;
    mPathZ = saved->mKindData[2].mUnk_00;
}

s32 MapSpecialScroll::TryFollowWithCamera(MapCamera *camera, s32 frames) {
    if (mScrolling != 0) {
        AdvanceScrollPath(mPath, mScrollDistance);
        UpdatePathPosition();
        camera->FollowPoint((s32) &mPathX, frames);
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
    Vec3 pathPos = *ComputeScrollPathPosition(mPath);
    Vec3 focus;
    Vec3 originCopy;
    Party *party;
    point.x += pathPos.x;
    point.z += pathPos.y;
    mPathX = point.x;
    mPathY = point.y;
    mPathZ = point.z;
    party = &gGameData->mParties[gGameData->mLocalPlayerIndex];
    Vec3 *partyPos = &party->mPosition;
    focus.x = party->mPosition.x;
    focus.y = partyPos->y;
    focus.z = partyPos->z;
    Vec3 origin = mMap->mOrigin;
    originCopy.x = origin.x;
    originCopy.y = origin.y;
    originCopy.z = origin.z;
    SubtractFromVec(&focus, &originCopy);
    SetScrollPathFocus(mPath, &focus);
}

void MapSpecialScroll::Update() {
    MapSpecial::Update();
    if (mPaused == 0 && mDisabled == 0 && mScrolling != 0) {
        mScrollDistance = mScrollDistance + mScrollSpeed;
        AdvanceScrollPath(mPath, mScrollDistance);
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
    *((u8 *) saved + 0x50) = mKiriZentaiOn;
    saved->mKindData[0].mUnk_00 = mUnk_a0;
}

void MapSpecialSubmarine::RestoreState(StoredMapSpecial *saved) {
    MapSpecialScroll::RestoreState(saved);
    mKiriZentaiOn = *((u8 *) saved + 0x50);
    mUnk_a0 = saved->mKindData[0].mUnk_00;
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
    Unk0206a318C effect;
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

void MapSpecial::HideKiriBlack(s32 a) {}

void MapSpecial::ShowKiriBlack(s32 a) {}

void MapSpecial::HideKiriWhite(s32 a) {}

void MapSpecial::ShowKiriWhite(s32 a) {}

Unk02003260A *MapSpecial::FindOrSpawnYakumono() {
    return NULL;
}

s32 MapSpecial::GetBaseFlowSpeed() {
    return mBaseFlowSpeed;
}

Vec3 *MapSpecial::GetBaseFlowDirection() {
    return &mBaseFlowX;
}

void MapSpecial::SetBaseFlowSpeed(s32 speed) {
    mBaseFlowSpeed = speed;
}

void MapSpecial::SetBaseFlowDirection(Vec3 *direction) {
    mBaseFlowX.x = direction->x;
    mBaseFlowX.y = direction->y;
    mBaseFlowX.z = direction->z;
}

void MapSpecial::SetSunlightPaused(s32 paused) {
    mSunlightPaused = paused;
}

void MapSpecial::SetPaused(s32 paused) {
    mPaused = paused;
}

void MapSpecial::SetDisabled(s32 disabled) {
    mDisabled = disabled;
}
