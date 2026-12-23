#pragma once

#include "Character/script_control_and_microphone.h"
#include "types.h"

Vec3 GetMapMgrPointPosition(MapMgr *mapMgr, u32 pointId);

typedef struct MissionPoint {
    /* 00 */ s32 mMapId;
    /* 04 */ s32 mX;
    /* 08 */ s32 mZ;
} MissionPoint;

#include "tick_counter_and_alarm_init.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Map/map_base_and_mgr_parts.h"
#include "Player/player_state_update.h"
#include "Effect/emitter_release.h"

struct MenuParams;

class MapSnatch;

inline BillboardPool::BillboardPool() {
    s32 i;
    for (i = 0; i < 2; i++) {
        mUsedMask[i] = 0;
    }
    gBillboardPool = this;
}

inline BillboardPool::~BillboardPool() {
    gBillboardPool = 0;
}

struct DamageEffectParams {
    /* 0x00 */ u32 mFrameCount;
    /* 0x04 */ u32 mMosaicFrameCount;
    /* 0x08 */ u32 mShakePatternId;
};

void ShowMapIcon12(MapSnatch *mapSnatch);
void ClearReleaseSelection(MapSnatch *mapSnatch);
void UpdateDamageFlash(MapSnatch *mapSnatch);
void UpdateDamageMosaic(MapSnatch *mapSnatch);
BOOL ShouldEndCapture(MapSnatch *mapSnatch);
BOOL IsCaptureInLevelUp(MapSnatch *mapSnatch);
BOOL RecordFreshCaptures(MapSnatch *mapSnatch);

#include "Character/character_mgr.h"
struct AreaTrigger;
#include "Camera/shake_pattern_start.h"
#include "Character/script_control_create.h"
#include "Collision/hit_area_find.h"
#include "Graphics/color_fade_class.h"
#include "Effect/effect_file_store.h"
#include "Weather/map_weather_and_scroll_paths.h"
#include "Weather/map_weather_layers.h"
#include "Sound/fgm_handle_class.h"
#include "Pokemon/states_fly_away_and_circle.h"

struct MapLoadParams;
struct MapCreateParams;
class EffectControl;
struct EffectEmitter;
class MapBg;
class MapSpecial;

struct SeededRandomState;
class Map;
class Pokemon;
class MapCamera;
struct CaptureLine;
struct SaveData;
struct MapRecord;
struct MapSpawnMgr;
struct MapArrows;

#include "Map/stored_map_special.h"

struct MapRecord;

struct MapFgmStep {
    /* 00 */ u16 mTimer;
    /* 02 */ s16 mFgmId;
};

struct MapFgmSequence {
    /* 00 */ MapFgmStep mSteps[5];
};

struct BgAnimCommand;

struct MapCollEntry {
    /* 00 */ s32 mTargetMapId;
    /* 04 */ const char *mTargetRecordName;
    /* 08 */ u8 mKind;
    /* 09 */ u8 mDirection;
    /* 0a */ u8 mUnk_0a;
    /* 0b */ u8 mVariant;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mFgmSequenceId;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ BgAnimCommand *mBgAnim;
    /* 14 */ u16 mMinX;
    /* 16 */ u16 mMinZ;
    /* 18 */ u16 mMaxX;
    /* 1a */ u16 mMaxZ;
};

struct MapBgParts {
    /* 00 */ u16 *mScreenMap;
    /* 04 */ u8 *mChars;
    /* 08 */ const u8 *mPalette;
    /* 0c */ u16 mMapWidth;
    /* 0e */ u16 mMapHeight;
    /* 10 */ s32 mCharsSize;
    /* 14 */ u16 mPaletteSize;
    /* 16 */ u8 pad_16[0x2];
};

struct MissionSpawnEntry {
    /* 00 */ s32 mMissionId;
    /* 04 */ u8 *mSpawnList;
};

struct MapCollHeader;
struct MapCellOverride;
struct MapCaptureRecord;

// map ids (rows of the map parameter table)
#define MAP_CGRASS_DEFAULT 2
#define MAP_WATERWORKS_N 28
#define MAP_FOREST_A 29
#define MAP_CAVE_G 36
#define MAP_WEST_A 37
#define MAP_HARBOR_A 45
#define MAP_CAVE2_A 48
#define MAP_CAVE2_F 51
#define MAP_CAVE2_P 61
#define MAP_VOLCANO_B 63
#define MAP_VOLCANO_K 70
#define MAP_VOLCANO_L 71
#define MAP_VOLCANO_N 73
#define MAP_FOREST2_A 74
#define MAP_DRAGON_B 80
#define MAP_CITY_A 87
#define MAP_SOUTH_A 100
#define MAP_DRAGON_N 106
#define MAP_FACTORY_A 108
#define MAP_FACTORY_B 109
#define MAP_FACTORY_E1 110
#define MAP_FACTORY_E2 111
#define MAP_FACTORY_F 112
#define MAP_FACTORY_H 113
#define MAP_FACTORY_I 114
#define MAP_FACTORY_L 115
#define MAP_FACTORY_M 116
#define MAP_FACTORY_N 117
#define MAP_FACTORY_O 118
#define MAP_FACTORY_P 119
#define MAP_FACTORY_Q 120
#define MAP_FACTORY_V 124
#define MAP_FACTORY_W 125
#define MAP_SEA_A 127
#define MAP_MOUNTAIN_M 136
#define MAP_CSHOAL1 149
#define MAP_CWATER1 153
#define MAP_ENEMYBASE_A 156
#define MAP_ENEMYBASE_B 157
#define MAP_ENEMYBASE_C 158
#define MAP_ENEMYBASE_F 161
#define MAP_ENEMYBASE_G 162
#define MAP_NORTH_A 177
#define MAP_SHRINE_A 199
#define MAP_GRASS_B 203
#define MAP_SUBMARINE_A 204
#define MAP_SEA_B 258
#define MAP_SEA_C 259
#define MAP_FOREST2_G 262
#define MAP_FOREST2_H 263
#define MAP_CITY_O2 264
#define MAP_SEA_A2 265
#define MAP_ENEMYBASE_B2 266
#define MAP_ENEMYBASE_C2 267
#define MAP_ENEMYBASE_G2 268
class MapData {
public:
    MapData(s32 mapId);
    inline void LocateGraphicsBlocks(const u8 *charFile, const u8 *screenFile, const u8 *paletteFile);
    virtual ~MapData();
    MapCollEntry *GetMapCollEntry(s32 entryIndex);
    s32 LookupMapRecordIndex();
    s32 FindMapRecordIndex(const char *name);
    MapRecord *GetMapRecord(s32 index);

    /* 0004 */ s32 mMapId;
    /* 0008 */ MapCellAttr mDefaultCellAttr;
    /* 0010 */ MapTerrainParams mTerrainParams[32];
    /* 0310 */ void *mMapFile;
    /* 0314 */ DataFile *mData;
    /* 0318 */ MapBgParts mBgParts[2];
    /* 0348 */ u16 mMapCellWidth;
    /* 034a */ u16 mMapCellHeight;
    /* 034c */ u16 mCellTiles;
    /* 034e */ u8 pad_034e[0x2];
    /* 0350 */ MapCollHeader *mCollHeader;
    /* 0354 */ u8 *mArrowSources;
    /* 0358 */ s32 mArrowCount;
    /* 035c */ BgAnimCommand **mAnimScripts;
    /* 0360 */ s32 mCollEntryCount;
    /* 0364 */ MapArrows *mArrows;
};

class MapFgmList {
public:
    /* 00 */ MapFgmHandle *mHead;
    /* 04 */ s32 mVolume;

    MapFgmList(MapFgmHandle *head, s32 volume) {
        mHead = head;
        mVolume = volume;
    }
    ~MapFgmList();
};

struct WipeFileBuffer {
    /* 00 */ const char *mName;
    /* 04 */ void *mData;
    /* 08 */ s32 mTimer;
};

class MapWeatherLayers {
public:
    inline MapWeatherLayers(Map *map);
    inline ~MapWeatherLayers();

    /* 0000 */ s32 mFileCount;
    /* 0004 */ WipeFileBuffer mFiles[5];
    /* 0040 */ u8 mUpdateDisabled;
    /* 0041 */ u8 mLayersHidden;
    /* 0042 */ u8 mKiri3On;
    /* 0043 */ u8 mKiriWhiteOn;
    /* 0044 */ u8 mKiriBlackOn;
    /* 0045 */ u8 mPulseKiriOn;
    /* 0046 */ u8 mKazeOn;
    /* 0047 */ u8 mUnk_0047;
    /* 0048 */ u8 mKiriZentaiOn;
    /* 0049 */ u8 pad_0049[0x3];
    /* 004c */ Map *mMap;
    /* 0050 */ MapWeatherKomorebi mKomorebi;
    /* 007c */ MapWeatherKiri3 mKiri3;
    /* 00a8 */ MapWeatherKiri mKiriWhite;
    /* 00e0 */ MapWeatherKiriBlack mKiriBlack;
    /* 0118 */ MapWeatherPulseKiri mPulseKiri;
    /* 014c */ MapWeatherKaze mKaze;
    /* 0208 */ MapWeatherSandstorm mSandstorm;
};

class MapWeatherSet : public MapWeatherLayers {
public:
    MapWeatherSet(Map *map);
    ~MapWeatherSet();

    /* 0244 */ MapWeatherSmokeWhite mWhiteSmoke;
    /* 02a4 */ MapWeatherSmokeWhite mDarkGraySmoke;
    /* 0304 */ MapWeatherSmokeWhite mMagentaSmoke;
    /* 0364 */ MapWeatherSmokeWhite mGraySmoke;
    /* 03c4 */ MapWeatherWCircle mWCircle;
    /* 03e4 */ MapWeatherNoise mNoise;
    /* 0408 */ MapWeatherKiriZentai mKiriZentai;
};

class HitAreaPool {
public:
    HitAreaPool();

    /* 0000 */ HitAreaList mActiveList;
    /* 0004 */ HitAreaList mFreeList;
    /* 0008 */ HitArea mAreas[HIT_AREA_COUNT];
};

class MapScreenShake : public ScreenShake {
public:
    MapScreenShake();

    /* 0034 */ Vec3 mDriveOffset;
    /* 0040 */ Vec3 mDriveVelocity;
    /* 004c */ s32 mUnk_004c;
    /* 0050 */ s32 mDriveFrames;
    /* 0054 */ u8 mDriveEnabled;
    /* 0055 */ u8 pad_0055[0x3];
};

struct Yakumono;

class Item;

class MapYakumonoList {
public:
    MapYakumonoList();
    ~MapYakumonoList();
    Yakumono *GetFirstYakumono();

    /* 0000 */ Yakumono *mHead;
};

class MapItemList {
public:
    MapItemList();
    ~MapItemList();
    Item *GetFirstItem();

    /* 0000 */ Item *mHead;
    /* 0004 */ u16 mFlashColor;
    /* 0006 */ u8 mFlashBlend;
    /* 0007 */ u8 pad_0007[0x1];
    /* 0008 */ s16 mFlashTimer;
    /* 000a */ u8 pad_000a[0x2];
};

// Map::mFgmFadeState
#define MAP_FGM_FADE_STATE_NONE 0
#define MAP_FGM_FADE_STATE_IN 1
#define MAP_FGM_FADE_STATE_OUT 2
#define MAP_FGM_FADE_STATE_HALF 3
class Map : public MapBase, public MapData {
public:
    virtual ~Map();
    virtual s32 UpdateEffectsAndState();
    virtual s32 UpdateAll();
    virtual s32 UpdateSpawns();
    virtual void AdvanceSpawnConditions();
    virtual void Animate();
    virtual void DrawAll(MapCamera *camera);
    virtual void InitSizeAndOrigin();
    virtual void UpdateFgmVolume();
    virtual PokemonList *GetPokemonList();
    virtual PokemonList *GetLineupList();
    virtual BOOL TryMapFollowWithCamera(MapCamera *camera, s32 frames);
    virtual BOOL ContainsPoint(const Vec3 *point);
    virtual void SetLookAt(const Vec3 &lookAt);
    virtual Vec3 *GetLookAt();
    virtual void SetLookAtInMap(Vec3 *lookAtInMap);
    virtual Vec3 *GetHomeLookAt();
    virtual void SetBgColorsInverted(BOOL inverted);
    virtual void DeleteTargetsOfSpecies(s32 species);
    virtual void DeleteAllTargets();
    virtual s32 PickPokemon(Character *pokemon);
    virtual void RequestLineupToggle();
    virtual BOOL IsOnlyAssistActiveOnMap();
    virtual BOOL AreAllPokemonCaptured();
    virtual BOOL HasTimeLimit();
    virtual void SetTimerEnabled(BOOL enabled);
    virtual void SetTimeCountsUp(BOOL countsUp);
    virtual s32 GetTimeLimit();
    virtual s32 GetClockFrames();
    virtual u32 GetTimeRemaining();
    virtual void SetTimeLimit(s32 frames);
    virtual BOOL IsTimeUp();
    virtual void StartCapture();
    virtual void SetCaptureLineEnabled(BOOL enabled);
    virtual void StopCapture();
    virtual BOOL IsCaptureFinished();
    virtual void StartLineDrawing();
    virtual void StopLineDrawing();
    virtual s32 CountLineupPokemon();
    virtual s32 CountPendingScores();
    virtual s32 CountTargets();
    virtual BOOL IsCaptureActive();
    virtual void AddCaptureSpawns(MapCreateParams *params);
    virtual void StartSlowMotion();
    virtual void SetMapIcon18Allowed(BOOL allowed);
    virtual void SetLineLengthLimit(s32 lengthLimit);
    virtual void SetTimePenaltyEnabled(BOOL enabled);
    virtual void SetScoringEnabled(BOOL enabled);
    virtual void SetLineNeedsAllAtOnce(BOOL needsAllAtOnce);
    virtual void AddCapture(Character *character, s32 capturedCount);
    virtual void RequestStopCapture();
    virtual void SetMapIcon19Locked(BOOL locked);
    virtual BOOL IsMapIcon19Locked();
    virtual void SetMapIcon18Locked(BOOL locked);
    virtual BOOL IsMapIcon18Locked();
    virtual void SetMapIcon12Locked(BOOL locked);
    virtual BOOL IsMapIcon12Locked();
    virtual s32 GetMaxCapturedAtOnce();
    virtual s32 GetCaptureCount();
    virtual void ApplyLineBreakPenalty();
    virtual void ApplyLineHitPenalty();
    virtual void StartHoldOthers(Pokemon *exceptPokemon);
    virtual void StopHoldOthers();
    virtual void StartWhiteFlash();
    virtual void RequestShakeEvent();
    virtual BOOL IsShakeEventActive();
    virtual void RequestTelopEnd(s16 telopId);
    virtual BOOL IsTelopEndActive();
    virtual s64 GetTotalLineLength();
    virtual void StartDamageEffect(s32 level);
    virtual Character *GetTarget(s32 targetIndex);
    virtual void SetPickMessageHidden(BOOL hidden);
    virtual void StartReleaseSelection();
    virtual BOOL IsReleaseSelectionDone();
    virtual s32 GetReleaseCount();
    virtual void SetLineTypeTimerEnabled(BOOL enabled);
    virtual BOOL IsTimerRunning();
    virtual BOOL IsCapturePlaying();
    virtual void RemoveMapLineCharacters();
    virtual s32 GetCaptureRecords(MapCaptureRecord **records);
    virtual BOOL RecordCapture(Pokemon *pokemon);
    virtual BOOL BindFgmList();
    virtual void UnbindFgmList();

    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    Map(MapLoadParams *loadParams, SaveData *reloadState, s32 effectCount, s32 emitterCount, s32 fileCacheSize);
    Vec3 FindRecordPosBelow(Vec3 *pos);
    void SetSecondMapBgScroll(s32 scrollX, s32 scrollY);
    void SetFirstMapBgScroll(s32 scrollX, s32 scrollY);
    BOOL DrawCoverPolygon();
    void DrawWhiteDimPolygon();
    BOOL UsesBlackDim();
    s32 GetFgmVolume();
    void UpdateMosaicShake();
    void SaveMapState(SaveData *saveData);
    MapItemList *GetItemList();
    CharacterList *GetCharacterList();
    u8 GetMapStatIndex();
    void SetMapSpecialPaused(BOOL paused);
    void SetMapSunlightPaused(BOOL paused);
    MapYakumonoList *GetYakumonoList();
    EffectMgr *GetEffectMgr();
    s32 GetMapRecordHeading(MapRecord *mapRecord);
    s32 GetMapTerrainHeight(u32 terrain);
    s32 GetMapTerrainDepth(u32 terrain);
    s32 GetMapTerrainSpeedScale(u32 terrain);
    s32 GetMapTerrainAccelScale(u32 terrain);
    s32 GetMapTerrainDecelScale(u32 terrain);

    /* 036c */ MapFgmList mFgmList;
    /* 0374 */ MapWeatherSet mWeather;
    /* 0798 */ HitAreaPool mHitAreas;
    /* 1920 */ CharacterList mCharacterList;
    /* 1924 */ PokemonList mPokemonList;
    /* 1948 */ MapScreenShake mScreenShake;
    /* 19a0 */ MapYakumonoList mYakumonoList;
    /* 19a4 */ MapItemList mItemList;
    /* 19b0 */ EffectMgr mEffectMgr;
    /* 19dc */ MapBg *mMapBg;
    /* 19e0 */ MapBg *mSecondMapBg;
    /* 19e4 */ MapSpawnMgr *mSpawnMgr;
    /* 19e8 */ CaptureLine *mCaptureLine;
    /* 19ec */ Vec3 mOrigin;
    /* 19f8 */ Vec3 mSize;
    /* 1a04 */ Vec3 mLookAt;
    /* 1a10 */ Vec3 mLookAtInMap;
    /* 1a1c */ s32 mFgmFadeState;
    /* 1a20 */ s16 mFgmFadeTimer;
    /* 1a22 */ s16 mFgmFadeDelayTimer;
    /* 1a24 */ s32 mFgmVolume;
    /* 1a28 */ u8 mDrawHidden;
    /* 1a29 */ u8 mMosaicShakeActive;
    /* 1a2a */ u8 mRevealsHiddenPokemon;
    /* 1a2b */ u8 mIsCompe;
    /* 1a2c */ u8 mDarkTintRequested;
    /* 1a2d */ u8 mDarkTintActive;
    /* 1a2e */ u8 mGrayTintOn;
    /* 1a2f */ u8 mDimRequested;
    /* 1a30 */ u8 mDimActive;
    /* 1a31 */ u8 mUpdateDisabled;
    /* 1a32 */ u8 mRefCount;
    /* 1a33 */ u8 mMosaicShakeFrames;
    /* 1a34 */ u8 *mCollEntryEnabled;
    /* 1a38 */ u8 *mSpeciesNoCaptureCounts;
    /* 1a3c */ u8 mFgmSequenceActive;
    /* 1a3d */ u8 pad_1a3d[0x3];
    /* 1a40 */ HSN::FgmHandle mSequenceFgm;
    /* 1a50 */ MapFgmSequence mFgmSequence;
    /* 1a64 */ s32 mUpdateMode;
    /* 1a68 */ MapParams *mParams;
    /* 1a6c */ s32 mEventCount;
    /* 1a70 */ AreaTrigger *mEvents;
    /* 1a74 */ s32 mYakumonoMessageCount;
    /* 1a78 */ YakumonoMessage *mYakumonoMessages;
    /* 1a7c */ ColorFade mColorFades[5];
    /* 1ae0 */ MapSpecial *mSpecial;
    /* 1ae4 */ MapCellOverride *mFreeCellOverrides;
    /* 1ae8 */ MapCellOverride *mCellOverrides;
};

extern MapFgmList *gMapFgmList;

class TimeBonusMgr;

struct MapTarget {
    /* 00 */ CharacterHandle mCharacter;
    /* 08 */ s16 mScore;
    /* 0a */ s16 mTimeBonus;
    /* 0c */ u8 mStaysCounted;
    /* 0d */ u8 mCaptureRecorded;
    /* 0e */ u8 mFinished;
    /* 0f */ u8 pad_0f;
};

struct MapPendingScore {
    /* 00 */ CharacterHandle mCharacter;
    /* 08 */ s16 mScore;
    /* 0a */ s16 mTimeBonus;
};

struct MapCaptureRecord {
    /* 00 */ Pokemon *mPokemon;
    /* 04 */ s32 mTargetIndex;
    /* 08 */ s32 mSpecies;
};

struct MapLineupEntry {
    /* 00 */ Pokemon *mPokemon;
    /* 04 */ Vec3 mPosition;
    /* 10 */ s16 mMemberIndex;
    /* 12 */ u8 mIsPartner;
    /* 13 */ u8 pad_13[0x1];
    /* 14 */ s32 mSpecies;
};

// MapSnatch::mState
#define MAP_SNATCH_STATE_IDLE 0
#define MAP_SNATCH_STATE_RESUME 1
#define MAP_SNATCH_STATE_PLAY 2
#define MAP_SNATCH_STATE_LINEUP_OPEN 3
#define MAP_SNATCH_STATE_LINEUP 4
#define MAP_SNATCH_STATE_LINEUP_CONFIRM 5
#define MAP_SNATCH_STATE_LINEUP_USE 6
#define MAP_SNATCH_STATE_FLY_AWAY 7
#define MAP_SNATCH_STATE_CLEAR 8
#define MAP_SNATCH_STATE_LEVEL_UP_WAIT 9
#define MAP_SNATCH_STATE_LEVEL_UP_MESSAGE 10
#define MAP_SNATCH_STATE_LEVEL_UP_HEAL 11
#define MAP_SNATCH_STATE_LEVEL_UP_APPLY 14
#define MAP_SNATCH_STATE_PARTNER_ASSIST 15
#define MAP_SNATCH_STATE_HEAL_ASSIST 16
#define MAP_SNATCH_STATE_HP_TO_LINE_TYPE_ASSIST 17
#define MAP_SNATCH_STATE_HP_TO_LINE_TYPE_MESSAGE 18
#define MAP_SNATCH_STATE_HOLD_OTHERS_ASSIST 20
#define MAP_SNATCH_STATE_SHAKE_EVENT 21
#define MAP_SNATCH_STATE_TELOP_END 22
#define MAP_SNATCH_STATE_RELEASE_ASK_WAIT 23
#define MAP_SNATCH_STATE_RELEASE_ASK 24
#define MAP_SNATCH_STATE_RELEASE_SELECT 25
#define MAP_SNATCH_STATE_RELEASE_SELECT_OPEN 26
#define MAP_SNATCH_STATE_RELEASE_LEAVE 27
#define MAP_SNATCH_STATE_RELEASE_LEAVE_WAIT 28
#define MAP_SNATCH_STATE_DONE 29
// MapSnatch::mFlashState
#define WHITE_FLASH_STATE_NONE 0
#define WHITE_FLASH_STATE_START 1
#define WHITE_FLASH_STATE_HOLD 2
#define WHITE_FLASH_STATE_FADE_IN 3
class MapSnatch : public Map {
public:
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    MapSnatch(MapCreateParams *params);
    virtual ~MapSnatch();
    virtual s32 UpdateEffectsAndState();
    virtual s32 UpdateAll();
    virtual void Animate();
    virtual void DrawAll(MapCamera *camera);
    virtual void InitSizeAndOrigin();
    virtual void UpdateFgmVolume();
    virtual PokemonList *GetPokemonList();
    virtual PokemonList *GetLineupList();
    virtual Vec3 *GetHomeLookAt();
    virtual void SetBgColorsInverted(BOOL inverted);
    virtual void DeleteTargetsOfSpecies(s32 species);
    virtual void DeleteAllTargets();
    virtual s32 PickPokemon(Character *pokemon);
    virtual void RequestLineupToggle();
    virtual BOOL IsOnlyAssistActiveOnMap();
    virtual BOOL AreAllPokemonCaptured();
    virtual BOOL HasTimeLimit();
    virtual void SetTimerEnabled(BOOL enabled);
    virtual void SetTimeCountsUp(BOOL countsUp);
    virtual s32 GetTimeLimit();
    virtual s32 GetClockFrames();
    virtual u32 GetTimeRemaining();
    virtual void SetTimeLimit(s32 frames);
    virtual BOOL IsTimeUp();
    virtual void StartCapture();
    virtual void SetCaptureLineEnabled(BOOL enabled);
    virtual void StopCapture();
    virtual BOOL IsCaptureFinished();
    virtual void StartLineDrawing();
    virtual void StopLineDrawing();
    virtual s32 CountLineupPokemon();
    virtual s32 CountPendingScores();
    virtual s32 CountTargets();
    virtual BOOL IsCaptureActive();
    virtual void AddCaptureSpawns(MapCreateParams *params);
    virtual void StartSlowMotion();
    virtual void SetMapIcon18Allowed(BOOL allowed);
    virtual void SetLineLengthLimit(s32 lengthLimit);
    virtual void SetTimePenaltyEnabled(BOOL enabled);
    virtual void SetScoringEnabled(BOOL enabled);
    virtual void SetLineNeedsAllAtOnce(BOOL needsAllAtOnce);
    virtual void AddCapture(Character *character, s32 capturedCount);
    virtual void RequestStopCapture();
    virtual void SetMapIcon19Locked(BOOL locked);
    virtual BOOL IsMapIcon19Locked();
    virtual void SetMapIcon18Locked(BOOL locked);
    virtual BOOL IsMapIcon18Locked();
    virtual void SetMapIcon12Locked(BOOL locked);
    virtual BOOL IsMapIcon12Locked();
    virtual s32 GetMaxCapturedAtOnce();
    virtual s32 GetCaptureCount();
    virtual void ApplyLineBreakPenalty();
    virtual void ApplyLineHitPenalty();
    virtual void StartHoldOthers(Pokemon *exceptPokemon);
    virtual void StopHoldOthers();
    virtual void StartWhiteFlash();
    virtual void RequestShakeEvent();
    virtual BOOL IsShakeEventActive();
    virtual void RequestTelopEnd(s16 telopId);
    virtual BOOL IsTelopEndActive();
    virtual s64 GetTotalLineLength();
    virtual void StartDamageEffect(s32 level);
    virtual Character *GetTarget(s32 targetIndex);
    virtual void SetPickMessageHidden(BOOL hidden);
    virtual void StartReleaseSelection();
    virtual BOOL IsReleaseSelectionDone();
    virtual s32 GetReleaseCount();
    virtual void SetLineTypeTimerEnabled(BOOL enabled);
    virtual BOOL IsTimerRunning();
    virtual BOOL IsCapturePlaying();
    virtual void RemoveMapLineCharacters();
    virtual s32 GetCaptureRecords(MapCaptureRecord **records);
    virtual BOOL RecordCapture(Pokemon *pokemon);
    void NopWaveEffectPokemon();
    void NopTintEffectPokemon();

    /* 1aec */ s32 mState;
    /* 1af0 */ s16 mPlayerIndex;
    /* 1af2 */ u16 mLineStopFrames;
    /* 1af4 */ s32 mRefusedName;
    /* 1af8 */ u8 mRefusedTimer;
    /* 1af9 */ u8 mIsReleaseMap;
    /* 1afa */ u8 mIcon13Shown;
    /* 1afb */ u8 mPartyOverLimit;
    /* 1afc */ u8 mSlowMotion;
    /* 1afd */ u8 mCaptureLineEnabled;
    /* 1afe */ u8 mCaptureStopped;
    /* 1aff */ u8 mTimeCountsUp;
    /* 1b00 */ u8 mTimerEnabled;
    /* 1b01 */ u8 mIsPlayingState;
    /* 1b02 */ u8 mTimePenaltyEnabled;
    /* 1b03 */ u8 mScoringEnabled;
    /* 1b04 */ u8 mLineupToggleRequested;
    /* 1b05 */ u8 mMenuBackPressed;
    /* 1b06 */ u8 mStopRequested;
    /* 1b07 */ u8 mIcon18Forbidden;
    /* 1b08 */ u8 mIcon19Forbidden;
    /* 1b09 */ u8 mExperienceDisabled;
    /* 1b0a */ u8 mEndCheckDisabled;
    /* 1b0b */ u8 mCountsLoopStat;
    /* 1b0c */ u8 mAddsTargetsToLineup;
    /* 1b0d */ u8 mIcon19Unlocked;
    /* 1b0e */ u8 mIcon18Unlocked;
    /* 1b0f */ u8 mIcon12Unlocked;
    /* 1b10 */ u8 mIsLineDrawing;
    /* 1b11 */ u8 mIcon18Off;
    /* 1b12 */ u8 mIcon19Off;
    /* 1b13 */ u8 mIcon12Off;
    /* 1b14 */ s32 mTimeLimit;
    /* 1b18 */ u32 mClock;
    /* 1b1c */ s32 mHighlightType;
    /* 1b20 */ s16 mHighlightTimer;
    /* 1b22 */ u8 mWaitTimer;
    /* 1b23 */ u8 mMosaicRamping;
    /* 1b24 */ s32 mMosaicLevel;
    /* 1b28 */ s32 mTargetMosaicLevel;
    /* 1b2c */ u8 mUnk_1b2c;
    /* 1b2d */ u8 mUnk_1b2d;
    /* 1b2e */ u8 mSpawningLineup;
    /* 1b2f */ u8 mShowingLineup;
    /* 1b30 */ u16 mFlashState;
    /* 1b32 */ u16 mFlashStateFrames;
    /* 1b34 */ u16 mCaptureCount;
    /* 1b36 */ u8 pad_1b36[0x2];
    /* 1b38 */ HSN::FgmHandle mLineupFgm;
    /* 1b48 */ TimeBonusMgr *mTimeBonusMgr;
    /* 1b4c */ PokemonList mLineupList;
    /* 1b70 */ Pokemon *mAssistPokemon;
    /* 1b74 */ u8 mPartnerAssistPending;
    /* 1b75 */ u8 mHealAssistPending;
    /* 1b76 */ u8 mHpToLineTypeAssistPending;
    /* 1b77 */ u8 mHoldOthersAssistPending;
    /* 1b78 */ u8 mShakeEventRequested;
    /* 1b79 */ u8 mTelopEndRequested;
    /* 1b7a */ u8 pad_1b7a[0x6];
    /* 1b80 */ s16 mTelopId;
    /* 1b82 */ s16 mOldHp;
    /* 1b84 */ s16 mHpCost;
    /* 1b86 */ u8 pad_1b86[0x2];
    /* 1b88 */ Vec3 mHomeLookAt;
    /* 1b94 */ s32 mSavedSoundSeqId;
    /* 1b98 */ s32 mGainedExperience;
    /* 1b9c */ s32 mClearMessageId;
    /* 1ba0 */ s16 mSlowMotionFrames;
    /* 1ba2 */ s16 mStep;
    /* 1ba4 */ s32 mCameraOffsetZ;
    /* 1ba8 */ s32 mUnk_1ba8;
    /* 1bac */ s32 mDamageEffectLevel;
    /* 1bb0 */ u32 mDamageFlashFrames;
    /* 1bb4 */ s32 mDamageEffectTimer;
    /* 1bb8 */ u32 mDamageMosaicTimer;
    /* 1bbc */ s32 mSavedVisiblePlanes;
    /* 1bc0 */ s32 mMosaicSize;
    /* 1bc4 */ s32 mDamageMosaicSize;
    /* 1bc8 */ MapTarget mTargets[8];
    /* 1c48 */ MapPendingScore mPendingScores[8];
    /* 1ca8 */ CharacterHandle mFlyingPokemon;
    /* 1cb0 */ s16 mPickedIndex;
    /* 1cb2 */ u8 pad_1cb2[0x2];
    /* 1cb4 */ s32 mAssistType;
    /* 1cb8 */ s32 mLineupCount;
    /* 1cbc */ MapLineupEntry mLineup[1];
    /* 1cd4 */ u8 pad_1cd4[0x2e8];
    /* 1fbc */ s32 mRecordCount;
    /* 1fc0 */ MapCaptureRecord mRecords[8];
    /* 2020 */ u8 mMessageDelayTimer;
    /* 2021 */ u8 mMessageStyle;
    /* 2022 */ u8 mMessageNoWait;
    /* 2023 */ u8 pad_2023;
    /* 2024 */ s32 mMessageId;
    /* 2028 */ s32 mMessageArg;
    /* 202c */ s32 mMessageNumber1;
    /* 2030 */ s32 mMessageNumber2;
};

void StopAssistTint(MapSnatch *mapSnatch);
void StartAssistTint(MapSnatch *mapSnatch, BOOL assistOnly);
void UnlockMapCaptureMenu(MapSnatch *mapSnatch);
void LockMapCaptureMenu(MapSnatch *mapSnatch);

BOOL ShowPickMessage(MapSnatch *mapSnatch, BOOL checkOnly);
BOOL ShouldDrawCaptureLine(MapSnatch *mapSnatch);
BOOL IsCaptureLineStopped(MapSnatch *mapSnatch);
void UpdateLineStopFrames(MapSnatch *mapSnatch);
void SetCaptureLineStopping(MapSnatch *mapSnatch, BOOL stopping);

BOOL IsSlowMotionSkipFrame(MapSnatch *mapSnatch);

s32 CountMarkedLineupPokemon(MapSnatch *mapSnatch);
void SpawnAssistRateEffects(MapSnatch *mapSnatch);
void QueueCaptureMosaic(MapSnatch *mapSnatch);
BOOL IsWhiteFlashRunning(MapSnatch *mapSnatch);
void UpdateWhiteFlash(MapSnatch *mapSnatch);
void UpdateMosaicRamp(MapSnatch *mapSnatch);
void StartMosaicIncrease(MapSnatch *mapSnatch);
void StartMosaicDecrease(MapSnatch *mapSnatch);
void UpdateCaptureMenuButtons(MapSnatch *mapSnatch);
void ClearLineupHighlight(MapSnatch *mapSnatch);
void UpdateLineupHighlight(MapSnatch *mapSnatch);
void FinishTelopEnd(MapSnatch *mapSnatch);
void StartTelopEnd(MapSnatch *mapSnatch);
void FinishShakeEvent(MapSnatch *mapSnatch);
void DismissUnlinedPokemon(MapSnatch *mapSnatch);
void StartShakeEvent(MapSnatch *mapSnatch);
void StartHoldOthersAssist(MapSnatch *mapSnatch);
void RefreshPartnerHighlight(MapSnatch *mapSnatch);
void StartHpToLineTypeAssist(MapSnatch *mapSnatch);
void StartHealAssist(MapSnatch *mapSnatch);
void StartPartnerAssist(MapSnatch *mapSnatch);
void RecreatePartnerLineupPokemon(MapSnatch *mapSnatch);
void MoveDoneTargetToLineup(MapSnatch *mapSnatch);
void UpdateCaptureClock(MapSnatch *mapSnatch);

struct LineupPlacement {
    /* 00 */ Pokemon *mPokemon;
    /* 04 */ u16 mExtent;
    /* 06 */ u16 mLineupIndex;
    /* 08 */ s16 mX;
    /* 0a */ s16 mZ;
};

struct LineupGroup {
    /* 00 */ u32 mLineType;
    /* 04 */ u16 mWidth;
    /* 06 */ u8 mFirstIndex;
    /* 07 */ u8 mLastIndex;
};

void ArrangeLineup(MapSnatch *mapSnatch);

#include "Capture/capture_line_class.h"

Pokemon *CreateLineupPokemon(MapSnatch *mapSnatch, s32 species, Vec3 *position, Pokemon *pokemon);
CaptureLine *CreateMapCaptureLine(MapSnatch *mapSnatch);
void ClearLineupPick(MapSnatch *mapSnatch);
void RequestCaptureSizedInstantMessage(MapSnatch *mapSnatch, s32 messageId, s32 messageArg);
void RequestCaptureSizedMessage(MapSnatch *mapSnatch, s32 messageId, s32 messageArg);
void RequestCaptureInstantMessage(MapSnatch *mapSnatch, s32 messageId, s32 messageArg, s32 number1, s32 number2);
void RequestCaptureMessage(MapSnatch *mapSnatch, s32 messageId, s32 messageArg, s32 number1, s32 number2);
BOOL IsCaptureMessageBusy(MapSnatch *mapSnatch);
void CloseCaptureMessage(MapSnatch *mapSnatch);
void UpdateCaptureMessage(MapSnatch *mapSnatch);

struct TrialSpawnEntry {
    /* 00 */ s32 mSpecies;
    /* 04 */ s32 mPokemonFlags;
    /* 08 */ s32 mPosX;
    /* 0c */ s32 mPosY;
    /* 10 */ s32 mPosZ;
    /* 14 */ s32 mHeading;
    /* 18 */ s16 mScore;
    /* 1a */ s16 mTimeBonus;
    /* 1c */ u8 mStaysCounted;
    /* 1d */ u8 pad_1d[0x3];
};

struct TrialSecondSpawn {
    /* 0 */ s32 mSpecies;
    /* 4 */ u8 mIsPartner;
    /* 5 */ u8 pad_5;
    /* 6 */ s16 mMemberIndex;
};

// MapLoadParams::mUpdateMode: a map in MAP_UPDATE_MODE_IN_VIEW rests while it is out of view
#define MAP_UPDATE_MODE_ALWAYS 1
#define MAP_UPDATE_MODE_IN_VIEW 2
struct MapLoadParams {
    /* 00 */ s32 mMapId;
    /* 04 */ s16 mMapMissionId;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ s32 mUpdateMode;
    /* 0c */ u8 mReusesLoadedMap;
    /* 0d */ u8 mIsFreeMode;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mIsCompe;
    /* 10 */ u8 mUsesCommonEntry;
    /* 11 */ u8 pad_11[0x3];
};

struct MapCreateParams : MapLoadParams {
    /* 014 */ u16 mPlayerIndex;
    /* 016 */ u8 pad_016[0x2];
    /* 018 */ s32 mClearMessageId;
    /* 01c */ s32 mTime;
    /* 020 */ u8 mUsesSmallEffectStore;
    /* 021 */ u8 mTimeCountsUp;
    /* 022 */ u8 mTimePenaltyEnabled;
    /* 023 */ u8 mScoringEnabled;
    /* 024 */ u8 mNeedsAllAtOnce;
    /* 025 */ u8 mIcon18Allowed;
    /* 026 */ u8 mIcon19Allowed;
    /* 027 */ u8 mStartsGrayTinted;
    /* 028 */ u8 mStartsDarkTinted;
    /* 029 */ u8 mAddsTargetsToLineup;
    /* 02a */ u8 mExperienceEnabled;
    /* 02b */ u8 mEndCheckDisabled;
    /* 02c */ u8 mIsReleaseMap;
    /* 02d */ u8 mCountsLoopStat;
    /* 02e */ u16 mSpawnCount;
    /* 030 */ u16 mSecondSpawnCount;
    /* 032 */ u8 pad_032[0x2];
    /* 034 */ TrialSpawnEntry mSpawns[8];
    /* 134 */ TrialSecondSpawn mSecondSpawns[32];
};

MapCreateParams MakeCaptureMapParams(s16 playerIndex, Map *map, Vec3 *pos);
void ForceMapSpawns(MapMgr *mapMgr);
BOOL AreMapsInSameGroup(MapMgr *mapMgr, s32 firstMapId, s32 secondMapId);
struct SaveData;
void SaveMapRandomValue(MapMgr *mapMgr, SaveData *saveData);
Map *LoadFieldMap(MapMgr *mapMgr, MapLoadParams *params, SaveData *reloadState);
Map *LoadCaptureMap(MapMgr *mapMgr, MapCreateParams *params);
void ReleaseLoadedMap(MapMgr *mapMgr, Map *map);
s32 GetMapSoundSeqId(MapMgr *mapMgr, s32 missionId, Map *map);

#include "Collision/coll_common.h"

struct GlobalCollisionList;
extern GlobalCollisionList *gCollisionListPointer;

typedef struct GlobalCollisionList : public CollisionList {
    GlobalCollisionList() {
        mHead = 0;
        gCollisionListPointer = this;
    }
    ~GlobalCollisionList();
} GlobalCollisionList;

extern GlobalCollisionList gCollisionList;

#include "Map/map_bg.h"

u16 GetMapDarkTintColor(Map *mapSnatch);
void StartMapExtraTint(Map *mapSnatch, u32 color, u32 frames);
u16 GetMapExtraTintColor(Map *mapSnatch);
u32 FindMapSpawnTypeId(Map *map, u32 spawnCharacterId);
Vec3 GetMapRecordPosition(Map *map, MapRecord *mapRecord);
BOOL IsMapCollEntryEnabled(Map *map, s32 entryIndex);
void SetMapCollEntryEnabled(Map *map, s32 entryIndex, BOOL enabled);
Vec3 GetMapCollEntryCenter(Map *map, s32 entryIndex);
void SetMapFgmPointVolumeScale(Map *map, s32 volume);

#include "Pokemon/move_target_view_and_spawn.h"

struct MapFgmSequenceParams {
    /* 00 */ u16 mId;
    /* 02 */ MapFgmSequence mSteps;
    /* 16 */ MapFgmSequence mSecondSteps;
};

s32 GetPartyExcessCount(s32 playerIndex);
void LoadMapSoundGroup(Map *map);
s32 FindMapYakumonoMessage(Map *map, Character *character);
void StartMapSecondFgmSequence(Map *map, s32 sequenceId);
void StartMapFgmSequence(Map *map, s32 sequenceId);
s32 NopMapScriptQuery(Map *map, s32 unused);
void CountMapSpeciesNoCapture(Map *map, Character *character);
void StopMapAnimByIndex(Map *map, s32 index);
void StartMapAnimByIndex(Map *map, s32 index);
void SetMapBlackCover(Map *map, BOOL enabled, s32 frames);
void SetMapWhiteCover(Map *map, BOOL enabled, s32 frames);
void SetMapDim(Map *map, BOOL enabled, s32 frames);
void SetMapGrayTint(Map *map, BOOL enabled, s32 frames, s32 color);
void SetMapDarkTint(Map *map, BOOL enabled, s32 frames, s32 color);
void FreeMapCellOverrides(Map *map, MapCellOverride *overrides);

struct TerrainStepEffects;

s32 GetMapSurfaceEffectId(Map *map, BOOL isRiding);
u16 GetMapTerrainStepFgm(Map *map, u32 terrain);
TerrainStepEffects GetMapTerrainStepEffects(Map *map, s32 terrain);
s32 GetMapTerrainCaptureMapId(Map *map, s32 terrain);
MapTerrainParams *FindMapTerrainParams(Map *map, u32 terrain);
Vec3 ComputeMapRecordOrCenter(Map *map);

#include "Collision/cell_terrain.h"

struct MapCellOverride {
    /* 00 */ MapCellOverride *mPrev;
    /* 04 */ MapCellOverride *mNext;
    /* 08 */ u16 mCol;
    /* 0a */ u16 mRow;
    /* 0c */ MapCellAttr *mAttr;
    /* 10 */ u16 mSavedCell;
    /* 12 */ u8 pad_12[2];
};

MapCellOverride *AllocMapCellOverrides(Map *map, s32 count);

BOOL IsBoxInMapView(Map *map, Vec3 *center, s32 halfWidth, s32 halfHeight);

BOOL IsSpanInMapView(Map *map, Vec3 *fromPoint, Vec3 *toPoint);

// flags of MapMgr::UpdateMaps
#define MAP_UPDATE_OBJECTS 1
#define MAP_UPDATE_ANIMS 2
class MapMgr : public MapBase {
public:
    MapMgr();
    virtual ~MapMgr();
    Vec3 FindFreeMapOrigin(Vec3 *size);
    void FreeCamera(MapCamera *camera);
    MapCamera *AllocCamera(s32 partyIndex);
    void DrawViewMap();
    void UpdateMapCamerasAndVolume();
    void AnimateMapsOnly();
    void UpdateAndAnimateMaps();
    void UpdateMaps(s32 updateFlags);
    void LoadMapCsv();
    void SpawnMapPartyCharacter(s32 playerIndex, s32 index, Map *map);
    void SpawnMapPartyCharacters(s32 playerIndex, Map *map, BOOL leaderOnly);
    void ReleaseMapPartyCharacter(s32 playerIndex, u32 index);
    void ReleaseMapPartyCharacters(s32 playerIndex);

    /* 0x0004 */ SeededRandomState mRandom;
    /* 0x000c */ BillboardPool mBillboardPool;
    /* 0x5614 */ ShadowMgr mShadowMgr;
    /* 0x56b8 */ CharacterMgr mCharacterMgr;
    /* 0x5a08 */ BgAffineMgr mBgAffineMgr;
    /* 0x5ac8 */ GeneList mGeneList;
    /* 0x5adc */ EffectColorAnimMgr mEffectColorAnimMgr;
    /* 0x5af0 */ EffectSoundQueue mEffectSoundQueue;
    /* 0x5afc */ EffectSequenceMgr mEffectSequenceMgr;
    /* 0x5be4 */ PolygonEffectMgr mPolygonEffectMgr;
    /* 0x6b6c */ MapCamera mCameras[5];
    /* 0x6f18 */ MapCamera *mMainCamera;
    /* 0x6f1c */ Map *mMaps[4];
    /* 0x6f2c */ Map *mCurrentMap;
    /* 0x6f30 */ Map *mViewMap;
    /* 0x6f34 */ void *mMapCsv;
    /* 0x6f38 */ MapParams *mMapParams;
    /* 0x6f3c */ MapTerrainRecord mAttrParams[32];
    /* 0x73bc */ MapEnvEntry *mMapEnvs;
    /* 0x73c0 */ s32 mEventCount;
    /* 0x73c4 */ AreaTrigger *mEvents;
    /* 0x73c8 */ s32 mYakumonoMessageCount;
    /* 0x73cc */ YakumonoMessage *mYakumonoMessages;
};

static inline Vec3 GetViewOrigin() {
    if (gMapMgr->mCurrentMap) {
        return gMapMgr->mCurrentMap->mOrigin;
    }
    Vec3 z;
    z.z = 0;
    z.y = 0;
    z.x = 0;
    return z;
}

static inline Map *FindMapAtPosition(const Vec3 *position) {
    MapMgr *mapMgr;
    s32 i;

    mapMgr = gMapMgr;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] != NULL) {
            if (mapMgr->mMaps[i]->ContainsPoint(position) != FALSE) {
                return mapMgr->mMaps[i];
            }
        }
    }
    return NULL;
}
