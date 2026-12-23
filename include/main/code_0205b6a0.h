#pragma once

#include "types.h"
#include "main/code_02047210.h"
#include "main/code_0201c184.h"
#include "main/code_020027b8.h"

class Map;
struct Yakumono;
struct DragonFireEntry;
class MapSpecialFgmPoint;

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

// Behaviour owned by a Map: flow and placed sounds; some maps get a subclass that adds more.
class MapSpecial {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    MapSpecial();
    MapSpecial(Map *a);
    virtual ~MapSpecial();
    virtual void SaveState(StoredMapSpecial *a);
    virtual void RestoreState(StoredMapSpecial *a);
    virtual void Update();
    virtual void UpdateWeather();
    virtual void SetDisabled(s32 a);
    virtual void SetPaused(s32 a);
    virtual void SetSunlightPaused(s32 a);
    virtual s32 TryFollowWithCamera(MapCamera *a, s32 b);
    virtual Vec3 GetBaseFlowVelocity(const Vec3 *a);
    virtual void SetBaseFlowDirection(Vec3 *a);
    virtual void SetBaseFlowSpeed(s32 a);
    virtual Vec3 *GetBaseFlowDirection();
    virtual s32 GetBaseFlowSpeed();
    virtual s32 GetBaseFlowMode();
    virtual s32 GetFlowKindSpeed(s32 a);
    virtual void SetFlowKindSpeed(s32 a, s32 b);
    virtual void ResetFlowKindSpeed(s32 a);
    virtual s32 GetFlowKindMode(s32 a);
    virtual s32 GetFlowKindLock(s32 a);
    virtual s32 GetFlowKindCentering(s32 a);
    virtual Vec3 GetTidePoint(const Vec3 *a);
    virtual s32 IsTideKind0();
    virtual s32 IsTideKind1();
    virtual s32 IsTideKind2();
    virtual Unk02003260A *FindOrSpawnYakumono();
    virtual void SpeedUpScroll(s32 a) {}
    virtual void SlowDownScroll(s32 a);
    virtual void ShowKiriWhite(s32 a);
    virtual void HideKiriWhite(s32 a);
    virtual void ShowKiriBlack(s32 a);
    virtual void HideKiriBlack(s32 a);
    void UpdateScriptFgm();
    void StopScriptFgm(s32 a, s32 b);
    void AddScriptFgm(s32 a);

    /* 04 */ u8 mDisabled;
    /* 05 */ u8 mPaused;
    /* 06 */ u8 mSunlightPaused;
    /* 07 */ u8 pad_07[0x1];
    /* 08 */ Map *mMap;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ MapSpecialFgmPoint *mFgmPoints;
    /* 18 */ MapScriptFgm mScriptFgms[1];
    /* 3c */ Vec3 mBaseFlowX;
    /* 48 */ s32 mBaseFlowSpeed;
    /* 4c */ s32 mBaseFlowMode;
    /* 50 */ Unk0205dbd4C mFlowKinds[4];
};

MapSpecial *CreateMapSpecial(Map *map, Unk020519ccB *savedMap);

class MapSpecialLaplace {
public:
    MapSpecialLaplace(Map *a, s32 b);
    virtual ~MapSpecialLaplace();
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
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    MapSpecialFgmPoint(Map *a, MapFgmPointParams *b, s32 c);
    virtual ~MapSpecialFgmPoint();
    void Update();
    void SetVolumeScale(s32 a);

    /* 04 */ Map *mMap;
    /* 08 */ MapFgmHandle *mFgmHandles;
    /* 0c */ MapFgmPoint *mPoints;
    /* 10 */ s16 mPointCount;
    /* 12 */ s16 mVolumeScale;
};

class MapSpecialEnemybaseSensor : public MapSpecial {
public:
    MapSpecialEnemybaseSensor(Map *a);
    virtual ~MapSpecialEnemybaseSensor() {}
    void ApplySensorState(s32 a, s32 b);
    Yakumono *RespawnSensor(Yakumono *a, s32 b);
    virtual void SaveState(StoredMapSpecial *a);
    virtual void RestoreState(StoredMapSpecial *a);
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
    MapSpecialSeaTide(Map *a);
    virtual ~MapSpecialSeaTide();
    s32 FindTidePoint(const Vec3 *a);
    virtual void Update();
    virtual void UpdateWeather();
    virtual Vec3 GetTidePoint(const Vec3 *a);
    virtual s32 IsTideKind0() {
        if (mTideKind == 0) {
            return TRUE;
        }
        return FALSE;
    }
    virtual s32 IsTideKind1() {
        if (mTideKind == 1) {
            return TRUE;
        }
        return FALSE;
    }
    virtual s32 IsTideKind2() {
        if (mTideKind == 2) {
            return TRUE;
        }
        return FALSE;
    }

    /* 80 */ SeaTidePoint *mTidePoints;
    /* 84 */ s32 mTidePointCount;
    /* 88 */ s32 mTideKind;
};

class MapSpecialZero1 : public MapSpecial {
public:
    MapSpecialZero1(Map *a);
    virtual ~MapSpecialZero1() {}
    virtual Unk02003260A *FindOrSpawnYakumono();

    /* 80 */ CharacterHandle mYakumonoHandle;
};

class MapSpecialDragonFire : public MapSpecial {
public:
    MapSpecialDragonFire(Map *a, const DragonFireEntry *b, s32 c);
    virtual ~MapSpecialDragonFire();
    void ApplyFireState(s32 a);
    virtual void SaveState(StoredMapSpecial *a);
    virtual void RestoreState(StoredMapSpecial *a);
    virtual void Update();
    virtual void UpdateWeather();

    /* 80 */ s32 mEntryCount;
    /* 84 */ const DragonFireEntry *mEntries;
    /* 88 */ CharacterHandle *mEntryHandles;
    /* 8c */ MapSpecialTimedState mFires[9];
};

class MapSpecialDragonWind : public MapSpecial {
public:
    MapSpecialDragonWind(Map *a);
    virtual ~MapSpecialDragonWind();
    virtual void SaveState(StoredMapSpecial *a);
    virtual void RestoreState(StoredMapSpecial *a);
    virtual void Update();
    virtual void UpdateWeather();
    virtual Vec3 GetBaseFlowVelocity(const Vec3 *a);
    void ResetWind();

    /* 80 */ s32 mState;
    /* 84 */ u16 mDirectionIndex;
    /* 86 */ u16 mStateFrames;
    /* 88 */ s32 mWindLevel;
};

class MapSpecialSouth : public MapSpecialZero1, public MapSpecialLaplace {
public:
    MapSpecialSouth(Map *a);
    virtual ~MapSpecialSouth() {}
};

struct ScrollPath;
class Pokemon;

struct MapObjectRecord;
extern MapObjectRecord *gMapObjectRecords;

struct EnemybaseSensorRow {
    /* 00 */ u16 mCharacterId;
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
    /* 08 */ s32 mDestPointName;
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

Yakumono *SpawnZero1Yakumono(Map *map, Vec3 *position);
Pokemon *SpawnOrMoveLaplace(Map *map, Vec3 *position);

struct SunlightSpot {
    /* 00 */ s32 mOuterExtent;
    /* 04 */ s32 mInnerExtent;
    /* 08 */ s32 mX;
    /* 0c */ s32 mY;
    /* 10 */ s32 mZ;
};

s32 ComputeSunlightLevel(Vec3 *position, SunlightSpot *spots, s32 count, Vec3 *offset);

class MapSpecialForest2 : public MapSpecial {
public:
    MapSpecialForest2(Map *a);
    virtual ~MapSpecialForest2();
    virtual void Update();
    virtual void UpdateWeather();
    virtual void ShowKiriBlack(s32 a);
    virtual void HideKiriBlack(s32 a);

    /* 80 */ s32 mState;
    /* 84 */ u16 mFadeFrames;
    /* 86 */ u16 mFadeFrameCount;
};

class MapSpecialMountain : public MapSpecial {
public:
    MapSpecialMountain(Map *a);
    virtual ~MapSpecialMountain();
    virtual void Update();
    virtual void UpdateWeather();
    virtual void ShowKiriWhite(s32 a);
    virtual void HideKiriWhite(s32 a);

    /* 80 */ s32 mState;
    /* 84 */ u16 mFadeFrames;
    /* 86 */ u16 mFadeFrameCount;
};

class MapSpecialForestSunlight : public MapSpecial {
public:
    MapSpecialForestSunlight(Map *a);
    virtual ~MapSpecialForestSunlight();
    virtual void Update();
    virtual void UpdateWeather();

    /* 80 */ SunlightSpot *mSpots;
    /* 84 */ s32 mSpotCount;
};

class MapSpecialHarbor : public MapSpecial, public MapSpecialLaplace {
public:
    MapSpecialHarbor(Map *a);
    virtual ~MapSpecialHarbor() {}
    virtual void Update();
};

class MapSpecialScroll : public MapSpecial {
public:
    MapSpecialScroll(Map *a, s32 b, s32 c);
    virtual ~MapSpecialScroll();
    void UpdatePathPosition();
    void StartPath(s32 a);
    virtual void SaveState(StoredMapSpecial *a);
    virtual void RestoreState(StoredMapSpecial *a);
    virtual void Update();
    virtual void UpdateWeather();
    virtual s32 TryFollowWithCamera(MapCamera *a, s32 b);
    virtual void SpeedUpScroll(s32 a);
    virtual void SlowDownScroll(s32 a);

    /* 80 */ u8 mScrolling;
    /* 81 */ u8 pad_81[0x3];
    /* 84 */ s32 mScrollSpeed;
    /* 88 */ s32 mScrollDistance;
    /* 8c */ s32 mPathX;
    /* 90 */ s32 mPathY;
    /* 94 */ s32 mPathZ;
    /* 98 */ ScrollPath *mPath;
};

class MapSpecialSubmarine : public MapSpecialScroll {
public:
    MapSpecialSubmarine(Map *a, s32 b, s32 c, u8 d);
    virtual ~MapSpecialSubmarine() {}
    virtual void SaveState(StoredMapSpecial *a);
    virtual void RestoreState(StoredMapSpecial *a);
    virtual void Update();
    virtual void UpdateWeather();

    /* 9c */ u8 mKiriZentaiOn;
    /* 9d */ u8 pad_9d[0x3];
    /* a0 */ s32 mUnk_a0;
    /* a4 */ s32 mEffectTimer;
};
