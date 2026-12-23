#pragma once

#include "types.h"
#include "Character/character_handle_struct.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "fixed_vector_operations.h"
#include "Math/random.h"
#include "Graphics/palette_blend.h"
#include "Graphics/texture_vram.h"
#include "Runtime/array_runtime.h"
#include "Graphics/color_fade_class.h"
#include "Input/tp_target_mgr.h"
#include "Sprite/billboard_animator.h"
#include "Collision/cell_terrain.h"
#include "Effect/effect_handle.h"
#include "File/data_file_cache.h"
#include "Character/character.h"
#include "Player/player_pad.h"
#include "Graphics/shadow_settings.h"
#include "Character/character_handle.h"
#include "Camera/map_camera.h"
#include "Memory/new_and_delete.h"
#include "Character/character_script_remove.h"

struct ObjDescEntry;

struct OutlineColorPulse {
    /* 0x00 */ u16 mFirstColor;
    /* 0x02 */ u16 mSecondColor;
    /* 0x04 */ u32 mFadeFrameCount;
};

class Map;
class Player;
struct MapSpawnMgr;
struct Billboard;
struct ObjDescEntry;
struct MissionDataView;
class Control;
struct CachedDataFileRef;
struct ScriptThread;
struct MissionState;

struct PlayerParams;
struct NpcParams;
struct CharacterTableRow;

struct RecentPosition {
    /* 0x00 */ s32 mX;
    /* 0x04 */ s32 mZ;
};

// StatusValues::mStatusFlags
#define PLAYER_STATUS_FLAG_HOVERING 1
struct StatusValues {
    /* 0x00 */ u16 mSleepStatus;
    /* 0x02 */ u16 mConditionFlag20Status;
    /* 0x04 */ u16 mConditionFlag80Status;
    /* 0x06 */ u16 mCondition4Timer;
    /* 0x08 */ u16 mSlowTimer;
    /* 0x0a */ u16 mStatusFlags;
// CharacterTableRow::mTouchShapeKind and the touch shape of an item description
#define TOUCH_KIND_NONE 0
#define TOUCH_KIND_ROUND 1
#define TOUCH_KIND_RECT 2
// mSecondBgKind: the second background gets priority 1.
#define SECOND_BG_KIND_FRONT 1
};

class Pokemon;


struct PlayerMemberRecord;
class CharacterList;

struct ClearedVec3 : public Vec3 {
    ClearedVec3() {
        x = y = z = 0;
    }
};

class Player : public Character {
public:
    virtual ~Player();
    virtual s32 GetCharacterKind();
    virtual s32 GetCharacterId();
    virtual s32 GetNoInKind();
    virtual s32 GetPlayerKind();
    virtual s32 GetSpawnId();
    virtual s32 GetNameNo();
    virtual s32 GetCharacterPartyIndex();
    virtual void SetCharacterPartyIndex(s32 partyIndex);
    virtual BOOL TryEnterState(s32 state);
    virtual BOOL TryStartTalkOrScript(s32 playerIndex);
    virtual void UpdateCurrentState();
    virtual BOOL IsControlDone();
    virtual void SetAnimUpdatesEnabled(BOOL a);
    virtual ObjDescEntry **GetObjDescs();
    virtual BOOL HasMapIcon();
    virtual void UpdateMoveInput();
    virtual void UpdateMovement();
    virtual void UpdateAnim();
    virtual void DrawCharacter();
    virtual Vec3 GetEffectOffset();
    virtual void SetPosition(Vec3 *position);
    virtual void SetPosition(s32 x, s32 y, s32 z);
    virtual void ApplyHitArea(HitArea *area);
    virtual void RunTowardHitSource(HitArea *area, Character *source);
    virtual BOOL StopAndEnterState11();
    virtual BOOL RequestSpawnMapChange(s32 spawnId);
    virtual BOOL HoldInCatchState();
    virtual BOOL StopAndEnterDropWaitState();
    virtual BOOL EndStateHoldAndRemove(Character *character);
    virtual BOOL EndStateHold(Character *character);
    virtual BOOL StopAndEnterFallHideState();
    virtual BOOL StartLaunchToward(Vec3 *goal);
    virtual void StartCaptureReaction();
    virtual void StopCaptureReaction(s32 captureResult);
    virtual void SetMemberIndex(s32 memberIndex);
    virtual BOOL IsBusy();
    virtual void OnCollide(CollCommon *other);
    virtual void UpdateTouchArea();
    virtual BOOL TryTouch(s32 playerIndex, s32 mode);

    Player(PlayerMemberRecord *spawn, Map *map);
    Player *GetNextCharacter();
    void StartPendingLadderClimb();
    BOOL StartHover(s32 param_1);
    void StopCharacterJump();
    s32 StartCharacterJump();
    void SetSecondPose(BOOL param_1);
    void StopPose();
    void StartPose(BOOL param_1);
    BOOL StopRide(Vec3 *goal, BOOL isAnimated, s32 ridePokemonLeaves);
    Character *PlaceRidePokemon();
    BOOL StartRide(Character *pokemon);
    BOOL IsStateHoldOver();
    s32 HoldInStandState();
    void CollideWithHitAreas();
    void SetHiddenByState(s32 hidden);
    void SetConditionFlag80(BOOL enabled);
    void SetConditionFlag20(BOOL enabled);
    void UpdateNpcCollision();
    void UpdateSounds();
    void UpdateStatusTimers();
    void StopSlowTimer();
    void StopCondition4Timer();
    s32 GetStepFgm(s32 terrain);
    void ClearVelocity();
    BOOL IsAtScreenEdgeOrHit();
    void NopPlayerRide();
    BOOL TryGetCameraMoveHeading(s32 *heading);
    void UpdateHoldTimer();
    void ClearToonShaded();
    void UpdateNoHitTimers();
    s32 EnterCharacterJumpState();
    void EnterHoverState();
    void EnterRideSpinState();
    void EnterStandFaceDownState();
    void EnterSleepState();
    void EnterLaunchState(Vec3 *goal);
    void EnterFallHideState();
    void EnterDropLandState(s32 waitFrames);
    void EnterDropFallState();
    void EnterDropWaitState();
    void EnterCatchHoldState();
    void EnterStandHoldState();
    void EnterState11();
    void EnterAutoRunState();
    void EnterSpinOutState();
    void EnterSpinInState();
    void EnterFadeInState();
    void EnterFadeOutState();
    void EnterSlideInState();
    void EnterExitWaitState();
    void EnterState54();
    void EnterWalkInState();
    void EnterArriveWaitState();
    void EnterHeldPoseState();
    void EnterPoseState();
    void EnterLaplaceJumpOffState(Vec3 *goal);
    void EnterLaplaceJumpOnState();
    void EnterRideJumpOffState();
    void EnterRideMountState();
    void EnterRideWaitState();
    void EnterRideWalkState();
    void EnterRideStandState();
    void EnterPushBackWaitState();
    void EnterPushBackState(Vec3 *push);
    void EnterState49(Vec3 *push);
    void EnterState48(Vec3 *push);
    void EnterDamageFallState();
    void EnterRideDamageState(Vec3 *push, s32 gravity);
    void EnterRideDamageStateStill();
    void EnterDamageState(Vec3 *push, s32 gravity);
    void EnterDamageStateStill();
    void EnterStandLandingState(u32 frames);
    void EnterLandingState(u32 frames);
    void EnterFallState();
    void EnterState44();
    void EnterState43();
    void EnterState42();
    void EnterJumpDownState();
    void EnterJumpState();
    void EnterJumpStartState();
    void EnterLadderDownWaitState();
    void EnterLadderWaitState();
    void EnterLadderDownState();
    void EnterLadderUpState();
    void EnterLadderState();
    void EnterRunDecelState();
    void EnterRunState();
    void EnterWalkState();
    void EnterTurnState();
    void EnterSecondPoseState();
    void EnterRestState();
    void ResetStateFields();
    void CreatePoseKoBillboard();
    void ReleaseExtraBillboard();
    void SetupRide(s32 b, BOOL c);
    void ReleaseRide();
    void NopPlayerUpdate();
    s32 GetPartyIndex();
    void StartSlowTimer();
    void SetRandomInputRotation();
    void StartCondition4Timer();
    void SetStatusValues(StatusValues status);
    BOOL IsFreeAtOffset(Vec3 *position, s32 offsetX, s32 offsetZ);
    BOOL TryEnterAutoRunState();
    BOOL TryUseLadder();
    BOOL IsAtLadderTop();
    BOOL TryStartFall();
    BOOL TryJumpDown();
    BOOL TryStartJump();
    BOOL FaceDownAndEnableTurn();
    s32 FaceDownAndDisableTurn();
    BOOL FindFreeSpotBelow(Vec3 *spot);
    BOOL SetupFall();
    BOOL UpdateJump();
    BOOL SetupJumpTo(Vec3 *goal);
    BOOL SetupJumpDown();
    BOOL SetupJump(s32 cellsX, s32 cellsZ, s32 jumpKind);
    BOOL StartFallPastCells();
    BOOL SetupFallPastCells();
    void SetupRiseOffset();
    void UpdateOccasionalMotion();
    void ResetOccasionalMotionTimer(s32 motion);
    void SetMotion(s32 motion);
    BOOL ApplyMotion(s32 motion);
    void SetupMoveParams();
    void SetupProbeRadius();
    void SetupBodyRadius();
    BOOL IsOccasionalMotionAllowed();
    s32 GetOccasionalMotion(s32 motion);
    void SetRideHeading(s32 heading);

    /* 480 */ CharacterList *mListHead;
    /* 484 */ Player *mNextCharacter;
    /* 488 */ Player *mPrevCharacter;
    /* 48c */ s32 mKind;
    /* 490 */ PlayerPad mPlayerPad;
    /* 4d4 */ Shadow mShadow;
    /* 508 */ MapFgmHandle mFgmHandles[2];
    /* 548 */ s32 mRideFgmFrames;
    /* 54c */ s32 mStateFgmId;
    /* 550 */ CharacterTableRow *mCharacterData;
    /* 554 */ NpcParams *mPlayerIdOrData;
    /* 558 */ s16 mPartyIndex;
    union {
        /* 55a */ s16 mCharacterId;
        /* 55a */ u8 mRecentPositionCount;
    };
    union {
        struct {
            /* 55c */ s16 mCharacterIndex;
            /* 55e */ u16 mRecallTimer;
            /* 560 */ s32 mSpawnId;
            /* 564 */ u8 mPassingWalls;
            /* 565 */ u8 mBlockedFrames;
            /* 566 */ u8 mWallPassTimer;
            /* 567 */ u8 pad_567[0xd];
        };
        /* 55c */ RecentPosition mRecentPositions[3];
    };
    /* 574 */ ObjDescEntry *mObjDescs[31];
    /* 5f0 */ s32 mState;
    /* 5f4 */ StatusValues mStatusValues;
    /* 600 */ u8 mTerrainEnabled;
    /* 601 */ u8 mHitAreaEnabled;
    /* 602 */ u8 pad_602[0x2];
    /* 604 */ s32 mCollisionBits;
    /* 608 */ u16 mUpdateFrames;
    /* 60a */ s16 mStateFrames;
    /* 60c */ u8 mFallDisabled;
    /* 60d */ u8 mSpawnedOnLadder;
    /* 60e */ u8 mUpdateHeld;
    /* 60f */ u8 pad_60f;
    /* 610 */ u16 mUpdateHoldTimer;
    /* 612 */ u8 mHit;
    /* 613 */ u8 mPushedByCharacter;
    /* 614 */ u8 mToonShaded;
    /* 615 */ u8 mInvincible;
    /* 616 */ u8 mInvincibleTimerPaused;
    /* 617 */ u8 mHitDisabled;
    /* 618 */ u16 mInvincibleTimer;
    /* 61a */ u16 mNoHitTimer;
    /* 61c */ s32 mPushGravity;
    /* 620 */ s32 mPushVelocityX;
    /* 624 */ s32 mPushVelocityY;
    /* 628 */ s32 mPushVelocityZ;
    /* 62c */ PlayerParams *mPlayerParams;
    /* 630 */ s32 mBaseTurnPerFrame;
    /* 634 */ s32 mSpeedEaseLimit;
    /* 638 */ s32 mWalkAccel;
    /* 63c */ s32 mWalkDecel;
    /* 640 */ s32 mWalkSpeedMax;
    /* 644 */ s32 mRunAccel;
    /* 648 */ s32 mRunDecel;
    /* 64c */ s32 mRunSpeedMax;
    /* 650 */ ClearedVec3 mVelocity;
    /* 65c */ s32 mVerticalVelocity;
    /* 660 */ s32 mAutoRunVelocityZ;
    /* 664 */ s32 mJumpMoveSpeed;
    /* 668 */ u8 mMoveSpeedEasing;
    /* 669 */ u8 pad_669[0x3];
    /* 66c */ s32 mMoveSpeed;
    /* 670 */ s32 mDrawOffsetX;
    /* 674 */ s32 mDrawOffsetY;
    /* 678 */ s32 mDrawOffsetZ;
    /* 67c */ s32 mMotion;
    /* 680 */ u16 mPrevMotion;
    /* 682 */ u8 pad_682[0x2];
    /* 684 */ s32 mOccasionalMotion;
    /* 688 */ u16 mOccasionalMotionTimer;
    /* 68a */ u8 pad_68a[0x2];
    /* 68c */ BillboardAnimator mAnimator;
    /* 6b4 */ s32 mSavedHeading;
    /* 6b8 */ BillboardAnimator mRideAnimator;
    /* 6e0 */ Billboard *mExtraBillboard;
    /* 6e4 */ u16 mInputRotationTimer;
    /* 6e6 */ u16 mInputRotation;
    /* 6e8 */ s32 mUnk_6e8;
    /* 6ec */ s32 mUnk_6ec;
    /* 6f0 */ s32 mTargetX;
    /* 6f4 */ s32 mTargetY;
    /* 6f8 */ s32 mTargetZ;
    /* 6fc */ u16 mRiseHeight;
    /* 6fe */ u16 mRiseOrEndDelayTimer;
    /* 700 */ u16 mHideOrStartDelay;
    /* 702 */ u8 mColorBlend;
    /* 703 */ u8 mStateHeld;
    /* 704 */ u8 mJumpKind;
    /* 705 */ u8 pad_705[0x3];
    /* 708 */ s32 mJumpRiseSpeed;
    /* 70c */ s32 mJumpGravity;
    /* 710 */ s32 mJumpHeight;
    /* 714 */ s32 mJumpFrameCount;
    /* 718 */ Vec3 mJumpStart;
    /* 724 */ Vec3 mLandingPos;
    /* 730 */ u32 mLandingFrameCount;
    /* 734 */ s32 mRiseOffset;
    /* 738 */ Vec3 mLadderEndPos;
    /* 744 */ Vec3 mLadderCameraOffset;
    /* 750 */ s32 mRideKind;
    /* 754 */ CharacterHandle mRideHandle;
    /* 75c */ u8 mRidePokemonLeaves;
    /* 75d */ u8 pad_75d[0x3];
    /* 760 */ CachedDataFileRef *mRideDataFile;
    /* 764 */ u8 mRideDataFileStorage[0x8];
    /* 76c */ ObjDescEntry *mRideObjDescs[31];
    /* 7e8 */ EffectHandle mSurfaceEffect;
    /* 7f0 */ s32 mCameraLookAtX;
    /* 7f4 */ s32 mCameraLookAtY;
    /* 7f8 */ s32 mCameraLookAtZ;
    /* 7fc */ u8 mCameraLookAtSet;
    /* 7fd */ u8 pad_7fd[0x123];
};

class CharacterList {
public:
    CharacterList(Player *first) : mFirst(first) {}
    ~CharacterList() {
        while (mFirst != 0) {
            delete mFirst;
        }
    }

    Player *GetFirstCharacter();

    /* 00 */ Player *mFirst;
};

// Room for one control of any class.
struct ControlSlot {
    /* 0x00 */ u8 mBytes[0x74];
};

struct CharacterMgr {
    CharacterMgr(u32 characterCount);
    virtual ~CharacterMgr();

    /* 0x0004 */ u32 mCharacterCount;
    /* 0x0008 */ Player *mCharacters;
    /* 0x000c */ ControlSlot *mControls;
    /* 0x0010 */ ClearedCharacterHandle *mCharacterHandles;
    /* 0x0014 */ ClearedCharacterHandle *mIdCacheHandles;
    /* 0x0018 */ s32 mIdCacheIndex;
    /* 0x001c */ Character *mUsedHead;
    /* 0x0020 */ Character *mFreeHead;
    /* 0x0024 */ s32 mUnk_24;
    /* 0x0028 */ s32 mUnk_28;
    /* 0x002c */ u32 mOutlineOffset;
    /* 0x0030 */ WhiteColorFade mOutlineFades[5];
    /* 0x0094 */ TextureVram mOutlinePaletteVram[5];
    /* 0x00d0 */ u16 mOutlinePaletteColors[5][64];
};

class Map;

struct TwelveWords {
    /* 0x00 */ s32 mWords[12];
};

struct YakumonoMessage {
    /* 0x00 */ s32 mMessageId;
    /* 0x04 */ u16 mMapId;
    /* 0x06 */ u16 mYakumonoId;
    /* 0x08 */ u16 mSpawnCharacterId;
    /* 0x0a */ u16 mUnk_0a;
    /* 0x0c */ TwelveWords mUnk_0c;
};

extern CharacterMgr *gCharacterMgr;
extern u16 gConditionTintPhase;
extern const OutlineColorPulse gOutlinePulseColors[5];

s32 FindNearbyYakumono(CharacterMgr *mgr, u32 characterId, Vec3 *center, s32 radius);
s32 FindYakumono(CharacterMgr *mgr, u32 characterId);
s32 FindNpc(CharacterMgr *mgr, u32 characterId);
s32 SpawnNpc(CharacterMgr *mgr, u32 characterId, Vec3 *position);
Character *FindCharacter(CharacterMgr *mgr, u32 characterId);
s32 FindOrAddCharacterHandle(CharacterMgr *mgr, Character *character);
Control *FindFreeControl(CharacterMgr *mgr);
inline void *operator new(unsigned long a, CharacterMgr *b) {
    return FindFreeControl(b);
}
Character *TakeFreeCharacter(CharacterMgr *mgr);
class MapCamera;
void UpdateCharacters(CharacterMgr *mgr, MapCamera *views, s32 viewCount);
void UnlinkCharacter(CharacterMgr *mgr, Character *character);
void AddFreeCharacter(CharacterMgr *mgr, Character *character);
void AddActiveCharacter(CharacterMgr *mgr, Character *character);
s32 GetCharacterControlScriptId(Character *character);
s32 SetCharacterAnim(Character *character, u32 facing, s32 force);
void SetCharacterAnimPaused(Character *character, s32 paused);
BOOL IsCharacterShownOnMap(Character *character);

// callees without a header yet
#define CHARACTER_SCRIPT_FIRST_BUILTIN 0x8000
#define CHARACTER_SCRIPT_WAIT 0x8000
#define CHARACTER_SCRIPT_RANDOM_DIR 0x8001
#define CHARACTER_SCRIPT_LOOK_PLAYER 0x8002
#define CHARACTER_SCRIPT_RANDOM_WALK 0x8003

struct CharacterMgr;

void SetCharacterScript(CharacterMgr *manager, Character *character, s32 scriptId);

void RemoveActionControl(CharacterMgr *mgr, Character *character);

void RemoveAllActionControls(CharacterMgr *manager);

Control *CreateScriptControl(CharacterMgr *characterMgr, s32 scriptId);
void SetWaitControl(CharacterMgr *mgr, Character *character);

class Character;
// SetAllWaitControls flag: leaves characters of kind 4 alone.
#define WAIT_CONTROLS_SKIP_FOLLOWERS 1
// SetAllWaitControls flag: leaves characters that have a control alone.
#define WAIT_CONTROLS_SKIP_CONTROLLED 2


void SetRunCurveControl(CharacterMgr *mgr, Character *character, s32 heading, s32 endHeading, s32 curveDelay);
void SetRunPointsControl(CharacterMgr *mgr, Character *character, s32 firstPoint, s32 endPoint);
void SetRunSpeedControl(CharacterMgr *mgr, Character *character, Vec3 *goal, s32 runSpeed);
void SetRunControl(CharacterMgr *mgr, Character *character, Vec3 *goal);
void SetWalkPointsControl(CharacterMgr *mgr, Character *character, s32 firstPoint, s32 endPoint);
void SetWalkControl(CharacterMgr *mgr, Character *character, Vec3 *goal);
void SetTurnToCharacterControl(CharacterMgr *mgr, Character *character, Character *target, s32 turnPerFrame);
void SetKeepTurnedControl(CharacterMgr *mgr, Character *character, Character *target, s32 turnPerFrame);
void SetTurnControl(CharacterMgr *mgr, Character *character, s32 heading, s32 turnPerFrame);
void SetAllWaitControls(CharacterMgr *mgr, u32 flags);
