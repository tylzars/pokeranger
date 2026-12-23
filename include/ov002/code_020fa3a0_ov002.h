#pragma once

class Map;
class UnkStruct_0204774c;
struct MapRecord;

#include "types.h"

class ModeField;

struct Unk02003260A;
struct FieldPlayer;
struct MapRecord;
struct MissionState;
class UnkStruct_02007bc4;
class Pokemon;

s32 RemapMapId(s32 mapId);
s32 GetPokemonCountOverLimit(s32 playerIndex);
void SetPartnerState107(s32 playerIndex);
UnkStruct_02007bc4 *FindRidePokemon(Map *map);
void StopPartyRide(s32 playerIndex, Vec3 pos, u8 isAnimated, u8 keepsPokemon);
void StartPartyRide(s32 playerIndex, Unk02003260A *character);
s32 IsPlayerControlDone(s32 playerIndex);
void RunPlayerInCurve(s32 playerIndex, Vec3 *b);
void RunPlayerToOffsetZ(s32 playerIndex, Vec3 *pos);
void RunPlayerToOffsetX(s32 playerIndex, Vec3 *pos);
void WalkPlayerForward(s32 playerIndex);
void SetPlayerProbeDisabled(s32 playerIndex, u8 disabled);
void RunPlayerTo(s32 playerIndex, Vec3 *pos);
void TurnPlayerTo(s32 playerIndex, Unk02003260A *character);

class Unk02108820B {
public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual class UnkStruct_02007bc4 *vfunc_0c();
};

class Unk02108820B;

class Unk021098f0A {
public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(s32 a);
};

struct Unk0210a8c0B {
    /* 00 */ s32 mUnk_00[4];
};

struct Unk0210b130C {
    /* 00 */ s32 mUnk_00[13];
};

struct Unk0210b130B {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mRecalled;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ Unk0210b130C mUnk_04;
    /* 38 */ s16 mUnk_38;
    /* 3a */ u16 mUnk_3a;
    /* 3c */ s32 mUnk_3c;
};

struct SaveDataView {
    void ResetForNextMission(s32 b);
    /* 0000 */ u8 pad_0000[0xec4];
    /* 0ec4 */ u8 mIsPartyWritten;
    /* 0ec5 */ u8 pad_0ec5[0x1];
    /* 0ec6 */ u16 mMemberCount;
    /* 0ec8 */ u8 pad_0ec8[0x18];
    /* 0ee0 */ Unk0210b130B mMembers[24];
    /* 14e0 */ u8 mIsFieldPlayerWritten;
    /* 14e1 */ u8 pad_14e1[0x2b];
    /* 150c */ u8 mIsSoundSeqsWritten;
    /* 150d */ u8 pad_150d[0xf];
    /* 151c */ u8 mIsMissionStateWritten;
    /* 151d */ u8 pad_151d[0x3];
    /* 1520 */ s32 mMissionId;
    /* 1524 */ s32 mMissionInfoIndex;
    /* 1528 */ s32 mMapId;
    /* 152c */ u8 mIsFreeMode;
    /* 152d */ u8 mUnk_152d;
    /* 152e */ u8 pad_152e[0x2];
    /* 1530 */ s32 mUnk_1530;
    /* 1534 */ s32 mUnk_1534;
    /* 1538 */ s32 mUnk_1538;
    /* 153c */ s32 mRestartScriptId;
    /* 1540 */ s32 mRestartMessageId;
    /* 1544 */ s32 mVariables[32];
    /* 15c4 */ s32 mUnk_15c4[32];
    /* 1644 */ u8 mHasMapObjectRecords;
    /* 1645 */ u8 pad_1645[0x803];
    /* 1e48 */ u8 mIsMapStateWritten;
};

#include "main/code_02003260G.h"
#include "main/code_02045bc0.h"
#include "main/code_02053f40.h"
#include "main/code_02096248.h"
#include "main/code_020b7ac8.h"
#include "main/code_020d59ac.h"

struct Billboard;
class Item;
class HeapView;

struct Unk020519ccB;

struct EncountWipeNames {
    /* 00 */ const char *mUnk_00[3];
};

struct Unk0210b9d8D {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ HeapView *mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
};

struct ClearedCharacterHandle : CharacterHandle {
    ClearedCharacterHandle() {
        mCharacter = 0;
    }
};

class CharacterJump : public ClearedCharacterHandle {
public:
    CharacterJump();
    ~CharacterJump();
    void Update();
    void Start(Unk02003260A *a, Vec3 *b, s16 c);

    /* 08 */ u8 mDone;
    /* 09 */ u8 pad_09;
    /* 0a */ s16 mJumpIndex;
    /* 0c */ s16 mJumpFrames;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ Vec3 mStartPos;
    /* 1c */ Vec3 mEndPos;
    /* 28 */ s32 mHeightPerFrame;
    /* 2c */ s32 mHeight;
    /* 30 */ HSN::FgmHandle mFgmHandle;
};

struct EncountWipeParams {
    /* 00 */ s32 mKind;
    /* 04 */ Map *mMap;
    /* 08 */ UnkStruct_0204774c *mCaptureMap;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mPosX;
    /* 14 */ s32 mPosY;
    /* 18 */ s32 mPosZ;
    /* 1c */ s32 mPokemonId;
    /* 20 */ s32 mTextId;
};

class EncountWipe : public EncountWipeParams {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    EncountWipe(EncountWipeParams *a);
    void Draw();
    void Update();
    BOOL IsDone();
    ~EncountWipe();

    /* 24 */ Billboard *mCharBillboard;
    /* 28 */ Billboard *mBgBillboard;
    /* 2c */ Billboard *mMirroredBgBillboard;
    /* 30 */ Billboard *mStandBillboard;
    /* 34 */ u8 *mEncountFile;
    /* 38 */ u8 *mCaptureonFile;
    /* 3c */ ZSortCamera mCamera;
    /* 9c */ s32 mWipeFrames;
    /* a0 */ u8 mConfirmPressed;
};

#include "main/code_0209b0fc.h"
#include "main/code_020a7828.h"
#include "main/code_0201f150.h"
#include "main/code_02092d04.h"

struct SaveData;
struct SaveDataView;
struct GameData;
class MapSnatch;

struct Unk020af558A;
class MapCamera;
class EncountWipe;

struct HelperSlot {
    HelperSlot() {
        mUnk_00.mCharacter = 0;
    }

    /* 00 */ CharacterHandle mUnk_00;
    /* 08 */ s32 mStartDelay;
};

struct CaptureResult {
    CaptureResult() {
        mCharacter = 0;
    }

    /* 00 */ s32 mPokemonId;
    /* 04 */ u8 mCaptured;
    /* 05 */ u8 pad_05[0x3];
    union {
        /* 08 */ s32 mCharacter;
        /* 08 */ CharacterHandle mUnk_08B;
    };
};

struct UsedPokemon {
    /* 00 */ s16 mMemberIndex;
    /* 02 */ u16 mPokemonId;
};

struct MessagePair {
    /* 00 */ s32 mFirstNameId;
    /* 04 */ s32 mSecondNameId;
};

class Unk020fdeb4B;

class Unk0210b9d8C {
public:
    virtual void func_v0();
    virtual void func_v1();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v6();
    virtual void func_v7();
    virtual void func_v8();
    virtual void func_v9();
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17(s32 a, s32 b);
};

struct QueuedScript {
    /* 00 */ u8 mLowPriority;
    /* 01 */ u8 pad_01[0x3];
    /* 04 */ s32 mScript;
    /* 08 */ Unk02003260A *mOwner;
};

struct FieldPlayer {
    FieldPlayer(s32 b, ModeField *c);
    ~FieldPlayer();

    void ClearNextRecordName() {
        func_020d59ac(mNextRecordName, "");
    }
    void SetRestartScript();
    void NopFieldPlayer(s32 b);
    s32 GetReleaseCount();
    void CreatePartyMap();
    void CreateTrial();
    void RequestAllStopFollowing();
    void RequestRecall();
    BOOL StartQueuedScripts();
    BOOL HasQueuedScript();
    void ClearQueuedScripts(BOOL a);
    void QueueScript(s32 a, Unk02003260A *b, u8 c);
    s32 UpdateSoloAction();
    s32 SpawnCarriedPokemon(MapRecord *a, MapSnatch *b);
    s32 SetEnabledFlag16(s32 a);
    s32 SetEnabledFlag8(s32 a);
    s32 SetEnabledFlag4(s32 a);
    s32 SetEnabledFlag2(s32 a);
    s32 SetEnabledFlag32(s32 a);
    s32 SetEnabledFlag1(s32 a);
    void NopMissionClearTelop();
    void RequestMissionClearTelop(s32 a);
    BOOL IsTelopDone();
    void RequestTelop(s32 a);
    s32 RequestReload();
    s32 StopMenuTint();
    void SetMenuBlocked(u8 a);
    s32 RequestMenuOpen(s32 a);
    s32 SetHelpDoneScript(s32 a);
    s32 SetHelpMessage(s32 a, Pokemon *b, Pokemon *c, Pokemon *d);
    s32 AddMessagePair(Pokemon *a, Pokemon *b);
    s32 StartTalk(s32 a, Unk02003260A *b);
    BOOL IsCompeRunning();
    s32 CancelCompe();
    s32 RequestCompe(s32 a);
    s32 RequestIndexedMapChangeNoScript(s32 a, u8 b);
    s32 RequestMapChangeWithArrival(s32 a, const char *b, s32 c);
    s32 RequestIndexedMapChange(s32 a, u8 b, u8 c);
    s32 RequestMapChangeWithCharacter(s32 a, Pokemon *b, u8 c, u8 d);
    s32 RequestMapChangeByName(s32 a, const char *b, s32 c);
    s32 RequestMapChangeByEntry(s32 a, s32 b);
    s32 StartSoloAction(u32 a);
    s32 RequestMemberAsk(u32 a, s32 b);
    Map *CreateCaptureMap();
    s32 RecordNewPokemon();
    void StartCapture();
    void EndEncountWipe();
    BOOL UpdateEncountWipe();
    s32 GetPlayerTrialTime();
    s32 GetTrialRemovedCount();
    void AddTrialScore(s32 b);
    s32 GetTrialScore();
    u8 IsKeepingBestResults();
    s32 UpdateCompeTimer();
    void AddCompeScore(s32 b);
    void InitCompe(s32 b);
    BOOL IsSaveDone();
    s32 RequestSave(s32 b, s32 c);
    void RequestTrial(Unk020fb90cC *b);
    s32 UpdateSelectionTimer();
    s32 UpdateDelayedScripts();
    s32 TryStartMemberAction();
    Unk02003260A *FindActionObject(s32 b, s32 c);
    void SetOtherCharactersHidden(s32 b, Unk02003260A *c, Unk02003260A *d, s32 f, s32 e);
    s32 SetMenuItem18Enabled(s32 b);
    s32 SetMenuItem19Enabled(s32 b);
    s32 PickRandomMember(s32 *b, s32 c);
    void AddLeavingMember(u32 b);
    s32 TryRemoveMember(u32 b, s32 c);
    s32 RequestRemoveMember(u32 b);
    void SetPartyCyanOutline(s32 b);
    BOOL CanRemoveHelper(Unk02003260A *b);
    BOOL IsHelper(Unk02003260A *b);
    void RemoveHelper(Unk02003260A *b);
    s32 AddHelper(Unk02003260A *b);
    BOOL CanAddHelper();
    BOOL IsNotHelping();
    BOOL IsHelpRunning();
    void ApplyCaptureResult();
    void StartEncountWipe();
    void EndCapturePokemon(s32 b);
    s32 StartCapturePokemon();
    void RequestCapture(CaptureRequest *b, u8 c);
    void RequestCaptureAt(Vec3 *b, void *c, u8 d);
    BOOL IsHelpIdle();
    BOOL AreHelpersReady();
    s32 GetHelpActionKind();
    BOOL IsDraggingOrHelping();
    BOOL IsIdle();
    void Draw();
    void PrepareDraw();
    void NopByState();
    ModeField *func_ov002_02106034();
    ModeField *func_ov002_021061b4();
    BOOL IsAutoMode();
    void UpdateHealing();
    void UpdateTelop();
    BOOL IsMosaicShakeRequested();
    void RequestMapLoad();
    void ReleaseMap();
    void LoadScriptFields(Unk020519ccB *b);
    void StoreScriptFields(Unk020519ccB *b);
    s32 ResetCameraToPlayer(s32 b);
    void ClearSelectionsIfIdle(s32 b);
    void ClearSelections(u32 b);
    s32 UpdateLeavingCharacters();
    void UpdateHelpers();

    /* 000 */ ModeField *mModeField;
    /* 004 */ s32 mState;
    /* 008 */ s32 mStep;
    /* 00c */ u8 mPlayerIndex;
    /* 00d */ u8 mDisabledFlags;
    /* 00e */ u8 mDraggingMember;
    /* 00f */ u8 mPrevDraggingMember;
    /* 010 */ u8 mCaptureRequested;
    /* 011 */ u8 mCaptureForced;
    /* 012 */ u8 mMenuOpenRequested;
    /* 013 */ u8 mMenuBlocked;
    /* 014 */ u8 mReloadRequested;
    /* 015 */ u8 mRecallRequested;
    /* 016 */ u8 pad_016[0x2];
    /* 018 */ s32 mUnk_18;
    union {
        /* 01c */ Map *mMap;
        /* 01c */ MapSnatch *mUnk_1cC;
    };
    union {
        /* 020 */ s32 mCamera;
        /* 020 */ MapCamera *mUnk_20B;
        /* 020 */ MapCamera *mUnk_20C;
    };
    /* 024 */ HSN::FgmHandle mFgmHandles[4];
    /* 064 */ s32 mPrevMapId;
    /* 068 */ s32 mNextMapId;
    /* 06c */ char mNextRecordName[0x10];
    /* 07c */ u8 mFadesOnExit;
    /* 07d */ u8 mMapExitKind;
    /* 07e */ u8 mUnk_7e;
    /* 07f */ u8 mUnk_7f;
    /* 080 */ BgAnimCommand *mUnk_80;
    /* 084 */ s16 mExitKind;
    /* 086 */ s16 mNextArrivalKind;
    union {
        /* 088 */ s32 mCarriedCharacter;
        /* 088 */ CharacterHandle mUnk_88B;
    };
    union {
        struct {
            /* 090 */ s32 mExitPosX;
            /* 094 */ s32 mExitPosY;
            /* 098 */ s32 mExitPosZ;
        };
        /* 090 */ Vec3 mUnk_90B;
    };
    union {
        /* 09c */ Unk0210b9d8C *mNextMapIndex;
        /* 09c */ s32 mUnk_9cB;
    };
    /* 0a0 */ s8 mNextRecordIndex;
    /* 0a1 */ u8 mArrivalDelay;
    /* 0a2 */ s16 mArrivalKind;
    union {
        /* 0a4 */ s32 mCarriedPokemonId;
        /* 0a4 */ Unk02003260A *mUnk_a4B;
    };
    /* 0a8 */ u8 mUsesArrivalRecord;
    /* 0a9 */ u8 mRunsEntryScript;
    /* 0aa */ u8 mCompeStartRequested;
    /* 0ab */ u8 mFollowersRecalled;
    /* 0ac */ s32 mTalkMessageId;
    union {
        /* 0b0 */ s32 mTalkCharacter;
        /* 0b0 */ CharacterHandle mUnk_b0B;
    };
    union {
        /* 0b8 */ s32 mTalkPlayerCharacter;
        /* 0b8 */ CharacterHandle mUnk_b8B;
    };
    /* 0c0 */ s32 mMessagePairCount;
    /* 0c4 */ MessagePair mMessagePairs[0x18];
    /* 184 */ u8 mCancelsIdleScript;
    /* 185 */ u8 pad_185[0x3];
    /* 188 */ s32 mIdleScriptId;
    /* 18c */ s32 mIdleScriptDelay;
    /* 190 */ s32 mIdleScriptTimer;
    /* 194 */ s32 mDelayedScriptTimer;
    /* 198 */ s32 mDelayedScriptId;
    /* 19c */ QueuedScript mQueuedScripts[4];
    /* 1cc */ u8 mKeepsCaptureEndScript;
    /* 1cd */ u8 pad_1cd[0x3];
    /* 1d0 */ s32 mCaptureEndScriptId;
    /* 1d4 */ u8 mEndRequested;
    /* 1d5 */ u8 pad_1d5[0x3];
    union {
        /* 1d8 */ Map *mCaptureMap;
        /* 1d8 */ UnkStruct_0204774c *mUnk_1d8B;
    };
    /* 1dc */ u8 pad_1dc[0xc];
    /* 1e8 */ EncountWipe *mEncountWipe;
    /* 1ec */ CaptureRequest mCaptureOwner;
    union {
        /* 2bc */ u8 mUnk_2bc;
        /* 2bc */ s32 mUnk_2bcB;
    };
    /* 2c0 */ u16 mResultPlayerIndex;
    /* 2c2 */ u16 mResultPokemonCount;
    /* 2c4 */ u16 mUnk_2c4;
    /* 2c6 */ u16 mUnk_2c6;
    /* 2c8 */ u16 mUnk_2c8;
    /* 2ca */ u8 pad_2ca[0x2];
    /* 2cc */ CaptureResult mResults[8];
    /* 34c */ s16 mUsedPokemonCount;
    /* 34e */ u16 mNewPokemonCount;
    /* 350 */ s32 mNewPokemonIds[8];
    /* 370 */ UsedPokemon mUsedPokemon[32];
    /* 3f0 */ u8 mTrialRequested;
    /* 3f1 */ u8 pad_3f1[0x3];
    /* 3f4 */ Unk020fb90cC mTrialParams;
    /* 414 */ u8 mCleared;
    /* 415 */ u8 mUnk_415;
    /* 416 */ u8 mKeepsBestResults;
    /* 417 */ u8 mUnk_417;
    /* 418 */ s32 mScore;
    /* 41c */ s32 mUnk_41c;
    /* 420 */ u32 mPlayFrames;
    /* 424 */ s32 mTrialTime;
    /* 428 */ Trial *mTrial;
    /* 42c */ s32 mUnk_42c;
    /* 430 */ s32 mUnk_430;
    /* 434 */ ClearedCharacterHandle mUnk_434;
    /* 43c */ ClearedCharacterHandle mPressedCharacter;
    /* 444 */ ClearedCharacterHandle mPointedCharacter;
    /* 44c */ ClearedCharacterHandle mSelectedMember;
    /* 454 */ ClearedCharacterHandle mActionObject;
    /* 45c */ u8 pad_45c[0xc];
    /* 468 */ MapFgmHandle mFgmHandle;
    /* 488 */ u16 mSelectionTimer;
    /* 48a */ u16 mUnk_48a;
    /* 48c */ HelperSlot mHelpers[6];
    /* 4d4 */ s32 mHelpState;
    /* 4d8 */ Yakumono *mActionYakumono;
    /* 4dc */ u8 mHelpDoneRequested;
    /* 4dd */ u8 mHelpSucceeded;
    /* 4de */ u8 mCameraMoved;
    /* 4df */ u8 mHelpFrames;
    /* 4e0 */ s32 mHelpMessageId;
    /* 4e4 */ s32 mHelpMessageArg3;
    /* 4e8 */ s32 mHelpMessageArg4;
    /* 4ec */ s32 mHelpMessageArg2;
    /* 4f0 */ s32 mHelpDoneScriptId;
    /* 4f4 */ CharacterJump mJumps[2];
    /* 574 */ Vec3 mJumpEndPos;
    /* 580 */ s32 mUnk_580;
    /* 584 */ s32 mUnk_584;
    /* 588 */ s32 mRemoveMemberIndex;
    /* 58c */ ClearedCharacterHandle mLeavingCharacters[8];
    /* 5cc */ s16 mLeavingFrames[8];
    /* 5dc */ Map *mPartyMap;
    /* 5e0 */ u8 mPartyOverLimit;
    /* 5e1 */ u8 pad_5e1;
    /* 5e2 */ s16 mRemoveMemberTimer;
    /* 5e4 */ s32 mEntryScriptId;
    union {
        /* 5e8 */ void *mLoadedSave;
        /* 5e8 */ GameData *mUnk_5e8B;
    };
    /* 5ec */ s32 mRestartScriptId;
    /* 5f0 */ u8 mUnk_5f0;
    /* 5f1 */ u8 mUnk_5f1;
    /* 5f2 */ u8 mMemberAskRequested;
    /* 5f3 */ u8 pad_5f3;
    /* 5f4 */ s16 mAskedMemberIndex;
    /* 5f6 */ u8 pad_5f6[0x2];
    union {
        /* 5f8 */ s32 mSoloMember;
        /* 5f8 */ CharacterHandle mUnk_5f8B;
    };
    /* 600 */ HSN::FgmHandle *mSoloActionObject;
    /* 604 */ s32 mCompeTimer;
    /* 608 */ s32 mCompeScriptId;
    /* 60c */ u8 mCompeTimeUp;
    /* 60d */ u8 mCompeCancelled;
    /* 60e */ u8 mCompeKnockedOut;
    /* 60f */ u8 pad_60f;
    /* 610 */ s32 mCompeScore;
    /* 614 */ s32 mCompeCaptureCount;
    /* 618 */ u8 mMissionClearTelopRequested;
    /* 619 */ u8 mTelopRequested;
    /* 61a */ u8 mItemRequested;
    /* 61b */ u8 mEffectRequested;
    /* 61c */ u8 mEffectCount;
    /* 61d */ u8 pad_61d;
    /* 61e */ u16 mUnk_61e;
    /* 620 */ Unk020af558A *mEffects;
    /* 624 */ s32 mPrevHeading;
    /* 628 */ u16 mTelopCode;
    /* 62a */ u16 mTelopStep;
    /* 62c */ s32 mItemKind;
    /* 630 */ Item *mItem;
    /* 634 */ s32 mMenuCloseScriptId;
    /* 638 */ s32 mCaptureBlockScriptId;
    /* 63c */ s32 mHealAmount;
    /* 640 */ s16 mHealTimer;
    /* 642 */ u8 mHealShowsEffect;
    /* 643 */ u8 pad_643;
    /* 644 */ s32 mSaveKind;
    /* 648 */ u32 mUnk_648;
    /* 64c */ s32 mUnk_64c;
    /* 650 */ GameData *mSaveCommonData;
    union {
        /* 654 */ SaveData *mSaveData;
        /* 654 */ SaveDataView *mUnk_654B;
    };
    /* 658 */ u8 pad_658[0x4];
};

void MakeRoomInParty(s32 playerIndex);
Vec3 RoundDownVec(Vec3 *pos);

#include "main/code_02090d04.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"

Vec3 FindFreePosBeside(Map *map, Vec3 *from, Vec3 *center);
void FinishFieldYakumonoAbility(Yakumono *yakumono, Character *character);
s32 IsFieldYakumonoAbilityDone(Yakumono *yakumono);
void StartFieldYakumonoAbility(Yakumono *yakumono, Character *character);
void MoveCharacterTo(void *unused, Unk02003260A *character, Unk02003260A *anchor);
void MoveCharacterNear(void *unused, Unk02003260A *character, Unk02003260A *anchor);

class Unk020fdeb4B {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual void vfunc_5();
    virtual void vfunc_6();
    virtual s32 vfunc_7();
    virtual void vfunc_8();
    virtual void vfunc_9();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual s32 vfunc_21(s32 a);
    virtual void vfunc_22();
    virtual s32 vfunc_23();
    virtual s32 vfunc_24();
    virtual s32 vfunc_25();
    virtual void vfunc_26(s32 a);
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual s32 vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual s32 vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual s32 vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual s32 vfunc_80(Vec3 **a);
};

void MakeRoomInParty(s32 playerIndex);

#include "main/code_0201a654.h"
#include "main/code_0201dba4.h"
#include "main/code_0206fd84.h"
#include "main/code_020148d4.h"
#include "main/code_020b20b0.h"

struct Unk020ff9c8K {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ u8 *mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
};

struct Unk020ffd24A {
    /* 00 */ s32 mUnk_00[3];
};

class Unk0210b9d8C;

s32 func_ov002_021001a4(FieldPlayer *a);
s32 GetPokemonCountOverLimit(s32 playerIndex);
void SetPartnerState107(s32 playerIndex);
void RunPlayerToOffsetZ(s32 playerIndex, Vec3 *pos);
void RunPlayerToOffsetX(s32 playerIndex, Vec3 *pos);
void WalkPlayerForward(s32 playerIndex);

class MapMgr;
struct Party;
struct PlayerRecord;
struct PlayStats;
class MapYakumonoList;
class MapItemList;
class Unk020519ccH;
class Unk020519ccK;
struct InfoHpGauge;
struct Unk020f18b4;
struct MenuMgr;
struct StreamSound;
struct TrialData;
struct InputMgr;
class UnkStruct_020f18c8;

StreamSound *GetStreamSound();
UnkStruct_020f18c8 *GetModeMgr();
void SetMapTint0Disabled(Unk02003260A *character, s32 enabled);
void SetWeatherLayersHidden(Map *character, u8 value);
MenuMgr *GetMenuMgr();
MapMgr *GetMapMgr();
Unk020f18b4 *GetMissionData();
MissionState *GetMissionState();
PlayStats *GetPlayStats();
TrialData *GetTrialData();
void SetHitDisabled(Unk02003260A *character, u8 value);
Party *GetPartyAt(Party *parties, s32 playerIndex);
Party *GetParties(GameData *gameData);
u16 GetPlayerInputIndex(GameData *gameData, s32 playerIndex);
InputMgr *GetInputMgr();
PlayerRecord *GetPlayerRecord(GameData *gameData, s32 playerIndex);
GameData *GetGameData();
void LoadPlayerMap(FieldPlayer *fieldPlayer, Unk020519ccB *saveData);

BOOL IsTouchPathBlocked(s32 playerIndex, Unk020346f0D *touchPos, Unk02003260A *character);
s32 IsAllowedCharacter(UnkStruct_02007bc4 *character);

#include "main/code_02003260.h"
#include "main/code_02014158.h"
#include "main/code_02095958.h"
#include "main/code_02046ed8.h"
#include "main/code_02063c04.h"
#include "main/code_02096af4.h"
#include "main/code_020147d4.h"
#include "main/code_02098a3c.h"
#include "main/code_02097f4c.h"
#include "main/code_020697bc.h"
#include "main/code_02064648.h"

struct MissionState;
struct Unk020fb90cC;
struct MapRecord;

class Unk0210b404B {
public:
    virtual void func_v0();
    virtual void func_v1();
    virtual void func_v2();
    virtual void func_v3();
    virtual s32 func_v4();
};

struct Unk0210b870B {
    Unk0210b870B() {}
    ~Unk0210b870B() {}
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
};

void DetachAllPartiesFromSpawns();
void ModeFieldVBlank();

class ModeFieldInit : public Mode {
public:
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    ModeFieldInit();
    virtual ~ModeFieldInit() {}
};

struct Unk0210b9d8F : public EffectCsvTables {
    Unk0210b9d8F() {
        LoadEffectCsvTables(this);
    }
    ~Unk0210b9d8F() {
        ReleaseEffectCsvTables(this);
    }
};

struct Unk0210b9d8I : public CharacterHandle {
    Unk0210b9d8I() {
        mCharacter = 0;
    }
};

struct Unk0210b9d8G : public PlayerData {
    Unk0210b9d8G() {
        LoadPlayerData(this);
    }
    ~Unk0210b9d8G() {
        DestructPlayerData((Unk020147b4A *) this);
    }
};

struct Unk0210b9d8H : public MapObjectRecordView {
    Unk0210b9d8H() {
        InitMapObjectRecords((u8 *) this);
    }
    ~Unk0210b9d8H() {
        ReleaseMapObjectRecords((u8 *) this);
    }
};

class ModeField : public ModeFieldInit, public TPTargetMgr {
public:
    class TPTargetHpgauge : public TPTarget {
    public:
        TPTargetHpgauge();
        virtual ~TPTargetHpgauge();
        virtual s32 func_v4(s32 a, s32 b);
        virtual s32 TryTouch(s32 a, s32 b);
    };

    ModeField();
    virtual ~ModeField();
    virtual s32 SetPlayerDragVisible(s32 b, u8 c);
    virtual s32 SetPlayerPriorityLimit(s32 b, s32 c);
    virtual void RequestMission(s32 b, s32 c);
    virtual void FinishMission();
    virtual void FinishMissionAndChangeMap(s32 b, u8 c);
    virtual void FinishAndStartMission(s32 b, s32 c);
    virtual void FinishDeliveryMission();
    virtual void FreezeMap();
    virtual void FreezeMapUpdate();
    virtual void UnfreezeMap();
    virtual void RequestExit();
    virtual s32 RequestMemberAsk(s32 a, u32 b, s32 c);
    virtual s32 StartSoloAction(s32 a, s32 b);
    virtual s32 RequestMapChangeByEntry(s32 a, s32 b, s32 c);
    virtual s32 RequestMapChangeByName(s32 a, s32 b, const char *c, s32 d);
    virtual s32 RequestMapChangeWithCharacter(s32 a, s32 b, Pokemon *c, u8 d, u8 e);
    virtual s32 RequestIndexedMapChange(s32 a, s32 b, u8 c, u8 d);
    virtual s32 RequestMapChangeWithArrival(s32 a, s32 b, const char *c, s32 d);
    virtual s32 RequestIndexedMapChangeNoScript(s32 a, s32 b, u8 c);
    virtual s32 RequestCompe(s32 a, s32 b);
    virtual s32 CancelCompe(s32 a);
    virtual s32 IsCompeRunning(s32 a);
    virtual s32 GetCompeScore(s32 a);
    virtual s32 GetCompeTimer(s32 a);
    virtual s32 IsKeepingBestResults(s32 a);
    virtual s32 GetTrialScore(s32 a);
    virtual void AddTrialScore(s32 a, s32 b);
    virtual s32 GetTrialRemovedCount(s32 a);
    virtual s32 GetPlayerTrialTime(s32 a);
    virtual void NopModeBase(s32 a, s32 b);
    virtual s32 StartTalk(s32 a, s32 b, Unk02003260A *c);
    virtual s32 AddMessagePair(s32 a, Pokemon *b, Pokemon *c);
    virtual s32 SetHelpMessage(s32 a, s32 b, Pokemon *c, Pokemon *d, Pokemon *e);
    virtual s32 SetHelpDoneScript(s32 a, s32 b);
    virtual s32 RequestMenuOpen(s32 a, s32 b);
    virtual s32 StopMenuTint(s32 a);
    virtual void SetMenuBlocked(s32 a, u8 b);
    virtual s32 RequestReload(s32 a);
    virtual s32 ShowCharacterInMenu(s32 a, Pokemon *b);
    virtual s32 OpenPlayerCaptureMenu(s32 a);
    virtual s32 OpenPlayerNoteTapMenu(s32 a);
    virtual s32 CloseLocalMenu(s32 a);
    virtual s32 SetupCaptureMenuButtons(s32 a);
    virtual s32 SetMenuItem19Enabled(s32 a, s32 b);
    virtual s32 SetMenuItem18Enabled(s32 a, s32 b);
    virtual s32 SetCaptureMenuLocked(s32 a, s32 b);
    virtual s32 SetEnabledFlag1(s32 a);
    virtual s32 SetEnabledFlag2(s32 a);
    virtual s32 SetEnabledFlag4(s32 a);
    virtual s32 SetFreezeFlag4(s32 a);
    virtual CaptureRequest MakeCaptureRequest(Vec3 *a, Pokemon *b);
    virtual s32 TryRequestCaptureAt(s32 b, Vec3 *c, Unk0210b404B *d);
    virtual s32 ForceCaptureAt(s32 b, Vec3 *c, Unk0210b404B *d);
    virtual s32 RequestCapture(CaptureRequest *b);
    virtual s32 *GetCaptureResult(s32 a);
    virtual s32 RequestTrial(Unk020fb90cC *b);
    virtual u8 *GetTrialResult(s32 a);
    virtual u8 *GetCompeResult(s32 a);
    virtual void RequestTelop(s32 a, s32 b);
    virtual s32 IsTelopDone(s32 a);
    virtual void RequestMissionClearTelop(s32 a, s32 b);
    virtual void RequestItem(s32 a, s32 b);
    virtual void RequestEffects(s32 a, u8 b);
    virtual s32 IsIdle(s32 a);
    virtual u8 IsCaptureRequested(s32 a);
    virtual u8 IsTrialRequested(s32 a);
    virtual s32 IsDraggingOrHelping();
    virtual void RequestHelpDone(s32 a);
    virtual void SetCaptureEndScript(s32 a, s32 b, u8 c);
    virtual s32 GetCaptureEndScript(s32 a);
    virtual void SetIdleScript(s32 a, s32 b, s32 c, u8 d);
    virtual s32 GetIdleScript(s32 a);
    virtual void SetDelayedScript(s32 a, s32 b, s32 c);
    virtual s32 GetDelayedScript(s32 a);
    virtual void SetMenuCloseScript(s32 a, s32 b);
    virtual void SetCaptureBlockScript(s32 a, s32 b);
    virtual s32 PickLineupPokemon(s32 a, Pokemon *b);
    virtual s32 AddUsedPokemon(s32 a, Pokemon *b, s32 c);
    virtual s32 func_v78(s32 a, Pokemon *b);
    virtual s32 func_v79(s32 a);
    virtual void func_v80(s32 a);
    virtual void RequestCaptureEnd(s32 a);
    virtual void SetOverrideSoundSeq(s32 a, s32 b);
    virtual void SetBaseSoundSeq(s32 a, s32 b);
    virtual void StartSoundSeqById(s32 a, s32 b);
    virtual void StopCurrentSoundSeq(s32 a);
    virtual s32 GetSoundSeqId();
    virtual s32 GetBaseSoundSeqId();
    virtual s32 RequestRemoveMember(s32 a, u32 b);
    virtual s32 GetCaptureTime(s32 a);
    virtual s32 IsCaptureTimed(s32 a);
    virtual s32 IsPointOnCaptureMenu(s32 a, s32 b);
    virtual void StartScreenTelop(s32 a, s32 b);
    virtual s32 IsScreenTelopDone();
    virtual s32 GetCamera(s32 a);
    virtual void ResetCameraToPlayer(s32 a, s32 b);
    virtual s32 RequestSave(s32 b, s32 c);
    virtual s32 IsSaveDone();
    virtual void FillSaveData(SaveData *b);
    virtual void RequestStaffroll(s32 a);
    virtual void SetMenuOpenMode(s32 a);
    virtual void SetTouchDragDisabled(u8 a);
    virtual void SetMessagesDisabled(u8 a);
    virtual void SetMessageCharacter(Unk02003260A *a);
    virtual void SetHpGaugeEnabled(u8 a);
    virtual void SetHpGaugeShowNowRequested(u8 a);
    virtual void SetMenuSaveEnabled(u8 a);
    virtual u8 IsMenuSaveEnabled();
    virtual void AddHealAmount(s32 a, s32 b, u8 c);
    virtual BOOL IsHealDone(s32 a);
    virtual void SetRestartScript(s32 a);
    virtual void StartScriptThread(s32 b, s32 c, Unk02003260A *d);
    virtual void func_v112(s32 b, s32 c, Unk02003260A *d, u8 e);
    virtual s32 RequestMenu(s32 b, s32 c, s32 d, s32 e);
    virtual s32 GetReleaseCount(s32 b);
    virtual void RequestRecall(s32 b);
    virtual FactoryBase *UpdateMode();
    virtual void DrawMode();
    virtual void StartDrag(s32 a);
    virtual void SetHoldAfterDrag(s32 a, u8 b);
    virtual void StopDrag(s32 a);
    virtual void FinishDrag(s32 a);
    virtual void SetDragLocked(s32 a, u8 b);
    virtual void SetDragStartPoint(s32 a, Vec3 *b);
    virtual void SetDragEndPoint(s32 a, Vec3 *b);
    virtual void DrawDrag(s32 a);
    virtual void NopAfterPlayerTouch(s32 a);
    virtual void SetDragHidden(s32 a, u8 b);
    virtual s32 OnTouchPressed(s32 b, Unk020346f0D *c0, TPTarget *d0);
    virtual s32 OnTouchReleased(s32 b, TPTarget *c0);
    virtual s32 OnTouchDown(s32 b, TPTarget *c0);
    void UpdateHpGaugeSlide();
    void SetHpGaugeShowRequested(u8 b);
    void func_ov002_02106e98(u8 b);
    void SetHpGaugeHideRequested(u8 b);
    void ClearHpGaugeHidden();
    s32 IsFieldDetailMenuOpen(u8 b);
    s32 IsPlayerMenuOpen(u8 b);
    void ClosePlayerMenu(u8 b);
    void OpenPlayerMenu(u8 b, s32 c);
    s32 OpenMenuMiniMap(s32 b, Map *c);
    s32 OpenPlayerContestMenu(s32 b);
    BOOL SetFreezeFlag16(s32 b);
    BOOL SetFreezeFlag2(s32 b);
    BOOL SetFreezeFlag1(s32 b);
    BOOL SetFreezeFlag8(s32 b, s32 c);
    void ClearFreezeFlags();
    s32 PlacePartyOnMap(s32 b, MapRecord *c, Map *d, s32 e, s32 f);
    void RequestPlayerMapLoads();
    void ReleasePlayerMaps();
    void ReleasePlayers();
    void ApplyPlayerSaveData(SaveData *b);
    void CreatePlayers();
    void ResetPlayerValues(s32 b);
    void RequestMissionReload(s32 b, s32 c);
    s32 IsMenuRequestDone();
    void UpdateMenuRequest();
    s32 StartTouchState9(s32 b, Unk02108820B *c);
    s32 UpdateTouchState71(s32 b, Unk02108820B *c);
    s32 StopTouchState71(s32 b, Unk02108820B *c);
    s32 StartTouchState71(s32 b, Unk02108820B *c);
    s32 StopTouchState16(s32 b, Unk02108820B *c);
    s32 UpdateTouchState16(s32 b, Unk02108820B *c);
    s32 StartTouchState16(s32 b, Unk02108820B *c);
    s32 StopTouchWhileHelping(s32 b, Unk02108820B *c);
    s32 UpdateTouchWhileHelping(s32 b, Unk02108820B *c);
    s32 StartTouchWhileHelping(s32 b, Unk02108820B *c);
    s32 StopTouchState1(s32 b, Unk02108820B *c);
    s32 UpdateTouchState1(s32 b, Unk02108820B *c);
    s32 StartTouchState1(s32 b, Unk020346f0D *c, Unk02108820B *d);

    /* 00c8 */ DataFileCache mDataFileCache;
    /* 00d0 */ MissionState *mUnk_00d0;
    /* 00d4 */ Unk0210b9d8G mPlayerData;
    /* 00e4 */ Unk0210b9d8H mMapObjectRecords;
    /* 00f4 */ u8 pad_00f4[0x7f0];
    /* 08e4 */ Unk0210b9d8F mEffectCsvTables;
    /* 0910 */ MapMgr mMapMgr;
    /* 7ce0 */ MsgWindowMgr mMsgWindowMgr;
    /* b2c4 */ ModeMessageArgs mMessageArgs;
    /* b2f0 */ MessageTextMgr mMessages;
    /* b320 */ Unk020f4754B mWindowMgr;
    /* b38c */ Telop mTelop;
    /* b974 */ s32 mUnk_b974;
    /* b978 */ s32 mReloadPlayer;
    /* b97c */ s32 mReloadMapId;
    /* b980 */ s32 mUnk_b980;
    /* b984 */ s32 mUnk_b984;
    /* b988 */ s32 mUnk_b988;
    /* b98c */ u8 mUnk_b98c;
    /* b98d */ u8 mUnk_b98d;
    /* b98e */ u8 mUnk_b98e;
    /* b98f */ u8 mExitRequested;
    /* b990 */ Unk0210b9d8I mMessageCharacter;
    /* b998 */ u8 mMessagesDisabled;
    /* b999 */ u8 mTouchDragDisabled;
    /* b99a */ u8 mMenuSaveEnabled;
    /* b99b */ u8 mHpGaugeHidden;
    /* b99c */ u8 mHpGaugeHideRequested;
    /* b99d */ u8 mUnk_b99d;
    /* b99e */ u8 mHpGaugeShowRequested;
    /* b99f */ u8 mHpGaugeEnabled;
    /* b9a0 */ u8 mHpGaugeShowNowRequested;
    /* b9a1 */ u8 pad_b9a1[0x1];
    /* b9a2 */ u16 mHpGaugeShowTimer;
    /* b9a4 */ u16 mHpGaugeDeleteTimer;
    /* b9a6 */ u8 mFreezeFlags;
    /* b9a7 */ u8 mSaveStep;
    /* b9a8 */ HeapBlock **mPaletteBlock;
    /* b9ac */ void *mSaveBuffer;
    /* b9b0 */ SaveData *mSaveData;
    /* b9b4 */ s32 mLoadResult;
    /* b9b8 */ TouchLine mTouchLines[1];
    /* bf90 */ s32 mState;
    /* bf94 */ u16 mMenuRequestTimer;
    /* bf96 */ u8 pad_bf96[0x2];
    /* bf98 */ s32 mMenuRequest;
    /* bf9c */ union {
        s32 mUnk_bf9c;
        u16 mUnk_bf9cB[2];
    };
    /* bfa0 */ union {
        s32 mUnk_bfa0;
        u8 mUnk_bfa0B;
    };
    /* bfa4 */ FieldPlayer *mPlayers[1];
    /* bfa8 */ MenuMgr *mMenuMgr;
    /* bfac */ TPTargetHpgauge mTPTargetHpgauge;
};
