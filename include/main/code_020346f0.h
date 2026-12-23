#pragma once

#include "main/code_02067cf4.h"

#include "types.h"
#include "main/screen_point.h"
#include "main/code_02058450.h"
#include "main/code_0201e754.h"
#include "main/code_0206549c.h"
#include "main/code_02003260.h"
#include "main/code_02090a0c.h"
#include "main/code_02045a44.h"
#include "main/code_0206450c.h"
#include "main/code_020655e0.h"
#include "main/code_0206e77c.h"
#include "main/code_0206a318.h"
#include "main/code_020a5c54.h"
#include "code_020c1b28.h"
#include "main/code_02044948.h"
#include "main/code_02065784.h"
#include "main/code_020020d4.h"
#include "main/code_0204307c.h"
#include "main/code_02007818.h"
#include "main/code_0204487c.h"
#include "main/code_02044934.h"
#include "main/code_020b132c.h"
#include "main/code_020027b8.h"
#include "main/hsn.h"
#include "main/code_02002398.h"
#include "main/code_0202cb30.h"
#include "main/sin_cos.h"

struct SaveData;
struct PokemonSpawnParams;
struct CaptureLine;
struct PokemonRecord;

class CaptureRequest;
class Pokemon;
struct Yakumono;
struct SegmentChain;

struct PokemonList {
    PokemonList(Pokemon *a)
        : mFirst(a), mUnk_04(0), mUpdateCount(0), mDiscLatch(0), mDiscHoldTimer(0), mPrevMemberCount(0),
          mLastStaggerNumber(0), mOddStaggerCount(0), mEvenStaggerCount(0) {}
    ~PokemonList();

    Pokemon *GetFirstMapPokemon();

    /* 0x00 */ Pokemon *mFirst;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUpdateCount;
    /* 0x0c */ u8 mDiscLatch;
    /* 0x0d */ u8 mUnk_0d[0x3];
    /* 0x10 */ s32 mDiscHoldTimer;
    /* 0x14 */ u32 mPrevMemberCount;
    /* 0x18 */ s32 mLastStaggerNumber;
    /* 0x1c */ s32 mOddStaggerCount;
    /* 0x20 */ s32 mEvenStaggerCount;
};

struct TrialResult {
    /* 00 */ u8 mCleared;
    /* 01 */ u8 mEndRequested;
    /* 02 */ u8 mKeepsBestResults;
    /* 03 */ u8 mUnk_03;
    /* 04 */ s32 mScore;
    /* 08 */ s32 mCaptureCount;
    /* 0c */ u32 mPlayFrames;
};

struct CompeResult {
    /* 00 */ u8 mCompeTimeUp;
    /* 01 */ u8 mCompeCancelled;
    /* 02 */ u8 mCompeKnockedOut;
    /* 03 */ u8 pad_03;
    /* 04 */ s32 mCompeScore;
    /* 08 */ s32 mCompeCaptureCount;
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
        /* 08 */ CharacterHandle mCharacterHandle;
    };
};

struct TrialParams;

// CaptureResults::mEndKind values
#define CAPTURE_END_ALL_CAPTURED 0
#define CAPTURE_END_TIME_UP 1
#define CAPTURE_END_NO_HP 2
#define CAPTURE_END_REQUESTED 3
#define CAPTURE_END_ONLY_KIND3 4
#define CAPTURE_END_NOT_ALL_CAPTURED 5
struct CaptureResults {
    /* 0x00 */ s32 mEndKind;
    /* 0x04 */ s16 mResultPlayerIndex;
    /* 0x06 */ s16 mResultPokemonCount;
    /* 0x08 */ s16 mTimeLimit;
    /* 0x0a */ s16 mTimeRemaining;
    /* 0x0c */ s16 mMaxCapturedAtOnce;
    /* 0x0e */ u8 pad_0e[0x2];
    /* 0x10 */ CaptureResult mResults[8];
};

// Pokemon::mPokemonFlags
#define POKEMON_FLAG_CONDITION2 2
#define POKEMON_FLAG_CONDITION4 4
#define POKEMON_FLAG_CONDITION8 8
#define POKEMON_FLAG_CAPTURE_BLOCKED 0x10
#define POKEMON_FLAG_HIDDEN_WAIT 0x20
#define POKEMON_FLAG_REVEAL_FALL 0x40
#define POKEMON_FLAG_REVEAL_FALL_ATTACK 0x80
#define POKEMON_FLAG_HIDDEN_OUT_OF_PLAY 0x200
#define POKEMON_FLAG_HIDING 0x400
// Values of Pokemon::mState.
#define POKEMON_STATE_INITIAL 0
#define POKEMON_STATE_STEERED 1
#define POKEMON_STATE_DECIDE 2
#define POKEMON_STATE_MOVE 3
#define POKEMON_STATE_GROUND_REST 4
#define POKEMON_STATE_AIR_REST 5
#define POKEMON_STATE_UNREACTING_GROUND_REST 6
#define POKEMON_STATE_UNREACTING_AIR_REST 7
#define POKEMON_STATE_RECORD_EFFECT 8
#define POKEMON_STATE_KEPT_RECORD_EFFECT 9
#define POKEMON_STATE_TURN_TO_FOCUS 10
#define POKEMON_STATE_MOVE_ATTACK 11
#define POKEMON_STATE_SMOKE_EFFECT 12
#define POKEMON_STATE_WEIGHTED_SMOKE_EFFECT 13
#define POKEMON_STATE_POLYGON_EFFECT 14
#define POKEMON_STATE_FALL 15
#define POKEMON_STATE_JUMP 17
#define POKEMON_STATE_JUMP_AHEAD 18
#define POKEMON_STATE_PEEK_OUT 19
#define POKEMON_STATE_PEEK_DELAY 20
#define POKEMON_STATE_HIDDEN_WAIT 21
#define POKEMON_STATE_CHASE 22
#define POKEMON_STATE_RUN_TO_TARGET 23
#define POKEMON_STATE_RUN_PAST 24
#define POKEMON_STATE_RETREAT 25
#define POKEMON_STATE_RUN_HALFWAY 26
#define POKEMON_STATE_FADE_MOVE 27
#define POKEMON_STATE_REMOVE_FOLLOWER 28
#define POKEMON_STATE_RETURN_HOME 29
#define POKEMON_STATE_FOLLOW_LEADER 30
#define POKEMON_STATE_FADE_OUT 31
#define POKEMON_STATE_BLOCK_CAPTURE 32
#define POKEMON_STATE_GROW 33
#define POKEMON_STATE_ATTACK 34
#define POKEMON_STATE_ACTION_EFFECT 35
#define POKEMON_STATE_RUN_AHEAD 36
#define POKEMON_STATE_STREAM_SOUND 37
#define POKEMON_STATE_REACTING_STREAM_SOUND 38
#define POKEMON_STATE_AHEAD_EFFECT 39
#define POKEMON_STATE_SPAWN 40
#define POKEMON_STATE_BECOME_YAKUMONO 41
#define POKEMON_STATE_WARP 43
#define POKEMON_STATE_SINK 44
#define POKEMON_STATE_EMERGE 45
#define POKEMON_STATE_LEAP_OUT 46
#define POKEMON_STATE_PULSE_KIRI_ON 47
#define POKEMON_STATE_PULSE_KIRI_OFF 48
#define POKEMON_STATE_TURNING_EFFECT 49
#define POKEMON_STATE_RANDOM_TARGET_MOVE 50
#define POKEMON_STATE_LANDING 51
#define POKEMON_STATE_SPAWN_PAIR 52
#define POKEMON_STATE_CIRCLING 53
#define POKEMON_STATE_HIDDEN_RUN 54
#define POKEMON_STATE_TRANSFORM 55
#define POKEMON_STATE_OUT_AND_BACK 56
#define POKEMON_STATE_HOP_THEN_RUN 57
#define POKEMON_STATE_HOP_BACK 58
#define POKEMON_STATE_ORBITING_EFFECT 62
#define POKEMON_STATE_CONDITION_WAIT 66
#define POKEMON_STATE_FLOAT 67
#define POKEMON_STATE_KNOCKBACK 68
#define POKEMON_STATE_PAUSED 69
#define POKEMON_STATE_PUSH_SPIN 70
#define POKEMON_STATE_HIT_BOUNCE 71
#define POKEMON_STATE_LOOK_AROUND 73
#define POKEMON_STATE_HELD 74
#define POKEMON_STATE_FOLLOWER_TARGET 75
#define POKEMON_STATE_LAUNCH_PLAYER 76
#define POKEMON_STATE_RUN_TO_PLAYER 77
#define POKEMON_STATE_RISE_AWAY 78
#define POKEMON_STATE_JUMP_SPIN 79
#define POKEMON_STATE_APPROACH 80
#define POKEMON_STATE_FORCED_LEAVE 81
#define POKEMON_STATE_HOP_THEN_REMOVE 82
#define POKEMON_STATE_RUN_TO_VIEW_EDGE 83
#define POKEMON_STATE_JUMP_THEN_RUN_OFF 84
#define POKEMON_STATE_VIEW_EDGE_GROUND_REST 85
#define POKEMON_STATE_VIEW_EDGE_AIR_REST 86
#define POKEMON_STATE_SHAKE 87
#define POKEMON_STATE_DROP_SHAKE 88
#define POKEMON_STATE_SPIN 89
#define POKEMON_STATE_HIT_SPIN 90
#define POKEMON_STATE_LEAVE 91
#define POKEMON_STATE_CAPTURED 92
#define POKEMON_STATE_SHRINK_RING 93
#define POKEMON_STATE_NEW_SPECIES 94
#define POKEMON_STATE_RANDOM_EFFECT 95
#define POKEMON_STATE_START_EFFECT_SERIES 96
#define POKEMON_STATE_SPAWN_FLANKS 97
#define POKEMON_STATE_AIMED_EFFECT 98
#define POKEMON_STATE_FLY_AWAY 100
#define POKEMON_STATE_MOVE_TO_POINT 101
#define POKEMON_STATE_CARRY_AWAY 102
#define POKEMON_STATE_DELIVER 103
#define POKEMON_STATE_CHASE_LINE_TAIL 104
#define POKEMON_STATE_CIRCLE_POINT 105
#define POKEMON_STATE_ATTACK_ANIM_HOLD 108
#define POKEMON_STATE_ASSIST_CENTER_EFFECT 109
#define POKEMON_STATE_LEAVE_CENTER_EFFECT 110
#define POKEMON_STATE_HEAL 111
#define POKEMON_STATE_HP_TO_LINE_TYPE 112
#define POKEMON_STATE_HOLD_OTHERS 113
#define POKEMON_STATE_ANIM_THEN_REST 114
#define POKEMON_STATE_OUT_OF_PLAY 115
class Pokemon : public Character, public HSN::ObjLink<Pokemon> {
public:
    static void operator delete(void *block) {}
    Pokemon(PokemonSpawnParams *b, Map *c);
    virtual ~Pokemon();
    virtual void func_v2(CollCommon *a);
    virtual s32 GetCharacterKind();
    virtual s32 GetCharacterId();
    virtual BOOL HasFinishedApproachAction();
    virtual BOOL StartForcedLeave();
    virtual u32 GetLineType();
    virtual void UpdateCurrentState();
    virtual void EnterOutOfPlayState();
    virtual BOOL IsHidden();
    virtual void DrawCharacter();
    virtual Vec3 GetEffectOffset();
    virtual void ApplyHitArea(HitArea *area);
    virtual BOOL TryStartPlayerLaunch(Character *target);
    virtual void StartCaptureReaction();
    virtual void StopCaptureReaction(s32 a);
    virtual s32 GetSpeciesId();
    virtual s32 GetNoInKind();
    virtual s32 GetSpawnId();
    virtual s32 GetSpawnMapId();
    virtual s32 GetNameNo();
    virtual s32 GetCharacterPartyIndex();
    virtual u32 GetWazaKind();
    virtual s32 GetWazaLevel();
    virtual BOOL StartApproach(Character *target, s32 slotIndex);
    virtual BOOL HasFinishedApproach();
    virtual BOOL CancelApproach();
    virtual BOOL StartApproachAction();
    virtual BOOL IsActionPending();
    virtual BOOL StartForcedLeaveWithEffect();
    virtual BOOL HasFinishedForcedLeave();
    virtual BOOL ShouldDoFieldAction(Character *target);
    virtual s32 GetLineTypeValue();
    virtual s32 GetLineTypeExtraValue();
    virtual BOOL IsCaptured();
    virtual void GetStoredOrPlayerDirection(Vec3 *direction, s32 *scale);
    virtual void LeaveOutOfPlayState();
    virtual BOOL IsHiddenOutOfPlay();
    virtual BOOL HasMapIcon();
    virtual void StartMoveToPointState(Vec3 *position, s32 callCount);
    virtual BOOL IsMovingToPoint();
    virtual void SetRecordEffectState();
    virtual void SetState106();
    virtual void SetState107();
    virtual void SetCarryAwayState(Character *object);
    virtual void SetDeliverState(Character *object, Vec3 *position);
    virtual BOOL TryTouch(s32 playerIndex, s32 mode);
    virtual void RunTowardHitSource(HitArea *area, Character *source);
    virtual BOOL StartRiseAwayState(Character *target);
    virtual BOOL TryStartTalkOrScript(s32 playerIndex);
    virtual ObjDescEntry **GetObjDescs();
    virtual void SetHeading(s32 a);
    virtual s32 GetHeading();
    virtual void UpdateMovement();
    virtual BOOL CanCollideWithPlayer();
    virtual s32 GetShapeScale();
    virtual void UpdateTouchArea();

    /* 48c */ PokemonList *mList;
    /* 490 */ Pokemon *mNext;
    /* 494 */ Pokemon *mPrev;
    /* 498 */ struct SegmentChain *mSegmentChain;
    /* 49c */ s32 mSpecies;
    /* 4a0 */ u32 mKind;
    /* 4a4 */ s32 mMoveKind;
    /* 4a8 */ u32 mPokemonFlags;
    /* 4ac */ s16 mSpawnId;
    /* 4ae */ s16 mSpawnMapId;
    /* 4b0 */ u8 mPartyIndex;
    /* 4b1 */ u8 mUnk_4b1[0x3];
    /* 4b4 */ s32 mStaggerNumber;
    /* 4b8 */ struct PokemonRecord *mRecord;
    /* 4bc */ s32 mStandDesc;
    /* 4c0 */ u8 mWalkRunDescs[0x8];
    /* 4c8 */ s32 mAttack1Desc;
    /* 4cc */ s32 mAnimData4;
    /* 4d0 */ s32 mAnimData5;
    /* 4d4 */ s32 mAnimData6;
    /* 4d8 */ s32 mWalkStandDesc;
    /* 4dc */ s32 mStandAttack1Desc;
    /* 4e0 */ s32 mAttack1StandDesc;
    /* 4e4 */ s32 mAnimData10;
    /* 4e8 */ s32 mAnimData11;
    /* 4ec */ s32 mHoverDesc;
    /* 4f0 */ u8 mFlyDesc[0x4];
    /* 4f4 */ s32 mFlyStandDesc;
    /* 4f8 */ s32 mAnimData15;
    /* 4fc */ MapFgmHandle mFgmHandle[1];
    /* 51c */ u8 mStreamSoundOwner;
    /* 51d */ u8 mUnk_51d[0x3];
    /* 520 */ Shadow mShadow;
    /* 554 */ EffectHandle mClipEffect;
    /* 55c */ EffectHandle mGroundEffect;
    /* 564 */ EffectHandle mRecordEffect;
    /* 56c */ EffectHandle mStateEffect;
    /* 574 */ EffectHandle mOrbitEffects[15];
    /* 5ec */ s32 mOrbitAngle;
    /* 5f0 */ u8 mOrbitEffectCount;
    /* 5f1 */ u8 mUnk_5f1[0x3];
    /* 5f4 */ s32 mSpawnHeading;
    /* 5f8 */ Vec3 mHomePosition;
    /* 604 */ s32 mBaseFallAccel;
    /* 608 */ CharacterHandle mOtherObject;
    /* 610 */ PolygonEffectRef mPolygonEffect;
    /* 618 */ u16 mState;
    /* 61a */ u16 mStep;
    /* 61c */ u16 mStateTimer;
    /* 61e */ s16 mStateCounter;
    /* 620 */ u8 mUpdateFrames;
    /* 621 */ u8 mUnk_621;
    /* 622 */ u8 mFacesPlayer;
    /* 623 */ u8 mFlying;
    /* 624 */ u8 mUsesFlyingCollision;
    /* 625 */ u8 mHidesWhileMoving;
    /* 626 */ u8 mCanHide;
    /* 627 */ u8 mHitWall;
    /* 628 */ u8 mCapturable;
    /* 629 */ u8 mFootstepsEnabled;
    /* 62a */ u8 mGrown;
    /* 62b */ u8 mToonShaded;
    /* 62c */ u8 mAfterimageSpacing;
    /* 62d */ u8 mUnk_62d;
    /* 62e */ s16 mRingScale;
    /* 630 */ u16 mHiddenInObjectTimer;
    /* 632 */ u8 mHiddenInObject;
    /* 633 */ u8 mTransformed;
    /* 634 */ u8 mShrinkRingVisible;
    /* 635 */ u8 mCaptured;
    /* 636 */ u8 mCaptureStarted;
    /* 637 */ u8 mCaptureRingVisible;
    /* 638 */ u8 mCaptureSucceeded;
    /* 639 */ u8 mCaptureOrder;
    /* 63a */ u16 mCaptureFrames;
    /* 63c */ u8 mLoopFlashPending;
    /* 63d */ u8 mCaptureCount;
    /* 63e */ u8 mCaptureCountNeeded;
    /* 63f */ u8 mCaptureRoll;
    /* 640 */ u8 mLineHitReaction;
    /* 641 */ u8 mApproachCancelled;
    /* 642 */ u8 mApproachFinished;
    /* 643 */ u8 mApproachActionRequested;
    /* 644 */ u8 mApproachActionDone;
    /* 645 */ u8 mUnk_645;
    /* 646 */ u8 mUnk_646[0x2];
    /* 648 */ CharacterHandle mApproachTarget;
    /* 650 */ u8 mForcedLeaveFinished;
    /* 651 */ u8 mRemoveAfterLeave;
    /* 652 */ u8 mRunning;
    /* 653 */ u8 mTargetSet;
    /* 654 */ u8 mTurnOnly;
    /* 655 */ u8 mNoticedPlayer;
    /* 656 */ u8 mUnk_656;
    /* 657 */ u8 mUnk_657;
    /* 658 */ u8 mSlowed;
    /* 659 */ u8 mUnk_659;
    /* 65a */ u8 mUnk_65a;
    /* 65b */ u8 mLeadsGroup;
    /* 65c */ u8 mClaimed;
    /* 65d */ u8 mHidden;
    /* 65e */ u8 mHitsLineAnywhere;
    /* 65f */ u8 mUnk_65f;
    /* 660 */ u8 mCaptureFinished;
    /* 661 */ u8 mFollowSettled;
    /* 662 */ u8 mFollowsAtSide;
    /* 663 */ u8 mFollowPointPicked;
    /* 664 */ u8 mUnk_664;
    /* 665 */ u8 mHiddenByTerrain;
    /* 666 */ u8 mSpawnsEffect7a;
    /* 667 */ u8 mJumpStreamSoundEnabled;
    /* 668 */ u8 mLineHitIgnored;
    /* 669 */ u8 mChaseEndsInEffect;
    /* 66a */ u8 mIgnoresHits;
    /* 66b */ u8 mIgnoresHomeArea;
    /* 66c */ u8 mGrowsByStretching;
    /* 66d */ u8 mLeaveRequested;
    /* 66e */ u8 mViewWarpDisabled;
    /* 66f */ u8 mStopFollowingRequested;
    /* 670 */ u8 mRepeatsEffect;
    /* 671 */ u8 mHoldRest;
    /* 672 */ u8 mSpawnsRemaining;
    /* 673 */ u8 mEffectStrength;
    /* 674 */ u8 mSmoothTurnTimer;
    /* 675 */ u8 mSightedLineEnd;
    /* 676 */ u8 mState69HitIgnoreTimer;
    /* 677 */ u8 mHopHitIgnoreTimer;
    /* 678 */ u8 mRestOverrideState;
    /* 679 */ u8 mRepeatRemaining;
    /* 67a */ u8 mNoticeEffectTimer;
    /* 67b */ u8 mUnk_67b;
    /* 67c */ u16 mIdleActionTimer;
    /* 67e */ u16 mConditionTimer;
    /* 680 */ u16 mActionEffectTimer;
    /* 682 */ u16 mNoActionTimer;
    /* 684 */ u16 mGroupTurnBlockTimer;
    /* 686 */ u16 mTimeLimitTimer;
    /* 688 */ Vec3 mTarget;
    /* 694 */ Vec3 mFollowPoint;
    /* 6a0 */ s32 mAttackStrength;
    /* 6a4 */ Vec3 mAttackDirection;
    /* 6b0 */ Vec3 mHitVelocity;
    /* 6bc */ s32 mHeading;
    /* 6c0 */ s32 mTurnHeading;
    /* 6c4 */ s32 mTargetHeight;
    /* 6c8 */ s32 mVelocityY;
    /* 6cc */ s32 mFallAccel;
    /* 6d0 */ u8 mMoveStarting;
    /* 6d1 */ u8 mReachedTargetHeading;
    /* 6d2 */ u8 mNearTarget;
    /* 6d3 */ u8 mSteersToTarget;
    /* 6d4 */ u8 mNeedsHeightToArrive;
    /* 6d5 */ u8 mUnk_6d5;
    /* 6d6 */ s16 mRetargetTimer;
    /* 6d8 */ s16 mTurnInPlaceTimer;
    /* 6da */ s16 mMoveEffectFrames;
    /* 6dc */ s32 mTargetHeading;
    /* 6e0 */ s32 mFacingHoldTimer;
    /* 6e4 */ s32 mMoveValues[2];
    /* 6ec */ s32 mEffectHeading;
    /* 6f0 */ s16 mSpeciesTimer;
    /* 6f2 */ u8 mPrevEffectChoice;
    /* 6f3 */ u8 mSpeciesTimerExpired;
    /* 6f4 */ u8 mUsesSpawnHeading;
    /* 6f5 */ u8 mFootstepShakeDisabled;
    /* 6f6 */ u8 mFootstepShakeFrames;
    /* 6f7 */ u8 mUnk_6f7;
    /* 6f8 */ s32 mMoveToSpeed;
    /* 6fc */ s32 mBobAngle;
    /* 700 */ s32 mBobHeight;
    /* 704 */ u16 mEffectSeriesInterval;
    /* 706 */ u16 mEffectSeriesTimer;
    /* 708 */ u16 mUnk_708;
    /* 70a */ u16 mTargetCountExperienceBonus;
    /* 70c */ u16 mSurplusExperienceBonus;
    /* 70e */ u8 mUnk_70e[0x2];
    /* 710 */ s32 mStateValue;
    /* 714 */ s32 mStateExtraValue;
    /* 718 */ s32 mLineLoopCount;
    /* 71c */ s32 mTotalLoopCount;
    /* 720 */ s32 mBestLineLoopCount;
    /* 724 */ s32 mUnk_724;
    /* 728 */ s32 mExtraLoopCount;
    /* 72c */ s32 mJointCaptureCount;
    /* 730 */ u8 mHistoryIndex;
    /* 731 */ u8 mUnk_731[0x3];
    /* 734 */ Vec3 mPositionHistory[41];

    void UpdateCenterEffectState(Vec3 *p);
    void UpdateAttackAnimHoldState(Vec3 *p);
    void UpdateState107(Vec3 *p);
    void UpdateState106(Vec3 *p);
    int GetCircleRadius();
    int GetCirclingHeading();
    void UpdateCirclePointState(Vec3 *p);
    void UpdateChaseLineTailState(Vec3 *p);
    void UpdateDeliverState(Vec3 *p);
    void UpdateCarryAwayState(Vec3 *p);
    void UpdateWarpState(Vec3 *p);
    void UpdateFadeOutState(Vec3 *p);
    void UpdateFlyAwayState(Vec3 *p);
    void ReleasePokemonYakumonoAbility(Yakumono *b);
    Vec3 InitPokemonYakumonoAbility(Yakumono *b);
    Pokemon *GetNextMapPokemon();
    u8 IsClaimed();
    void UpdateFollowerTargetState(Vec3 *p);
    void UpdateState42(Vec3 *p);
    void UpdateBecomeYakumonoState(Vec3 *p);
    void UpdateSpawnState(Vec3 *p);
    void UpdatePolygonEffectState(Vec3 *p);
    void UpdateAheadEffectState(Vec3 *p);
    void UpdateStreamSoundState(Vec3 *p);
    void UpdateRunAheadState(Vec3 *p);
    void UpdateActionEffectState(Vec3 *q);
    void UpdateAttackState(Vec3 *p);
    void UpdateShrinkBack();
    int GetNextGrowSize(int a);
    int GetGrowStepSize(int a);
    void UpdateGrowState(Vec3 *p);
    void UpdateBlockCaptureState(Vec3 *p);
    Pokemon *StateFindNearestFollower();
    void UpdateLandingState(Vec3 *b);
    void UpdateFadeMoveState(Vec3 *b);
    void UpdateLeapOutState(Vec3 *b);
    void UpdateEmergeState(Vec3 *b);
    void UpdateSinkState(Vec3 *b);
    void UpdatePeekDelayState(Vec3 *b);
    void UpdatePeekOutState(Vec3 *b);
    void UpdateJumpThenRunOffState(Vec3 *b);
    void UpdateRiseAwayState(Vec3 *b);
    void UpdateRunToPlayerState(Vec3 *b);
    void UpdateLaunchPlayerState(Vec3 *b);
    void UpdateJumpSpinState(Vec3 *b);
    void UpdateRemoveFollowerState(Vec3 *b);
    void UpdateGroupLeadership();
    void UpdateFollowLeaderState(Vec3 *b);
    void UpdateReturnHomeState(Vec3 *b);
    void UpdateRunHalfwayState(Vec3 *b);
    void UpdateRetreatState(Vec3 *b);
    void UpdateRunPastState(Vec3 *b);
    void UpdateRunToTargetState(Vec3 *b);
    void UpdateChaseState(Vec3 *b);
    void UpdateHeldState(Vec3 *b);
    void UpdateLookAroundState(Vec3 *b);
    void UpdateState72(Vec3 *b);
    void UpdateHitBounceState(Vec3 *b);
    void UpdatePushSpinState(Vec3 *b);
    void UpdatePausedState(Vec3 *b);
    void UpdateKnockbackState(Vec3 *b);
    void UpdateFloatState(Vec3 *b);
    void UpdateConditionWaitState(Vec3 *b);
    void UpdateState65(Vec3 *b);
    void UpdateState64(Vec3 *b);
    void UpdateShrinkRingState(Vec3 *b);
    void UpdateLeaveState(Vec3 *b);
    void UpdateSpinState(Vec3 *b);
    void UpdateHopState(Vec3 *b);
    void UpdateForcedLeaveState(Vec3 *b);
    BOOL FindSidePointNearPlayer(Vec3 *point, s32 flags);
    void PickApproachPoint();
    void UpdateApproachState(Vec3 *b);
    void UpdateHiddenWaitState(Vec3 *b);
    void UpdateJumpState(Vec3 *b);
    void UpdateFallState(Vec3 *b);
    void UpdateTurnToFocusState(Vec3 *b);
    void UpdateRecordEffectState(Vec3 *b);
    void UpdateAirRestState(Vec3 *b);
    BOOL TryStartRestAction();
    BOOL ShouldEndRest();
    void UpdateGroundRestState(Vec3 *b);
    void UpdateOvershootTargetAndClearCount();
    void AdvanceMoveState(Vec3 *b);
    u16 AdvancePlainMove(Vec3 *b, int c);
    u16 AdvanceSteadyHeightMove(Vec3 *b, s32 c);
    s32 NextBobOffset(s32 b);
    s32 AdvanceBobMove(Vec3 *b, int c);
    s32 AdvanceHoverMove(Vec3 *b, int c);
    s32 AdvanceRiseAndFallMove(Vec3 *b, int c);
    u16 AdvanceSlopeMove(Vec3 *b, int c);
    u16 AdvanceGlideMove(Vec3 *b, s32 c);
    u16 AdvanceZigzagMove(Vec3 *b, int c);
    u16 AdvanceWeaveMove(Vec3 *b, int c);
    u16 AdvanceFacingMove(Vec3 *b, int c);
    u16 AdvanceSwerveMove(Vec3 *b, int c);
    u16 AdvanceSlowingMove(Vec3 *b, int c);
    u16 AdvanceJumpMove(Vec3 *b, int c);
    u16 AdvanceWalkMove(Vec3 *b, s32 c);
    void UpdateMoveEffect();
    void SetMoveAttackAnim();
    BOOL DecrementRetargetTimer();
    BOOL TryHoldOrEnterRest();
    BOOL TryNearSightAction();
    BOOL TryAnyRangeSightAction();
    BOOL TryUrgentSightAction();
    BOOL TryReactToFollower();
    BOOL TryKind0Reaction(BOOL b);
    BOOL TryTargetSightAction(int b, Vec3 *c, int d);
    BOOL TryUrgentTargetSightAction(Vec3 *b);
    BOOL TryCloseReaction(int b);
    BOOL TryTimedReaction(Vec3 *b);
    BOOL TryReactToOtherInSight();
    BOOL TryGroupReaction();
    BOOL TryKind2Reaction(BOOL b);
    BOOL TryKind1Follow(BOOL b);
    BOOL TryReact(BOOL b);
    int PickKind0IdleState();
    void PickRecordEffectState(u16 *b);
    void NopPickIdleState();
    u16 PickKind2IdleState();
    void UpdateAlphaFadeOutIn();
    void UpdateActionEffect(Vec3 *b);
    void UpdateOrbitEffects();
    void UpdateHiddenGroundEffect();
    void UpdateClipAndShadow(BOOL b);
    void UpdateShadowAlpha();
    void SpawnMoveKind11Effect(Vec3 *b);
    void UpdateTerrainAndKindEffects(Vec3 *b);
    void UpdateMoveEffects(Vec3 *b);
    void SpawnOrbitEffects();
    int PickOtherInSightState();
    s32 GetHitTime(u32 b);
    u16 PickOtherAsTarget();
    int GetPointQuadrant(Vec3 *b);
    BOOL DoesVanish();
    BOOL IsNoRestPosition(Vec3 *b);
    BOOL IsInHomeArea(Vec3 *b);
    int GetHomeDistance();
    int GetPlayerDistance();
    s32 GetMaxRestTime();
    s32 GetRandomRestTime();
    void TurnTowardHeading(int b);
    void TurnTowardTarget();
    void TurnTowardPlayer();
    void PlayLandingFgm();
    void SpawnEffect152At(Vec3 *b);
    void SetEffect152(BOOL b);
    void SpawnEffectd7At(Vec3 *b);
    void SpawnEffecte0At(Vec3 *b);
    void SpawnFacingRecordEffect();
    void SpawnEffectBelow(EffectHandle *b);
    void SetGroundEffectLevel(int b);
    void SpawnTerrainEffect();
    void SpawnEffectPairAt(Vec3 *b);
    void SpawnEffect9b();
    void SpawnFootstepEffect();
    void SpawnSlowedEffect();
    void SpawnEffect78();
    void SpawnEffect79();
    void SpawnEffect77();
    void SpawnNoticeEffect();
    void SpawnEffect5fPair();
    void SpawnEffect53Pair();
    int GetSizeClassExtent();
    s32 GetEffectHeight();
    u8 ShouldTurnFirst();
    s32 GetTurnSpeed();
    u8 GetHeightChangeChance();
    int GetSightActionTime();
    u32 GetSightAction();
    u8 GetIdleActionChance();
    void StartHopHitState(s32 b);
    void SetShrinkRingState();
    s32 GetPercentAgainstKind(s32 b);
    s32 GetBestPercentAgainstSelf();
    void StartPushSpinState(Vec3 *b);
    void PrepareHiddenWaitState();
    int GetNearDistance();
    ObjDescEntry *FindPokemonDataFileRefEntry(const char *b);
    void UpdateAimedEffectState(Vec3 *b);
    void UpdateSpawnFlanksState(Vec3 *b);
    void UpdateStartEffectSeriesState(Vec3 *b);
    void UpdateRandomEffectState(Vec3 *b);
    void UpdateNewSpeciesState(Vec3 *b);
    void UpdateTurningEffectState(Vec3 *b);
    void UpdatePulseKiriOffState(Vec3 *b);
    void UpdatePulseKiriOnState(Vec3 *b);
    void UpdateDropShakeState(Vec3 *b);
    void UpdateShakeState(Vec3 *b);
    void UpdateOutAndBackState(Vec3 *b);
    void UpdateTransformState(Vec3 *b);
    void UpdateHiddenRunState(Vec3 *b);
    void UpdateCirclingState(Vec3 *b);
    void UpdateSpawnPairState(Vec3 *b);
    void UpdateOrbitingEffectState(Vec3 *b);
    void UpdateState63(Vec3 *b);
    void UpdateState61(Vec3 *b);
    void UpdateState60(Vec3 *b);
    void UpdateState59(Vec3 *b);
    void UpdateHopBackState(Vec3 *b);
    void UpdateHopThenRunState(Vec3 *b);
    void UpdateAnimThenRestState(Vec3 *b);
    void UpdateHoldOthersState(Vec3 *b);
    void UpdateHpToLineTypeState(Vec3 *b);
    s32 GetLineTypeHpCost();
    void UpdateHealState(Vec3 *b);
    void UpdateWobble();
    void SetRecordAnim();
    void EndCapturedState();
    void UpdateCapturedState(Vec3 *b);
    void SpawnRecordEffect(EffectHandle *b, int c, Vec3 *d, Vec3 *e);
    void ResetMoveState();
    s32 AdvanceMove(Vec3 *b, s32 c);
    void AddHeadingStep(Vec3 *b, int c, int d);
    void ApplyFall(Vec3 *b);
    void StartOthersCaptureReaction();
    void SetKind0IdleState();
    void SetKind2IdleState();
    void AdvanceFade();
    void SpawnMoveKind9Effect(Vec3 *b, int c);
    void RemoveFromPlay();
    void StopEffects();
    void ApplyHit(u32 b, HitArea *c);
    u32 GetHitRate(u32 b);
    BOOL TryStartActionState();
    int TryPickRandomTarget();
    void HideInObject(Pokemon *object);
    Pokemon *FindNearestFollower();
    int PickFollowerTargetState();
    int StartRunToViewEdge();
    void StartSpinState();
    void StartCapturedState();
    int GetRecordEffectState();
    int GetUnreactingRestState();
    s32 GetRestState();
    void SetState(s32 b);
    BOOL IsSpecies230To235();
    void PlayFgmByKind();
    void ClearCaptureBlockedFlag();
    void ResetActionFields();
    BOOL ShouldSkipHop();
    BOOL IsBlockedPosition(Vec3 *b);
    void ResetGrowth();
    void SetBodyOffsetAndRadius(BOOL b);
    void SetTouchable(BOOL b);
    Vec3 GetFacingPointPosition(int b);
    Vec3 GetFacingPointOffset(u32 b);
    int GetPointDistance(Vec3 *b);
    int GetTargetDistance();
    s32 GetHomeAreaExtent();
    int GetRunSpeed();
    int GetWalkSpeed();
    s32 ScaleBySpeedRate(s32 speed);
    s32 ComputeFallAccel(s32 value);
    BOOL IsHeadingInView(int b);
    int GetPointHeading(Vec3 *b);
    s32 GetTargetHeading();
    s32 GetPlayerHeading();
    void SetMoveAnimation();
    void FaceHeading();
    u32 GetFacing();
    void SetFacing(int b);
    s32 GetAnimation();
    void SetAnimation(int b);
    void SetEffectca(BOOL b);
    void SetEffectc9(BOOL b);
    void SetEffectd7(BOOL b);
    void SetEffecte0(BOOL b);
    void SetSizedEffect158(BOOL b);
    void SetSizedEffect14e(BOOL b);
    void SpawnCondition2Effect();
    void SpawnFadeOutEffect();
    void SpawnGroundEffect();
    void SetGroundEffect(BOOL b);
    void SpawnEffectPairBelow();
    void SpawnSizedEffectfb();
    void SpawnTimeLimitEffect();
    void SpawnEffect7a();
    void SpawnOverheadEffect();
    void SpawnRateEffect(s32 b);
    void StopRecordEffect();
    s32 GetJumpVelocity();
    u16 GetNoActionTime();
    u8 GetTimeLimitSeconds();
    u8 GetRandomTargetChance();
    void GetMoveDistanceRange(s32 *b, s32 *c);
    int GetRandomHeight();
    u32 GetCaptureActionTime();
    int GetCaptureAction();
    s16 GetIdleActionValue();
    u8 GetIdleAction();
    BOOL IsLargeSize();
    BOOL IsSmallSize();
    void SetCollisionEnabled(BOOL b);
    void PlaySpeciesStreamSound();
    BOOL StartHopThenRemove();
    struct EffectHandleResult SpawnSizedEffectPart(int b);
    BOOL IsOutOfPlay();
    BOOL StartFlyAway();
    void ApplyCondition2();
    void ApplyCondition4();
    void ApplyCondition8();
    void SetIgnoresHomeArea(u8 b);
    BOOL IsBestPercentOver100();
    void LeaveAttackAnimHoldState();
    void SetAttackAnimHoldState();
    void RequestHeldEnd();
    BOOL IsNotInHoldOthersState();
    void SetHoldOthersState();
    BOOL IsNotInHpToLineTypeState();
    void SetHpToLineTypeState();
    BOOL IsNotInHealState();
    void SetHealState();
    BOOL IsNotInLeaveCenterEffectState();
    void SetLeaveCenterEffectState(s32 b);
    BOOL IsNotInAssistCenterEffectState();
    void SetAssistCenterEffectState(s32 b);
    void StartIndexedAction(s32 b);
    void StartFallStateAhead(s32 b);
    void SetFallState();
    void StartJumpAheadStateWithAngle(s32 b);
    void StartJumpAheadState(s32 b);
    void SetHiddenWaitStateWithFallAttack();
    void SetHiddenWaitStateWithFall();
    void SetHiddenWaitStateWithAngle(s32 b);
    void SetHiddenWaitState();
    void RequestOtherKind2Leave();
    void StartFadeOut();
    void StartChaseState(Vec3 *b);
    void StartTurnToFocusState();
    void SetState42();
    void FollowGroupLeader(Character *b);
    void ClearFollowerTarget();
    BOOL DismissFollower(s32 b);
    BOOL StartFollowerJumpSpin(Character *b);
    int GetExperienceReward();
    int GetGrantedExperience();
    int GetSightAngle();
    int GetFarDistance();
    BOOL ShouldShowCaptureNumber();
    void RequestLineHitReaction();
    BOOL IsCaptureRollWon();
    void SpawnCaptureFullEffect();
    s32 GetRecordCaptureCountNeeded();
    int GetCapturePercent();
    BOOL IsCapturedInstantly();
    BOOL IsIgnoringHits();
    s32 IgnoresLoops();
    BOOL IsInSteeredState();
    BOOL IsNotInFallOrJumpState();
    void CountDrawnLoop();
    void SetCaptureRoll(s32 b);
    void ReactToLineBreak();
    void ResetCaptureCount();
    void SetCaptureCount(s32 b, s32 c);
    BOOL IsCapturableNow();
    void ApplyPokemonFlags(u32 b);
    void GetMemberFollowPosition(s32 b, s32 c, Vec3 *d);
};

template <> void HSN::ObjLink<Pokemon>::AddToList();

inline PokemonList::~PokemonList() {
    while (mFirst != 0) {
        delete mFirst;
    }
}

class CharacterList {
public:
    CharacterList(Player *a) : mFirst(a) {}
    ~CharacterList() {
        while (mFirst != 0) {
            delete mFirst;
        }
    }

    Player *GetFirstCharacter();

    /* 00 */ Player *mFirst;
};

static inline int GetPokemonPointHeading(Pokemon *pokemon, const Vec3 &point) {
    Vec3 copy;
    copy.x = point.x;
    copy.y = point.y;
    copy.z = point.z;
    return pokemon->GetPointHeading(&copy);
}

static inline int GetPokemonPointDistance(Pokemon *pokemon, const Vec3 &point) {
    Vec3 copy;
    copy.x = point.x;
    copy.y = point.y;
    copy.z = point.z;
    return pokemon->GetPointDistance(&copy);
}

Vec3 GetViewSidePoint(Pokemon *character, BOOL farSide);
Vec3 PickWanderPoint(Pokemon *character);
BOOL HasRisenOutOfView(Pokemon *character);
BOOL IsNearViewSide(Pokemon *character);
void PickMoveTarget(Pokemon *pokemon);
