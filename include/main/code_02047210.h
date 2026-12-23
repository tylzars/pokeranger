#pragma once

#include "main/code_020a5584.h"
#include "types.h"

Vec3 GetMapMgrPointPosition(MapMgr *mapMgr, u32 pointId);

typedef struct MissionPoint {
    /* 00 */ s32 mMapId;
    /* 04 */ s32 mX;
    /* 08 */ s32 mZ;
} MissionPoint;

void ReleaseMapPartyCharacters(void *a, s32 playerIndex);
void ReleaseMapPartyCharacter(void *a, s32 playerIndex, u32 index);

#include "code_020c7d94.h"
#include "main/code_02006e80.h"
#include "main/code_02048acc.h"
#include "main/code_0200a0d8.h"
#include "main/code_0206e77c.h"

struct Unk020737c8D;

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

void SpawnMapPartyCharacters(void *a, s32 playerIndex, Map *map, s32 leaderOnly);
void SpawnMapPartyCharacter(void *a, s32 playerIndex, s32 index, Map *map);
void ShowMapIcon12(MapSnatch *mapSnatch);
void ClearReleaseSelection(MapSnatch *mapSnatch);
void UpdateDamageFlash(MapSnatch *mapSnatch);
void UpdateDamageMosaic(MapSnatch *mapSnatch);
int ShouldEndCapture(MapSnatch *mapSnatch);
int IsCaptureInLevelUp(MapSnatch *mapSnatch);
int RecordFreshCaptures(MapSnatch *mapSnatch);

class Unk020f4724B {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual s32 vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual s32 vfunc_5();
    virtual s32 vfunc_6();
    virtual s32 vfunc_7();
    virtual void vfunc_8(Unk020737c8D *a);
    virtual s32 vfunc_9(s32 a, s32 b);
    virtual void OpenMenuIconSet(s32 a);
    virtual void CloseMenuIconSet(s32 a);
    virtual void vfunc_12(s32 a);
    virtual void vfunc_13(s32 a);
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16(s32 a);
    virtual void SetMenuIconKindParked(s32 a, s32 b);
    virtual s32 vfunc_18();
    virtual s32 vfunc_19();
    virtual void vfunc_20(s32 a, s32 b);
    virtual void vfunc_21(s32 a, s32 b);
    virtual void vfunc_22();
};

#include "main/code_02003260.h"
#include "main/code_02065784.h"
#include "main/code_020027b8.h"
#include "main/code_0206549c.h"
#include "main/code_020075cc.h"
#include "main/code_0206f064.h"
#include "main/code_0205f2c4.h"
#include "main/code_0205f778.h"
#include "main/code_020b7ac8.h"
#include "main/code_020346f0.h"

struct MapCreateParams;
class EffectControl;
struct Unk0206e77c;
class MapBg;
class MapSpecial;

struct Unk02048accH;
class Map;
class Pokemon;
class MapCamera;
struct CaptureLine;
struct SaveData;
struct MapRecord;
struct MapSpawnMgr;
struct MapArrows;

struct StoredMapCharacter {
    /* 00 */ s32 mSpawnId;
    /* 04 */ s32 mCharacterId;
    /* 08 */ Vec3 mPosition;
    /* 14 */ s32 mHeading;
    /* 18 */ u16 mKind;
    /* 1a */ u16 mSpawnCharacterId;
    /* 1c */ u32 mCharacterFlags;
    /* 20 */ s32 mTalkMessageId;
    /* 24 */ s32 mTalkScriptId;
    /* 28 */ s32 mScriptId;
    /* 2c */ Unk020067acC mScriptControlState;
    /* 3c */ StatusValues mKindValue;
};

struct MapSpecialTimedState {
    /* 00 */ s32 mState;
    /* 04 */ s32 mTimer;
};

struct Unk0205dbd4C {
    /* 00 */ s32 mSpeed;
    /* 04 */ s32 mMode;
    /* 08 */ u8 mLock;
    /* 09 */ u8 mCentering;
    /* 0a */ u8 pad_0a[0x2];
};

struct StoredMapSpecial {
    /* 00 */ u8 mPaused;
    /* 01 */ u8 mDisabled;
    /* 02 */ u8 mSunlightPaused;
    /* 03 */ u8 pad_03[0x1];
    /* 04 */ s32 mScriptFgmId;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mBaseFlowX;
    /* 10 */ s32 mBaseFlowY;
    /* 14 */ s32 mBaseFlowZ;
    /* 18 */ s32 mBaseFlowSpeed;
    /* 1c */ s32 mBaseFlowMode;
    /* 20 */ Unk0205dbd4C mFlowKinds[4];
    /* 50 */ s16 mKindValue;
    /* 52 */ u8 mKindSecondValue;
    /* 53 */ u8 pad_53[0x1];
    /* 54 */ MapSpecialTimedState mKindData[4];
};

struct MapRecord;

struct Unk020519ccB {
    /* 0000 */ u8 pad_0000[0x14e0];
    /* 14e0 */ u8 mIsFieldPlayerWritten;
    /* 14e1 */ u8 pad_14e1[0x3];
    /* 14e4 */ s32 mIdleScriptTimer;
    /* 14e8 */ s32 mIdleScriptDelay;
    /* 14ec */ s32 mIdleScriptId;
    /* 14f0 */ u8 mCancelsIdleScript;
    /* 14f1 */ u8 pad_14f1[0x3];
    /* 14f4 */ s32 mDelayedScriptTimer;
    /* 14f8 */ s32 mDelayedScriptId;
    /* 14fc */ u8 mKeepsCaptureEndScript;
    /* 14fd */ u8 pad_14fd[0x3];
    /* 1500 */ s32 mCaptureEndScriptId;
    /* 1504 */ s32 mCaptureBlockScriptId;
    /* 1508 */ s32 mHelpDoneScriptId;
    /* 150c */ u8 pad_150c[0x93c];
    /* 1e48 */ u8 mIsMapStateWritten;
    /* 1e49 */ u8 mGrayTintOn;
    /* 1e4a */ u8 pad_1e4a[0x2];
    /* 1e4c */ s32 mMapId;
    /* 1e50 */ s32 mShakePatternId;
    /* 1e54 */ u16 mGrayTintColor;
    /* 1e56 */ u8 pad_1e56[0x2];
    /* 1e58 */ s32 mRandomValue;
    /* 1e5c */ u32 mCharacterCount;
    /* 1e60 */ StoredMapCharacter mCharacters[64];
    /* 3060 */ StoredMapSpecial mSpecialState;
};

struct MapFgmStep {
    /* 00 */ u16 mTimer;
    /* 02 */ s16 mFgmId;
};

struct Unk020519ccI {
    /* 00 */ MapFgmStep mUnk_00[5];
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
    /* 00 */ s32 mScreenMap;
    /* 04 */ s32 mChars;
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

class Unk020519ccL {
public:
    virtual ~Unk020519ccL();
    virtual void vfunc_2(u8 *a);
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual void vfunc_5();
    virtual void vfunc_6();
    virtual void vfunc_7();
    virtual void vfunc_8();
    virtual s32 vfunc_9(s32 a, s32 b);
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17(s32 a, s32 b);

    /* 04 */ u8 pad_04[0x10];
    /* 14 */ void *mUnk_14;
};

struct MapCollHeader;
struct MapCellOverride;
struct MapCaptureRecord;

class MapData {
public:
    MapData(s32 a);
    inline void LocateGraphicsBlocks(const u8 *q, const u8 *w, const u8 *r);
    virtual ~MapData();
    MapCollEntry *GetMapCollEntry(s32 a);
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

    MapFgmList(MapFgmHandle *a, s32 b) {
        mHead = a;
        mVolume = b;
    }
    ~MapFgmList();
};

struct WipeFileBuffer {
    /* 00 */ const char *mName;
    /* 04 */ void *mData;
    /* 08 */ s32 mTimer;
};

struct Unk020519ccW {
    /* 00 */ u8 pad_00[0x60];
};

class MapWeatherLayers {
public:
    inline MapWeatherLayers(Map *a);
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
    /* 00a8 */ MapWeatherKiriWhite mKiriWhite;
    /* 00e0 */ MapWeatherKiri mKiriBlack;
    /* 0118 */ MapWeatherPulseKiri mPulseKiri;
    /* 014c */ MapWeatherKaze mKaze;
    /* 0208 */ MapWeatherSandstorm mSandstorm;
};

class MapWeatherSet : public MapWeatherLayers {
public:
    MapWeatherSet(Map *a);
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

class MapYakumonoList {
public:
    MapYakumonoList();
    ~MapYakumonoList();

    /* 0000 */ Yakumono *mHead;
};

class MapItemList {
public:
    MapItemList();
    ~MapItemList();
    Unk02003260A *GetFirstItem();

    /* 0000 */ Unk02003260A *mHead;
    /* 0004 */ u16 mFlashColor;
    /* 0006 */ u8 mFlashBlend;
    /* 0007 */ u8 pad_0007[0x1];
    /* 0008 */ s16 mFlashTimer;
    /* 000a */ u8 pad_000a[0x2];
};

class Map : public MapBase, public MapData {
public:
    virtual ~Map();
    virtual s32 UpdateEffectsAndState();
    virtual s32 UpdateAll();
    virtual s32 UpdateSpawns();
    virtual void AdvanceSpawnConditions();
    virtual void Animate();
    virtual void DrawAll(MapCamera *a);
    virtual void InitSizeAndOrigin();
    virtual void UpdateFgmVolume();
    virtual PokemonList *GetPokemonList();
    virtual PokemonList *GetLineupList();
    virtual s32 TryMapFollowWithCamera(MapCamera *a, s32 b);
    virtual s32 ContainsPoint(const Vec3 *a);
    virtual void SetLookAt(const Vec3 *a);
    virtual Vec3 *GetLookAt();
    virtual void SetLookAtInMap(Vec3 *a);
    virtual Vec3 *GetHomeLookAt();
    virtual void SetBgColorsInverted(u8 a);
    virtual void DeleteTargetsOfSpecies(s32 a);
    virtual void DeleteAllTargets();
    virtual s32 PickPokemon(Pokemon *a);
    virtual void RequestLineupToggle();
    virtual s32 IsOnlyKind3ActiveOnMap();
    virtual s32 AreAllPokemonCaptured();
    virtual s32 HasTimeLimit();
    virtual void SetTimerEnabled(s32 a);
    virtual void SetTimeCountsUp(u8 a);
    virtual s32 GetTimeLimit();
    virtual s32 GetClockFrames();
    virtual u32 GetTimeRemaining();
    virtual void SetTimeLimit(s32 a);
    virtual s32 IsTimeUp();
    virtual void StartCapture();
    virtual void SetCaptureLineEnabled(s32 a);
    virtual void StopCapture();
    virtual s32 IsCaptureFinished();
    virtual void StartLineDrawing();
    virtual void StopLineDrawing();
    virtual s32 CountLineupPokemon();
    virtual s32 CountPendingScores();
    virtual s32 CountTargets();
    virtual s32 IsCaptureActive();
    virtual void AddCaptureSpawns(MapCreateParams *a);
    virtual void StartSlowMotion();
    virtual void SetMapIcon18Allowed(s32 a);
    virtual void SetLineLengthLimit(s32 a);
    virtual void SetTimePenaltyEnabled(u8 a);
    virtual void SetScoringEnabled(u8 a);
    virtual void SetLineNeedsAllAtOnce(u8 a);
    virtual void AddCapture(Unk02003260A *a, s32 b);
    virtual void RequestStopCapture();
    virtual void SetMapIcon19Locked(s32 a);
    virtual s32 IsMapIcon19Locked();
    virtual void SetMapIcon18Locked(s32 a);
    virtual s32 IsMapIcon18Locked();
    virtual void SetMapIcon12Locked(s32 a);
    virtual s32 IsMapIcon12Locked();
    virtual s32 GetMaxCapturedAtOnce();
    virtual s32 GetCaptureCount();
    virtual void ApplyLineBreakPenalty();
    virtual void ApplyLineHitPenalty();
    virtual void StartHoldOthers(Pokemon *a);
    virtual void StopHoldOthers();
    virtual void StartWhiteFlash();
    virtual void RequestShakeEvent();
    virtual s32 IsShakeEventActive();
    virtual void RequestTelopEnd(s16 a);
    virtual s32 IsTelopEndActive();
    virtual s64 GetTotalLineLength();
    virtual void StartDamageEffect(s32 a);
    virtual Unk02003260A *GetTarget(s32 a);
    virtual void SetPickMessageHidden(s32 a);
    virtual void StartReleaseSelection();
    virtual s32 IsReleaseSelectionDone();
    virtual s32 GetReleaseCount();
    virtual void SetLineTypeTimerEnabled(u8 a);
    virtual s32 IsTimerRunning();
    virtual s32 IsCapturePlaying();
    virtual void RemoveMapLineCharacters();
    virtual s32 GetCaptureRecords(MapCaptureRecord **a);
    virtual s32 RecordCapture(Pokemon *a);
    virtual s32 BindFgmList();
    virtual void UnbindFgmList();

    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    Map(MapCreateParams *a, Unk020519ccB *b, s32 c, s32 d, s32 e);
    Vec3 FindRecordPosBelow(Vec3 *b);
    void SetSecondMapBgScroll(s32 a, s32 b);
    void SetFirstMapBgScroll(s32 a, s32 b);
    s32 DrawCoverPolygon();
    void DrawWhiteDimPolygon();
    s32 UsesBlackDim();
    s32 GetFgmVolume();
    void UpdateMosaicShake();
    void SaveMapState(Unk020519ccB *a);
    MapItemList *GetItemList();
    Unk020519ccK *GetCharacterList();
    u8 GetMapStatIndex();
    void SetMapSpecialPaused(s32 b);
    void SetMapSunlightPaused(s32 b);
    MapYakumonoList *GetYakumonoList();
    Unk020519ccH *GetEffectMgr();

    /* 036c */ MapFgmList mFgmList;
    /* 0374 */ MapWeatherSet mWeather;
    /* 0798 */ HitAreaPool mHitAreas;
    /* 1920 */ Unk020519ccK mCharacterList;
    /* 1924 */ Unk020519ccK mPokemonList;
    /* 1928 */ s32 mUnk_1928;
    /* 192c */ s32 mUnk_192c;
    /* 1930 */ u8 mIcon18Enabled;
    /* 1931 */ u8 pad_1931[0x3];
    /* 1934 */ s32 mUnk_1934;
    /* 1938 */ s32 mUnk_1938;
    /* 193c */ s32 mUnk_193c;
    /* 1940 */ s32 mUnk_1940;
    /* 1944 */ s32 mUnk_1944;
    /* 1948 */ MapScreenShake mScreenShake;
    /* 19a0 */ MapYakumonoList mYakumonoList;
    /* 19a4 */ MapItemList mItemList;
    /* 19b0 */ Unk020519ccH mEffectMgr;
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
    /* 1a38 */ u8 *mSpeciesCaptureCounts;
    /* 1a3c */ u8 mFgmSequenceActive;
    /* 1a3d */ u8 pad_1a3d[0x3];
    /* 1a40 */ HSN::FgmHandle mSequenceFgm;
    /* 1a50 */ Unk020519ccI mFgmSequence;
    /* 1a64 */ s32 mUpdateMode;
    /* 1a68 */ MapParams *mParams;
    /* 1a6c */ s32 mEventCount;
    /* 1a70 */ Unk02003260Q *mEvents;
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

class MapSnatch : public Map {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    MapSnatch(MapCreateParams *a);
    virtual ~MapSnatch();
    virtual s32 UpdateEffectsAndState();
    virtual s32 UpdateAll();
    virtual void Animate();
    virtual void DrawAll(MapCamera *a);
    virtual void InitSizeAndOrigin();
    virtual void UpdateFgmVolume();
    virtual PokemonList *GetPokemonList();
    virtual PokemonList *GetLineupList();
    virtual Vec3 *GetHomeLookAt();
    virtual void SetBgColorsInverted(u8 a);
    virtual void DeleteTargetsOfSpecies(s32 a);
    virtual void DeleteAllTargets();
    virtual s32 PickPokemon(Pokemon *a);
    virtual void RequestLineupToggle();
    virtual s32 IsOnlyKind3ActiveOnMap();
    virtual s32 AreAllPokemonCaptured();
    virtual s32 HasTimeLimit();
    virtual void SetTimerEnabled(s32 a);
    virtual void SetTimeCountsUp(u8 a);
    virtual s32 GetTimeLimit();
    virtual s32 GetClockFrames();
    virtual u32 GetTimeRemaining();
    virtual void SetTimeLimit(s32 a);
    virtual s32 IsTimeUp();
    virtual void StartCapture();
    virtual void SetCaptureLineEnabled(s32 a);
    virtual void StopCapture();
    virtual s32 IsCaptureFinished();
    virtual void StartLineDrawing();
    virtual void StopLineDrawing();
    virtual s32 CountLineupPokemon();
    virtual s32 CountPendingScores();
    virtual s32 CountTargets();
    virtual s32 IsCaptureActive();
    virtual void AddCaptureSpawns(MapCreateParams *a);
    virtual void StartSlowMotion();
    virtual void SetMapIcon18Allowed(s32 a);
    virtual void SetLineLengthLimit(s32 a);
    virtual void SetTimePenaltyEnabled(u8 a);
    virtual void SetScoringEnabled(u8 a);
    virtual void SetLineNeedsAllAtOnce(u8 a);
    virtual void AddCapture(Unk02003260A *a, s32 b);
    virtual void RequestStopCapture();
    virtual void SetMapIcon19Locked(s32 a);
    virtual s32 IsMapIcon19Locked();
    virtual void SetMapIcon18Locked(s32 a);
    virtual s32 IsMapIcon18Locked();
    virtual void SetMapIcon12Locked(s32 a);
    virtual s32 IsMapIcon12Locked();
    virtual s32 GetMaxCapturedAtOnce();
    virtual s32 GetCaptureCount();
    virtual void ApplyLineBreakPenalty();
    virtual void ApplyLineHitPenalty();
    virtual void StartHoldOthers(Pokemon *a);
    virtual void StopHoldOthers();
    virtual void StartWhiteFlash();
    virtual void RequestShakeEvent();
    virtual s32 IsShakeEventActive();
    virtual void RequestTelopEnd(s16 a);
    virtual s32 IsTelopEndActive();
    virtual s64 GetTotalLineLength();
    virtual void StartDamageEffect(s32 a);
    virtual Unk02003260A *GetTarget(s32 a);
    virtual void SetPickMessageHidden(s32 a);
    virtual void StartReleaseSelection();
    virtual s32 IsReleaseSelectionDone();
    virtual s32 GetReleaseCount();
    virtual void SetLineTypeTimerEnabled(u8 a);
    virtual s32 IsTimerRunning();
    virtual s32 IsCapturePlaying();
    virtual void RemoveMapLineCharacters();
    virtual s32 GetCaptureRecords(MapCaptureRecord **a);
    virtual s32 RecordCapture(Pokemon *a);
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
    /* 1bb8 */ s32 mDamageMosaicTimer;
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
void StartAssistTint(MapSnatch *mapSnatch, s32 assistOnly);
void UnlockMapCaptureMenu(MapSnatch *mapSnatch);
void LockMapCaptureMenu(MapSnatch *mapSnatch);

int ShowPickMessage(MapSnatch *mapSnatch, s32 b);
s32 ShouldDrawCaptureLine(MapSnatch *mapSnatch);
s32 IsCaptureLineStopped(MapSnatch *mapSnatch);
void UpdateLineStopFrames(MapSnatch *mapSnatch);
void SetCaptureLineStopping(MapSnatch *mapSnatch, s32 b);

int IsSlowMotionSkipFrame(MapSnatch *mapSnatch);

s32 GetNoMenuChoice();
int CountMarkedLineupPokemon(MapSnatch *mapSnatch);
void SpawnAssistRateEffects(MapSnatch *mapSnatch);
void QueueCaptureMosaic(MapSnatch *mapSnatch);
int IsWhiteFlashRunning(MapSnatch *mapSnatch);
void UpdateWhiteFlash(MapSnatch *mapSnatch);
void UpdateMosaicRamp(MapSnatch *mapSnatch);
void StartMosaicIncrease(MapSnatch *mapSnatch);
void StartMosaicDecrease(MapSnatch *mapSnatch);
void UpdateCaptureMenuButtons(MapSnatch *mapSnatch);
void NopSlideInMenuIcon();
void NopSlideOutMenuIcon();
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

#include "main/code_02021cc0.h"

Unk02003260A *CreateLineupPokemon(MapSnatch *mapSnatch, s32 b, Vec3 *c, Unk02003260A *d);
CaptureLine *CreateMapCaptureLine(MapSnatch *mapSnatch);
void ClearLineupPick(MapSnatch *mapSnatch);
void RequestCaptureSizedInstantMessage(MapSnatch *mapSnatch, s32 messageId, s32 messageArg);
void RequestCaptureSizedMessage(MapSnatch *mapSnatch, s32 messageId, s32 messageArg);
void RequestCaptureInstantMessage(MapSnatch *mapSnatch, s32 messageId, s32 messageArg, s32 number1, s32 number2);
void RequestCaptureMessage(MapSnatch *mapSnatch, s32 messageId, s32 messageArg, s32 number1, s32 number2);
int IsCaptureMessageBusy(MapSnatch *mapSnatch);
void CloseCaptureMessage(MapSnatch *mapSnatch);
void UpdateCaptureMessage(MapSnatch *mapSnatch);

struct Unk0204efa8D {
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

struct Unk0204efa8C {
    /* 00 */ s32 mSpecies;
    /* 04 */ u8 mIsPartner;
    /* 05 */ u8 pad_05;
    /* 06 */ s16 mMemberIndex;
};

struct Unk0204efa8E {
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

struct MapCreateParams {
    /* 000 */ s32 mMapId;
    /* 004 */ s16 mMapMissionId;
    /* 006 */ u8 pad_006[0x2];
    /* 008 */ s32 mUpdateMode;
    /* 00c */ u8 mReusesLoadedMap;
    /* 00d */ u8 mIsFreeMode;
    /* 00e */ u8 mUnk_0e;
    /* 00f */ u8 mIsCompe;
    /* 010 */ u8 mUsesCommonEntry;
    /* 011 */ u8 pad_011[0x3];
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
    /* 034 */ Unk0204efa8D mSpawns[8];
    /* 134 */ Unk0204efa8C mSecondSpawns[32];
};

MapCreateParams MakeCaptureMapParams(s16 a, Map *map, Vec3 *pos);
void ForceMapSpawns(MapMgr *mapMgr);
s32 AreMapsInSameGroup(MapMgr *mapMgr, s32 b, s32 c);
struct SaveData;
void SaveMapRandomValue(MapMgr *mapMgr, SaveData *saveData);
Map *LoadFieldMap(MapMgr *mapMgr, MapCreateParams *params, Unk020519ccB *reloadState);
Map *LoadCaptureMap(MapMgr *mapMgr, MapCreateParams *params);
void ReleaseLoadedMap(MapMgr *mapMgr, Map *map);
s32 GetMapSoundSeqId(MapMgr *mapMgr, s32 missionId, Map *map);

#include "main/code_020649b8.h"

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

#include "main/code_02053f70.h"

u16 GetMapDarkTintColor(Map *mapSnatch);
void StartMapExtraTint(Map *mapSnatch, u32 color, u32 frames);
u16 GetMapExtraTintColor(Map *mapSnatch);
u32 FindMapSpawnTypeId(Map *map, u32 b);
s32 GetMapTerrainDecelScale(void *a, u32 b);
s32 GetMapTerrainAccelScale(void *a, u32 b);
s32 GetMapTerrainSpeedScale(void *a, u32 b);
s32 GetMapTerrainDepth(void *a, u32 b);
s32 GetMapTerrainHeight(void *a, u32 b);
s32 GetMapRecordHeading(void *a, MapRecord *mapRecord);
Vec3 GetMapRecordPosition(Map *a, MapRecord *mapRecord);
s32 IsMapCollEntryEnabled(Map *map, s32 entryIndex);
void SetMapCollEntryEnabled(Map *map, s32 entryIndex, s32 enabled);
Vec3 GetMapCollEntryCenter(Map *map, s32 entryIndex);
void SetMapFgmPointVolumeScale(Map *map, s32 volume);

#include "main/code_02040018.h"

struct MapFgmSequenceParams {
    /* 00 */ u16 mId;
    /* 02 */ Unk020519ccI mSteps;
    /* 16 */ Unk020519ccI mSecondSteps;
};

s32 GetPartyExcessCount(s32 playerIndex);
void LoadMapSoundGroup(Map *map);
s32 FindMapYakumonoMessage(Map *map, Unk02003260A *character);
void StartMapSecondFgmSequence(Map *map, s32 sequenceId);
void StartMapFgmSequence(Map *map, s32 sequenceId);
s32 NopMapScriptQuery(Map *map, s32 b);
void CountMapSpeciesCapture(Map *map, Unk02003260A *character);
void StopMapAnimByIndex(Map *map, s32 index);
void StartMapAnimByIndex(Map *map, s32 index);
void SetMapBlackCover(Map *map, s32 enabled, s32 frames);
void SetMapWhiteCover(Map *map, s32 enabled, s32 frames);
void SetMapDim(Map *map, s32 enabled, s32 frames);
void SetMapGrayTint(Map *map, s32 enabled, s32 frames, s32 color);
void SetMapDarkTint(Map *map, s32 enabled, s32 frames, s32 color);
void FreeMapCellOverrides(Map *map, MapCellOverride *overrides);

struct TerrainStepEffects;

s32 GetMapSurfaceEffectId(Map *map, s32 isRiding);
u16 GetMapTerrainStepFgm(Map *a, u32 b);
TerrainStepEffects GetMapTerrainStepEffects(Map *map, s32 terrain);
s32 GetMapTerrainCaptureMapId(Map *map, s32 terrain);
MapTerrainParams *FindMapTerrainParams(Map *a, u32 b);
Vec3 ComputeMapRecordOrCenter(Map *map);

#include "main/code_02058450.h"

struct MapCellOverride {
    /* 00 */ MapCellOverride *mPrev;
    /* 04 */ MapCellOverride *mNext;
    /* 08 */ u16 mCol;
    /* 0a */ u16 mRow;
    /* 0c */ MapCellAttr *mAttr;
    /* 10 */ u16 mSavedCell;
    /* 12 */ u8 pad_12[2];
};

MapCellOverride *AllocMapCellOverrides(Map *map, int count);

int IsBoxInMapView(Map *map, Vec3 *center, int halfWidth, int halfHeight);

int IsSpanInMapView(Map *map, Vec3 *fromPoint, Vec3 *toPoint);

class MapMgr : public MapBase {
public:
    MapMgr();
    virtual ~MapMgr();
    Vec3 FindFreeMapOrigin(Vec3 *a);
    void FreeCamera(MapCamera *a);
    MapCamera *AllocCamera(s32 a);
    void DrawViewMap();
    void UpdateMapCamerasAndVolume();
    void AnimateMapsOnly();
    void UpdateAndAnimateMaps();
    void UpdateMaps(s32 a);
    void LoadMapCsv();

    /* 0x0004 */ Unk02048accH mRandom;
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
    /* 0x73c4 */ Unk02003260Q *mEvents;
    /* 0x73c8 */ s32 mYakumonoMessageCount;
    /* 0x73cc */ YakumonoMessage *mYakumonoMessages;
};

static inline Vec3 GetGhostViewOrigin() {
    if (gMapMgr->mCurrentMap) {
        return gMapMgr->mCurrentMap->mOrigin;
    }
    Vec3 z;
    z.z = 0;
    z.y = 0;
    z.x = 0;
    return z;
}
