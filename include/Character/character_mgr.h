#pragma once

#include "types.h"
#include "Character/character_handle_struct.h"
#include "Character/script_control_create.h"
#include "fixed_vector_operations.h"
#include "Math/random.h"
#include "Graphics/palette_blend.h"
#include "Graphics/texture_vram.h"
#include "Runtime/array_runtime.h"
#include "Graphics/color_fade_class.h"
#include "Input/tp_target_mgr.h"
#include "Sprite/billboard_animator.h"
#include "Collision/cell_terrain.h"
#include "Effect/emitter_alloc.h"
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

struct RecentPosition {
    /* 0x00 */ s32 mX;
    /* 0x04 */ s32 mZ;
};

struct PlayerJumpData {
    /* 0x00 */ u16 mAngleLimit;
    /* 0x02 */ u16 mStartDelayFrameCount;
    /* 0x04 */ u16 mRiseSpeed;
    /* 0x06 */ u16 mGravity;
    /* 0x08 */ u16 mLandingFrameCount;
    /* 0x0a */ u8 mShiftCellsZ;
    /* 0x0b */ u8 mDistanceCells;
};

struct PlayerParams {
    /* 0x00 */ u16 mTurnDegrees;
    /* 0x02 */ u16 mSpeedEaseLimit;
    /* 0x04 */ u16 mWalkAccel;
    /* 0x06 */ u16 mWalkDecel;
    /* 0x08 */ u16 mWalkSpeedMax;
    /* 0x0a */ u16 mRunAccel;
    /* 0x0c */ u16 mRunDecel;
    /* 0x0e */ u16 mRunSpeedMax;
    /* 0x10 */ u8 mUnk_10[0x4];
    /* 0x14 */ u16 mDodoTurnDegrees;
    /* 0x16 */ u16 mDodoSpeedEaseLimit;
    /* 0x18 */ u16 mDodoWalkAccel;
    /* 0x1a */ u16 mDodoWalkDecel;
    /* 0x1c */ u16 mDodoWalkSpeedMax;
    /* 0x1e */ u16 mDodoRunAccel;
    /* 0x20 */ u16 mDodoRunDecel;
    /* 0x22 */ u16 mDodoRunSpeedMax;
    /* 0x24 */ u16 mDodoProbeRadius;
    /* 0x26 */ u16 mDodoBodyRadius;
    /* 0x28 */ u16 mDodorioTurnDegrees;
    /* 0x2a */ u16 mDodorioSpeedEaseLimit;
    /* 0x2c */ u16 mDodorioWalkAccel;
    /* 0x2e */ u16 mDodorioWalkDecel;
    /* 0x30 */ u16 mDodorioWalkSpeedMax;
    /* 0x32 */ u16 mDodorioRunAccel;
    /* 0x34 */ u16 mDodorioRunDecel;
    /* 0x36 */ u16 mDodorioRunSpeedMax;
    /* 0x38 */ u16 mDodorioProbeRadius;
    /* 0x3a */ u16 mDodorioBodyRadius;
    /* 0x3c */ u16 mLaplaceTurnDegrees;
    /* 0x3e */ u16 mLaplaceSpeedEaseLimit;
    /* 0x40 */ u16 mLaplaceWalkAccel;
    /* 0x42 */ u16 mLaplaceWalkDecel;
    /* 0x44 */ u16 mLaplaceWalkSpeedMax;
    /* 0x46 */ u16 mLaplaceRunAccel;
    /* 0x48 */ u16 mLaplaceRunDecel;
    /* 0x4a */ u16 mLaplaceRunSpeedMax;
    /* 0x4c */ u16 mLaplaceProbeRadius;
    /* 0x4e */ u16 mLaplaceBodyRadius;
    /* 0x50 */ u8 mUnk_50[0x2];
    /* 0x52 */ u16 mRide4SpeedEaseLimit;
    /* 0x54 */ u16 mRide4WalkAccel;
    /* 0x56 */ u16 mRide4WalkDecel;
    /* 0x58 */ u16 mRide4WalkSpeedMax;
    /* 0x5a */ u16 mRide4RunAccel;
    /* 0x5c */ u16 mRide4RunDecel;
    /* 0x5e */ u16 mRide4RunSpeedMax;
    /* 0x60 */ u16 mRide4ProbeRadius;
    /* 0x62 */ u16 mRide4BodyRadius;
    /* 0x64 */ PlayerJumpData mJumpData[2];
    /* 0x7c */ u16 mGravity;
    /* 0x7e */ u16 mLandingFrameCount;
    /* 0x80 */ u8 mUnk_80[0x4];
    /* 0x84 */ u16 mLadderSpeed;
    /* 0x86 */ u16 mLadderAnimRatePercent;
    /* 0x88 */ u8 mUnk_88[0x4];
    /* 0x8c */ u16 mState48HoldFrameCount;
    /* 0x8e */ u8 pad_8e[0x2];
    /* 0x90 */ u16 mState48PushSpeed;
    /* 0x92 */ u16 mState48RiseSpeed;
    /* 0x94 */ u8 mUnk_94[0x2];
    /* 0x96 */ u16 mState48InvincibleFrameCount;
    /* 0x98 */ u16 mState49HoldFrameCount;
    /* 0x9a */ u8 pad_9a[0x2];
    /* 0x9c */ u16 mState49PushSpeed;
    /* 0x9e */ u16 mState49RiseSpeed;
    /* 0xa0 */ u8 mUnk_a0[0x2];
    /* 0xa2 */ u16 mState49InvincibleFrameCount;
    /* 0xa4 */ u16 mKnockbackHoldFrameCount;
    /* 0xa6 */ u16 mKnockbackScalePercent;
    /* 0xa8 */ u16 mKnockbackSpeed;
    /* 0xaa */ u16 mKnockbackRiseSpeed;
    /* 0xac */ u16 mKnockbackGravity;
    /* 0xae */ u16 mKnockbackInvincibleFrameCount;
    /* 0xb0 */ u16 mStatusHitHoldFrameCount;
    /* 0xb2 */ u8 pad_b2[0x2];
    /* 0xb4 */ u16 mStatusHitSpeed;
    /* 0xb6 */ u16 mStatusHitRiseSpeed;
    /* 0xb8 */ u16 mStatusHitGravity;
    /* 0xba */ u16 mStatusHitInvincibleFrameCount;
    /* 0xbc */ u8 pad_bc[0x2];
    /* 0xbe */ u16 mJumpMoveDecel;
    /* 0xc0 */ u8 pad_c0[4];
    /* 0xc4 */ u16 mJumpMoveGravityMax;
    /* 0xc6 */ u16 mJumpMoveInvincibleFrameCount;
    /* 0xc8 */ u16 mOccasionalMotionDelayMin;
    /* 0xca */ u16 mOccasionalMotionDelayMax;
};

struct NpcParams {
    /* 0x00 */ u8 mUnk_00[0x4];
    /* 0x04 */ u16 mCharacterIndex;
    /* 0x06 */ u16 mPaletteRow;
    /* 0x08 */ s32 mPlayerKind;
    /* 0x0c */ u16 mRandomWalkExtent;
    /* 0x0e */ u8 mUnk_0e[0x2];
    /* 0x10 */ u16 mWalkSpeedMax;
    /* 0x12 */ u8 pad_12[0x6];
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

struct CharacterTableRow {
    /* 0x00 */ const char *mPath;
    /* 0x04 */ u8 mDirectionModeIndex;
    /* 0x05 */ u8 mDrawsPartsReversed;
    /* 0x06 */ u8 mUnk_06;
    /* 0x07 */ u8 mShadowSize;
    /* 0x08 */ u8 mTouchShapeKind;
    /* 0x09 */ signed char mTouchOffsetY;
    /* 0x0a */ u8 mTouchWidth;
    /* 0x0b */ u8 mTouchHeight;
    /* 0x0c */ signed char mEffectOffsetX;
    /* 0x0d */ signed char mEffectOffsetY;
    /* 0x0e */ signed char mBodyOffsetZ;
    /* 0x0f */ u8 mBodyRadius;
    /* 0x10 */ u8 mProbeRadius;
    /* 0x11 */ u8 pad_11[0x3];
};

class Pokemon;


struct PlayerMemberRecord;
class CharacterList;

struct ClearedVec3 : public Vec3 {
    ClearedVec3() {
        x = y = z = 0;
    }
};

// Player::mState
#define PLAYER_STATE_REST 1
#define PLAYER_STATE_SECOND_POSE 2
#define PLAYER_STATE_TURN 3
#define PLAYER_STATE_WALK 4
#define PLAYER_STATE_RUN 5
#define PLAYER_STATE_RUN_DECEL 6
#define PLAYER_STATE_LADDER 7
#define PLAYER_STATE_POSE 9
#define PLAYER_STATE_HELD_POSE 10
#define PLAYER_STATE_STAND_HOLD 12
#define PLAYER_STATE_CATCH_HOLD 13
#define PLAYER_STATE_DROP_WAIT 14
#define PLAYER_STATE_DROP_FALL 15
#define PLAYER_STATE_DROP_LAND 16
#define PLAYER_STATE_FALL_HIDE 17
#define PLAYER_STATE_RIDE_WAIT 18
#define PLAYER_STATE_RIDE_MOUNT 19
#define PLAYER_STATE_RIDE_STAND 20
#define PLAYER_STATE_RIDE_WALK 21
#define PLAYER_STATE_RIDE_JUMP_OFF 22
#define PLAYER_STATE_RIDE_DAMAGE 23
#define PLAYER_STATE_LAPLACE_JUMP_ON 24
#define PLAYER_STATE_LAPLACE_JUMP_OFF 25
#define PLAYER_STATE_SLEEP 26
#define PLAYER_STATE_STAND_FACE_DOWN 27
#define PLAYER_STATE_RIDE_SPIN 28
#define PLAYER_STATE_HOVER 29
#define PLAYER_STATE_LADDER_WAIT 30
#define PLAYER_STATE_LADDER_DOWN_WAIT 31
#define PLAYER_STATE_CHARACTER_JUMP 32
#define PLAYER_STATE_LADDER_UP 34
#define PLAYER_STATE_LADDER_DOWN 35
#define PLAYER_STATE_LAUNCH 37
#define PLAYER_STATE_JUMP_START 38
#define PLAYER_STATE_JUMP 39
#define PLAYER_STATE_LANDING 40
#define PLAYER_STATE_JUMP_DOWN 41
#define PLAYER_STATE_FALL 45
#define PLAYER_STATE_DAMAGE 46
#define PLAYER_STATE_DAMAGE_FALL 47
#define PLAYER_STATE_PUSH_BACK 50
#define PLAYER_STATE_PUSH_BACK_WAIT 51
#define PLAYER_STATE_ARRIVE_WAIT 52
#define PLAYER_STATE_WALK_IN 53
#define PLAYER_STATE_SLIDE_IN 55
#define PLAYER_STATE_FADE_OUT 56
#define PLAYER_STATE_FADE_IN 57
#define PLAYER_STATE_SPIN_IN 58
#define PLAYER_STATE_SPIN_OUT 59
#define PLAYER_STATE_EXIT_WALK 60
#define PLAYER_STATE_DELAYED_SLIDE_IN 61
#define PLAYER_STATE_EXIT_WAIT 62
#define PLAYER_STATE_AUTO_RUN 63
// Player::mRideKind values
#define PLAYER_RIDE_KIND_NONE 0
#define PLAYER_RIDE_KIND_DODO 1
#define PLAYER_RIDE_KIND_DODORIO 2
#define PLAYER_RIDE_KIND_LAPLACE 3
#define PLAYER_RIDE_KIND_SUBMARINE 4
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

struct FourWords {
    /* 0x00 */ u32 mWords[4];
};

struct MapTerrainParams {
    /* 0x00 */ u16 mCaptureMapId;
    /* 0x02 */ u16 mFirstStepEffectId;
    /* 0x04 */ u16 mSecondStepEffectId;
    /* 0x06 */ u16 mStepFgmId;
    /* 0x08 */ FourWords mSurfaceEffectIds;
};

struct MapTerrainOverride {
    /* 0x00 */ u32 mTerrainBit;
    /* 0x04 */ MapTerrainParams mParams;
};

struct MapTerrainRecord {
    /* 0x00 */ u32 mTerrainBit;
    /* 0x04 */ s16 mHeight;
    /* 0x06 */ u16 mSpeedScale;
    /* 0x08 */ u16 mAccelScale;
    /* 0x0a */ u16 mDecelScale;
    /* 0x0c */ MapTerrainParams mParams;
};

struct MapFlowKindParams {
    /* 0x00 */ s32 mSpeed;
    /* 0x04 */ u8 mMode;
    /* 0x05 */ u8 mLock;
    /* 0x06 */ u8 mCentering;
    /* 0x07 */ u8 pad_07;
};

struct MapParams {
    /* 0x00 */ const char *mFileName;
    /* 0x04 */ u16 mNameTextIndex;
    /* 0x06 */ u16 mSecondTextIndex;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0c */ u8 mUseMapCgx;
    /* 0x0d */ u8 mExtrasDisabled;
    /* 0x0e */ u8 mUseBmpData;
    /* 0x0f */ u8 pad_0f;
    /* 0x10 */ u8 mPlayerActionsDisabled;
    /* 0x11 */ u8 pad_11[0x2];
    /* 0x13 */ u8 mUseIrisFade;
    /* 0x14 */ u8 mIrisFadeGroup;
    /* 0x15 */ u8 mUseSideFollowPoints;
    /* 0x16 */ u8 mUseRide4;
    /* 0x17 */ u8 mSecondBgKind;
    /* 0x18 */ u16 mSecondBgWidthTiles;
    /* 0x1a */ u16 mSecondBgHeightTiles;
    /* 0x1c */ u8 mStatIndex;
    /* 0x1d */ u8 pad_1d;
    /* 0x1e */ u8 mMapGroup;
    /* 0x1f */ u8 pad_1f;
    /* 0x20 */ struct MapTerrainOverride *mTerrainOverrides;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ s32 mSoundGroup;
    /* 0x2c */ s32 mSoundSeqId;
    /* 0x30 */ s32 mBaseFlowDegrees;
    /* 0x34 */ s32 mBaseFlowSpeed;
    /* 0x38 */ u8 pad_38[0x4];
    /* 0x3c */ MapFlowKindParams mFlowKinds[4];
};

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

class MapMgr;

extern CharacterMgr *gCharacterMgr;
extern u16 gConditionTintPhase;
extern MapMgr *gMapMgr;
extern MissionState *gMissionState;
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
BOOL IsCharacterHandleValid(void *self);
Vec3 *GetCharacterHandlePosition(CharacterHandle *handle);
Vec3 *SubtractFromVec(Vec3 *vec, const Vec3 &other);
void operator delete(void *block);
void SetColorFadeValue(struct ColorFade *fade, u32 color, u32 alpha);

#define CHARACTER_SCRIPT_FIRST_BUILTIN 0x8000
#define CHARACTER_SCRIPT_WAIT 0x8000
#define CHARACTER_SCRIPT_RANDOM_DIR 0x8001
#define CHARACTER_SCRIPT_LOOK_PLAYER 0x8002
#define CHARACTER_SCRIPT_RANDOM_WALK 0x8003

struct CharacterMgr;

void SetCharacterScript(CharacterMgr *manager, Character *character, s32 scriptId);

void RemoveActionControl(CharacterMgr *mgr, Character *character);

void RemoveAllActionControls(CharacterMgr *manager);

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
