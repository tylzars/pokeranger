#pragma once

#include "types.h"
#include "Map/map.h"
#include "Mission/mission_condition.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Collision/cell_terrain.h"
#include "Math/vector_arithmetic.h"

struct MapFgmConditions {
    /* 00 */ Condition mConditions[2];
};

struct MapEnvEntry {
    /* 00 */ s32 mMapId;
    /* 04 */ u16 mX;
    /* 06 */ u16 mZ;
    /* 08 */ s32 mFgmId;
    /* 0c */ u16 mNearExtent;
    /* 0e */ u16 mFarExtent;
    /* 10 */ u16 mNearVolume;
    /* 12 */ u16 mFarVolume;
    /* 14 */ MapFgmConditions mConditions;
};

class Map;
struct Yakumono;
class Pokemon;
struct DragonFireEntry;
struct ScrollPath;
struct MapObjectRecord;

extern MapObjectRecord *gMapObjectRecords;

struct MapFgmPoint {
    /* 00 */ s32 mX;
    /* 04 */ s32 mZ;
    /* 08 */ s32 mNearExtent;
    /* 0c */ s32 mFarExtent;
    /* 10 */ u8 mNearVolume;
    /* 11 */ u8 mFarVolume;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s32 mFgmId;
    /* 18 */ Condition mFirstCondition;
    /* 24 */ Condition mSecondCondition;
};

struct MapScriptFgm {
    MapScriptFgm() {}
    ~MapScriptFgm() {}
    /* 00 */ s32 mFgmId;
    /* 04 */ MapFgmHandle mFgmHandle;
};

struct MapFgmPointParams {
    /* 00 */ u16 mX;
    /* 02 */ u16 mZ;
    /* 04 */ s32 mFgmId;
    /* 08 */ u16 mNearExtent;
    /* 0a */ u16 mFarExtent;
    /* 0c */ u16 mNearVolume;
    /* 0e */ u16 mFarVolume;
    /* 10 */ MapFgmConditions mConditions;
};

// Effect sounds placed on the map; volume follows the distance to the listener.
class MapSpecialFgmPoint {
public:
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    MapSpecialFgmPoint(Map *map, MapFgmPointParams *params, s32 count);
    virtual ~MapSpecialFgmPoint();
    void Update();
    void SetVolumeScale(s32 scale);

    /* 04 */ Map *mMap;
    /* 08 */ MapFgmHandle *mFgmHandles;
    /* 0c */ MapFgmPoint *mPoints;
    /* 10 */ s16 mPointCount;
    /* 12 */ s16 mVolumeScale;
};

// Behaviour owned by a Map: flow and placed sounds; some maps get a subclass that adds more.
class MapSpecial {
public:
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    MapSpecial(Map *map);
    virtual ~MapSpecial();
    virtual void SaveState(StoredMapSpecial *saved);
    virtual void RestoreState(StoredMapSpecial *saved);
    virtual void Update();
    virtual void UpdateWeather() {}
    virtual void SetDisabled(BOOL disabled) {
        mDisabled = disabled;
    }
    virtual void SetPaused(BOOL paused) {
        mPaused = paused;
    }
    virtual void SetSunlightPaused(BOOL paused) {
        mSunlightPaused = paused;
    }
    virtual BOOL TryFollowWithCamera(MapCamera *camera, s32 frames) {
        return FALSE;
    }
    virtual Vec3 GetBaseFlowVelocity(const Vec3 *position) {
        Vec3 velocity;
        velocity.x = mBaseFlow.x;
        velocity.y = mBaseFlow.y;
        velocity.z = mBaseFlow.z;
        ScaleVec(&velocity, mBaseFlowSpeed);
        return velocity;
    }
    virtual void SetBaseFlowDirection(Vec3 *direction) {
        mBaseFlow.x = direction->x;
        mBaseFlow.y = direction->y;
        mBaseFlow.z = direction->z;
    }
    virtual void SetBaseFlowSpeed(s32 speed) {
        mBaseFlowSpeed = speed;
    }
    virtual Vec3 *GetBaseFlowDirection() {
        return &mBaseFlow;
    }
    virtual s32 GetBaseFlowSpeed() {
        return mBaseFlowSpeed;
    }
    virtual s32 GetBaseFlowMode() {
        return mBaseFlowMode;
    }
    virtual s32 GetFlowKindSpeed(s32 kind) {
        return mFlowKinds[kind].mSpeed;
    }
    virtual void SetFlowKindSpeed(s32 kind, s32 speed) {
        mFlowKinds[kind].mSpeed = speed;
    }
    virtual void ResetFlowKindSpeed(s32 kind);
    virtual s32 GetFlowKindMode(s32 kind) {
        return mFlowKinds[kind].mMode;
    }
    virtual s32 GetFlowKindLock(s32 kind) {
        return mFlowKinds[kind].mLock;
    }
    virtual s32 GetFlowKindCentering(s32 kind) {
        return mFlowKinds[kind].mCentering;
    }
    virtual Vec3 GetTidePoint(const Vec3 *position) {
        return *position;
    }
    virtual BOOL IsTideKind0() {
        return FALSE;
    }
    virtual BOOL IsTideKind1() {
        return FALSE;
    }
    virtual BOOL IsTideKind2() {
        return FALSE;
    }
    virtual Character *FindOrSpawnYakumono() {
        return NULL;
    }
    virtual void SpeedUpScroll(s32 steps) {}
    virtual void SlowDownScroll(s32 steps) {}
    virtual void ShowKiriWhite(s32 frames) {}
    virtual void HideKiriWhite(s32 frames) {}
    virtual void ShowKiriBlack(s32 frames) {}
    virtual void HideKiriBlack(s32 frames) {}
    void UpdateScriptFgm();
    void StopScriptFgm(s32 fgmId, s32 fadeFrames);
    void AddScriptFgm(s32 fgmId);

    /* 04 */ u8 mDisabled;
    /* 05 */ u8 mPaused;
    /* 06 */ u8 mSunlightPaused;
    /* 07 */ u8 pad_07[0x1];
    /* 08 */ Map *mMap;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ MapSpecialFgmPoint *mFgmPoints;
    /* 18 */ MapScriptFgm mScriptFgms[1];
    /* 3c */ Vec3 mBaseFlow;
    /* 48 */ s32 mBaseFlowSpeed;
    /* 4c */ s32 mBaseFlowMode;
    /* 50 */ FlowKind mFlowKinds[4];
};

class MapSpecialDragonWind : public MapSpecial {
public:
    MapSpecialDragonWind(Map *map);
    virtual ~MapSpecialDragonWind();
    virtual void SaveState(StoredMapSpecial *saved);
    virtual void RestoreState(StoredMapSpecial *saved);
    virtual void Update();
    virtual void UpdateWeather();
    virtual Vec3 GetBaseFlowVelocity(const Vec3 *position);
    void ResetWind();

    /* 80 */ s32 mState;
    /* 84 */ u16 mDirectionIndex;
    /* 86 */ u16 mStateFrames;
    /* 88 */ s32 mWindLevel;
};

class MapSpecialDragonFire : public MapSpecial {
public:
    MapSpecialDragonFire(Map *map, const DragonFireEntry *entries, s32 count);
    virtual ~MapSpecialDragonFire();
    void ApplyFireState(s32 fire);
    virtual void SaveState(StoredMapSpecial *saved);
    virtual void RestoreState(StoredMapSpecial *saved);
    virtual void Update();
    virtual void UpdateWeather();

    /* 80 */ s32 mEntryCount;
    /* 84 */ const DragonFireEntry *mEntries;
    /* 88 */ ClearedCharacterHandle *mEntryHandles;
    /* 8c */ MapSpecialTimedState mFires[9];
};

struct SunlightSpot {
    /* 00 */ s32 mOuterExtent;
    /* 04 */ s32 mInnerExtent;
    /* 08 */ s32 mX;
    /* 0c */ s32 mY;
    /* 10 */ s32 mZ;
};

class MapSpecialForestSunlight : public MapSpecial {
public:
    MapSpecialForestSunlight(Map *map);
    virtual ~MapSpecialForestSunlight();
    virtual void Update();
    virtual void UpdateWeather();

    /* 80 */ SunlightSpot *mSpots;
    /* 84 */ s32 mSpotCount;
};

class MapSpecialForest2 : public MapSpecial {
public:
    MapSpecialForest2(Map *map);
    virtual ~MapSpecialForest2();
    virtual void Update();
    virtual void UpdateWeather();
    virtual void ShowKiriBlack(s32 frames);
    virtual void HideKiriBlack(s32 frames);

    /* 80 */ s32 mState;
    /* 84 */ u16 mFadeFrames;
    /* 86 */ u16 mFadeFrameCount;
};

class MapSpecialMountain : public MapSpecial {
public:
    MapSpecialMountain(Map *map);
    virtual ~MapSpecialMountain();
    virtual void Update();
    virtual void UpdateWeather();
    virtual void ShowKiriWhite(s32 frames);
    virtual void HideKiriWhite(s32 frames);

    /* 80 */ s32 mState;
    /* 84 */ u16 mFadeFrames;
    /* 86 */ u16 mFadeFrameCount;
};

// No map uses it.
class MapSpecialUnused : public MapSpecial {
public:
    MapSpecialUnused(Map *map);
    virtual ~MapSpecialUnused();
    virtual void NopMapSpecialUnused();
};

class MapSpecialEnemybaseSensor : public MapSpecial {
public:
    MapSpecialEnemybaseSensor(Map *map);
    virtual ~MapSpecialEnemybaseSensor() {}
    void ApplySensorState(s32 sensor, s32 state);
    Yakumono *RespawnSensor(Yakumono *object, s32 yakumonoId);
    virtual void SaveState(StoredMapSpecial *saved);
    virtual void RestoreState(StoredMapSpecial *saved);
    virtual void Update();
    virtual void UpdateWeather() {}

    /* 80 */ s32 mTriggeredSpawnId;
    /* 84 */ u8 mSensorsDisabled;
    /* 85 */ u8 pad_85[0x3];
    /* 88 */ MapSpecialTimedState mSensors[4];
};

struct SeaTidePoint {
    /* 00 */ s32 mX;
    /* 04 */ s32 mZ;
    /* 08 */ s32 mRowIndex;
};

class MapSpecialSeaTide : public MapSpecial {
public:
    MapSpecialSeaTide(Map *map);
    virtual ~MapSpecialSeaTide();
    s32 FindTidePoint(const Vec3 *position);
    virtual void Update();
    virtual void UpdateWeather();
    virtual Vec3 GetTidePoint(const Vec3 *position);
    virtual BOOL IsTideKind0() {
        if (mTideKind == 0) {
            return TRUE;
        }
        return FALSE;
    }
    virtual BOOL IsTideKind1() {
        if (mTideKind == 1) {
            return TRUE;
        }
        return FALSE;
    }
    virtual BOOL IsTideKind2() {
        if (mTideKind == 2) {
            return TRUE;
        }
        return FALSE;
    }

    /* 80 */ SeaTidePoint *mTidePoints;
    /* 84 */ s32 mTidePointCount;
    /* 88 */ s32 mTideKind;
};

class MapSpecialLaplace {
public:
    MapSpecialLaplace(Map *map, s32 entryIndex);
    virtual ~MapSpecialLaplace();
};

class MapSpecialZero1 : public MapSpecial {
public:
    MapSpecialZero1(Map *map);
    virtual ~MapSpecialZero1() {}
    virtual Character *FindOrSpawnYakumono();

    /* 80 */ CharacterHandle mYakumonoHandle;
};

class MapSpecialHarbor : public MapSpecial, public MapSpecialLaplace {
public:
    MapSpecialHarbor(Map *map);
    virtual ~MapSpecialHarbor() {}
    virtual void Update();
};

class MapSpecialSouth : public MapSpecialZero1, public MapSpecialLaplace {
public:
    MapSpecialSouth(Map *map);
    virtual ~MapSpecialSouth() {}
};

class MapSpecialScroll : public MapSpecial {
public:
    MapSpecialScroll(Map *map, s32 rootIndex, s32 speed);
    virtual ~MapSpecialScroll();
    void UpdatePathPosition();
    void StartPath(s32 rootIndex);
    virtual void SaveState(StoredMapSpecial *saved);
    virtual void RestoreState(StoredMapSpecial *saved);
    virtual void Update();
    virtual void UpdateWeather();
    virtual BOOL TryFollowWithCamera(MapCamera *camera, s32 frames);
    virtual void SpeedUpScroll(s32 steps);
    virtual void SlowDownScroll(s32 steps);

    /* 80 */ u8 mScrolling;
    /* 81 */ u8 pad_81[0x3];
    /* 84 */ s32 mScrollSpeed;
    /* 88 */ s32 mScrollDistance;
    /* 8c */ Vec3 mPathPosition;
    /* 98 */ ScrollPath *mPath;
};

class MapSpecialSubmarine : public MapSpecialScroll {
public:
    MapSpecialSubmarine(Map *map, s32 rootIndex, s32 speed, u8 kiriOn);
    virtual ~MapSpecialSubmarine() {}
    virtual void SaveState(StoredMapSpecial *saved);
    virtual void RestoreState(StoredMapSpecial *saved);
    virtual void Update();
    virtual void UpdateWeather();

    /* 9c */ u8 mKiriZentaiOn;
    /* 9d */ u8 pad_9d[0x3];
    /* a0 */ s32 mUnk_a0;
    /* a4 */ s32 mEffectTimer;
};

struct EnemybaseSensorRow {
    /* 00 */ u16 mSpawnCharacterId;
    /* 02 */ u8 mStartsOn;
    /* 03 */ u8 pad_03;
    /* 04 */ u16 mStartDelayFrameCount;
    /* 06 */ u16 mOnFrameCount;
    /* 08 */ u16 mOffFrameCount;
    /* 0a */ u16 mStartingFrameCount;
};

struct SeaTidePointRow {
    /* 00 */ s16 mX;
    /* 02 */ s16 mZ;
    /* 04 */ s32 mExtent;
    /* 08 */ const char *mDestPointName;
    /* 0c */ u8 mSkippedInFreeMode;
    /* 0d */ u8 pad_0d[0x3];
};

struct SunlightCell {
    /* 00 */ u16 mX;
    /* 02 */ u16 mZ;
};

struct DragonFireTiming {
    /* 00 */ u16 mStartDelayFrameCount;
    /* 02 */ u16 mState1FrameCount;
    /* 04 */ u16 mState2FrameCount;
    /* 06 */ u16 mState3FrameCount;
    /* 08 */ u16 mState4FrameCount;
};

MapSpecial *CreateMapSpecial(Map *map, SaveData *savedMap);
Yakumono *SpawnZero1Yakumono(Map *map, Vec3 *position);
Pokemon *SpawnOrMoveLaplace(Map *map, Vec3 *position);
s32 ComputeSunlightLevel(Vec3 *position, SunlightSpot *spots, s32 count, Vec3 *offset);
