#pragma once

#include "types.h"

struct ObjDescEntry;
#include "main/code_02003260G.h"
#include "main/code_020027b8.h"
#include "fixed_vector_math_4.h"
#include "main/code_020b2bfc.h"
#include "main/code_02007558.h"
#include "main/code_020b62ac.h"
#include "main/code_020dab14.h"
#include "main/code_020dac8c.h"
#include "main/code_020075cc.h"
#include "main/code_02046e8c.h"
#include "main/code_020079b0.h"
#include "main/code_02058450.h"
#include "main/code_0206a318.h"
#include "main/code_0206450c.h"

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
struct Unk020f18b4B;
class Control;
struct CachedDataFileRef;
struct ScriptThread;
struct MissionState;

class Unk02003260H {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual void vfunc_5();
    virtual void vfunc_6();
    virtual void vfunc_7();
    virtual void vfunc_8();
    virtual void vfunc_9();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual s32 vfunc_16(s32 a, s32 b, s32 c, s32 d);
    virtual s32 vfunc_17(s32 a, s32 b, s32 c, s32 d);
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual s32 vfunc_32(u32 a);
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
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
    virtual s32 vfunc_51(s32 a, s32 b, s32 c);
    virtual s32 vfunc_52(s32 a, s32 b, s32 c);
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
    virtual s32 vfunc_66();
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
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86();
    virtual void vfunc_87();
    virtual void vfunc_88();
    virtual void vfunc_89();
    virtual void vfunc_90();
    virtual void vfunc_91();
    virtual void vfunc_92();
    virtual void vfunc_93();
    virtual void vfunc_94();
    virtual void vfunc_95();
    virtual void vfunc_96();
    virtual void vfunc_97();
    virtual void vfunc_98();
    virtual void vfunc_99();
    virtual void vfunc_100();
    virtual Vec3 vfunc_101(s32 a);
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void vfunc_113();
    virtual void vfunc_114();
    virtual void vfunc_115(s32 a);
};

struct PlayerJumpData {
    /* 0x00 */ u16 mRiseSpeed;
    /* 0x02 */ u16 mGravity;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u8 mShiftCellsZ;
    /* 0x07 */ u8 mDistanceCells;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u16 mLandingFrameCount;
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
    /* 0x64 */ u16 mUnk_64;
    /* 0x66 */ u8 mUnk_66[0x2];
    /* 0x68 */ PlayerJumpData mUnk_68[2];
    /* 0x80 */ u8 mUnk_80[0x4];
    /* 0x84 */ u16 mLadderSpeed;
    /* 0x86 */ u16 mLadderAnimRatePercent;
    /* 0x88 */ u8 mUnk_88[0x4];
    /* 0x8c */ u16 mState48HoldFrameCount;
    /* 0x8e */ u8 mUnk_8e[0x2];
    /* 0x90 */ u16 mState48PushSpeed;
    /* 0x92 */ u16 mState48RiseSpeed;
    /* 0x94 */ u8 mUnk_94[0x2];
    /* 0x96 */ u16 mState48InvincibleFrameCount;
    /* 0x98 */ u16 mState49HoldFrameCount;
    /* 0x9a */ u8 mUnk_9a[0x2];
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
    /* 0xb2 */ u8 mUnk_b2[0x2];
    /* 0xb4 */ u16 mStatusHitSpeed;
    /* 0xb6 */ u16 mStatusHitRiseSpeed;
    /* 0xb8 */ u16 mStatusHitGravity;
    /* 0xba */ u16 mStatusHitInvincibleFrameCount;
    /* 0xbc */ u8 mUnk_bc[0x2];
    /* 0xbe */ u16 mJumpMoveDecel;
    /* 0xc0 */ u8 mUnk_c0[4];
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
    /* 0x0f */ u8 mUnk_0f[0x5];
};

struct Unk02012ef4B {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(Character *a);
    virtual s32 vfunc_0c();
    virtual s32 vfunc_10();
    virtual s32 vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1c();
    virtual void vfunc_20(u8 *a);
    virtual void vfunc_24(u8 *a);
};

class Pokemon;

struct Unk0201233cB {
    /* 0x00 */ s32 mX;
    /* 0x04 */ s32 mY;
};

#include "main/code_02002398.h"
#include "main/code_02014158.h"
#include "main/code_02090a0c.h"

struct Unk02003260D;
struct StatusValues;
class Unk020519ccK;

struct Unk02012ef4F : public Vec3 {
    Unk02012ef4F() {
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
    virtual s32 GetSpeciesNo();
    virtual s32 GetCharacterPartyIndex();
    virtual void SetCharacterPartyIndex(s32 a);
    virtual s32 TryEnterState(s32 a);
    virtual s32 TryStartTalkOrScript(s32 a);
    virtual void func_020023b8();
    virtual s32 IsControlDone();
    virtual void SetAnimUpdatesEnabled(s32 a);
    virtual ObjDescEntry **GetObjDescs();
    virtual s32 HasMapIcon();
    virtual void UpdateMoveInput();
    virtual void func_0200465c();
    virtual void UpdateAnim();
    virtual void DrawCharacter();
    virtual Vec3 func_02002434();
    virtual void SetPosition(Vec3 *a);
    virtual void SetPositionCoords(s32 a, s32 b, s32 c);
    virtual void ApplyHitArea(HitArea *a);
    virtual void func_020024b0(HitArea *a, Character *b);
    virtual s32 StopAndEnterState11();
    virtual s32 RequestSpawnMapChange(s32 a);
    virtual s32 HoldInState13();
    virtual s32 StopAndEnterState14();
    virtual s32 EndStateHoldAndRemove(Character *a);
    virtual s32 EndStateHold(Character *a);
    virtual s32 StopAndEnterState17();
    virtual s32 StartLaunchToward(Vec3 *a);
    virtual void StartCaptureReaction();
    virtual void StopCaptureReaction(s32 a);
    virtual void SetMemberIndex(s32 a);
    virtual s32 IsBusy();
    virtual void func_v2(CollCommon *a);
    virtual void UpdateTouchArea();
    virtual s32 TryTouch(s32 a, s32 b);

    Player(Unk02003260D *b, Map *c);
    Player *GetNextCharacter();
    void StartPendingLadderClimb();
    BOOL StartHover(s32 param_1);
    void StopCharacterJump();
    s32 StartCharacterJump();
    void SetSecondPose(s32 param_1);
    void StopPose();
    void StartPose(s32 param_1);
    BOOL StopRide(Vec3 *param_1, s32 param_2, s32 param_3);
    Character *PlaceRidePokemon();
    BOOL StartRide(Character *param_1);
    BOOL IsStateHoldOver();
    s32 HoldInState12();
    void CollideWithHitAreas();
    void func_02004204(s32 b);
    void func_02004fb0(s32 b);
    void func_02004fdc(s32 b);
    void UpdateNpcCollision();
    void UpdateSounds();
    void UpdateStatusTimers();
    void StopSlowTimer();
    void StopCondition4Timer();
    s32 GetStepFgm(s32 b);
    void ClearVelocity();
    BOOL IsAtScreenEdgeOrHit();
    void NopPlayerRide();
    BOOL TryGetCameraMoveHeading(s32 *b);
    void UpdateHoldTimer();
    void ClearToonShaded();
    void UpdateNoHitTimers();
    s32 EnterState32();
    void EnterState29();
    void EnterState28();
    void EnterState27();
    void EnterState26();
    void EnterState37(Vec3 *param_2);
    void EnterState17();
    void EnterState16(s32 b);
    void EnterState15();
    void EnterState14();
    void EnterState13();
    void EnterState12();
    void EnterState11();
    void EnterState63();
    void EnterState59();
    void EnterState58();
    void EnterState57();
    void EnterState56();
    void EnterState55();
    void EnterState62();
    void EnterState54();
    void EnterState53();
    void EnterState52();
    void EnterState10();
    void EnterState9();
    void EnterState25(Vec3 *param_2);
    void EnterState24();
    void EnterState22();
    void EnterState19();
    void EnterState18();
    void EnterState21();
    void EnterState20();
    void EnterState51();
    void EnterState50(Vec3 *b);
    void EnterState49(Vec3 *b);
    void EnterState48(Vec3 *b);
    void EnterState47();
    void EnterRideDamageState(Vec3 *b, s32 c);
    void EnterRideDamageStateStill();
    void EnterDamageState(Vec3 *b, s32 c);
    void EnterDamageStateStill();
    void EnterStandLandingState(u32 b);
    void EnterLandingState(u32 b);
    void EnterState45();
    void EnterState44();
    void EnterState43();
    void EnterState42();
    void EnterState41();
    void EnterState39();
    void EnterState38();
    void EnterState31();
    void EnterState30();
    void EnterLadderDownState();
    void EnterLadderUpState();
    void EnterLadderState();
    void EnterState6();
    void EnterState5();
    void EnterWalkState();
    void EnterState3();
    void EnterState2();
    void EnterRestState();
    void ResetStateFields();
    void CreatePoseKoBillboard();
    void ReleaseExtraBillboard();
    void SetupRide(s32 b, s32 c);
    void ReleaseRide();
    void NopPlayerUpdate();
    s32 GetPartyIndex();
    void StartSlowTimer();
    void func_02010b58();
    void func_02010ba4();
    void SetStatusValues(StatusValues b);
    s32 IsFreeAtOffset(Vec3 *b, s32 c, s32 d);
    BOOL TryEnterState63();
    BOOL TryUseLadder();
    BOOL IsAtLadderTop();
    BOOL TryStartFall();
    BOOL TryJumpDown();
    BOOL TryStartJump();
    s32 func_020117bc();
    s32 func_020117f4();
    BOOL FindFreeSpotBelow(Vec3 *b);
    BOOL SetupFall();
    BOOL UpdateJump();
    BOOL SetupJumpTo(Vec3 *b);
    BOOL SetupJumpDown();
    BOOL SetupJump(s32 b, s32 c, s32 d);
    BOOL StartFallPastCells();
    BOOL SetupFallPastCells();
    void func_02012574();
    void UpdateOccasionalMotion();
    void ResetOccasionalMotionTimer(s32 b);
    void SetMotion(s32 b);
    BOOL ApplyMotion(s32 b);
    void SetupMoveParams();
    void SetupProbeRadius();
    void SetupBodyRadius();
    BOOL IsOccasionalMotionAllowed();
    s32 GetOccasionalMotion(s32 b);
    void SetRideHeading(s32 b);

    /* 480 */ Unk020519ccK *mListHead;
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
    /* 55a */ s16 mCharacterId;
    /* 55c */ s16 mUnk_55c;
    /* 55e */ u16 mUnk_55e;
    /* 560 */ s32 mSpawnId;
    /* 564 */ u8 mUnk_564;
    /* 565 */ u8 mUnk_565;
    /* 566 */ u8 mUnk_566;
    /* 567 */ u8 mUnk_567[0xd];
    /* 574 */ ObjDescEntry *mObjDescs[31];
    /* 5f0 */ s32 mState;
    /* 5f4 */ u16 mSleepStatus;
    /* 5f6 */ u16 mUnk_5f6;
    /* 5f8 */ u16 mUnk_5f8;
    /* 5fa */ u16 mCondition4Timer;
    /* 5fc */ u16 mSlowTimer;
    /* 5fe */ u16 mStatusFlags;
    /* 600 */ u8 mTerrainEnabled;
    /* 601 */ u8 mHitAreaEnabled;
    /* 602 */ u8 mUnk_602[0x2];
    /* 604 */ s32 mCollisionBits;
    /* 608 */ u16 mUpdateFrames;
    /* 60a */ s16 mStateFrames;
    /* 60c */ u8 mUnk_60c;
    /* 60d */ u8 mSpawnedOnLadder;
    /* 60e */ u8 mUpdateHeld;
    /* 60f */ u8 mUnk_60f;
    /* 610 */ u16 mUpdateHoldTimer;
    /* 612 */ u8 mHit;
    /* 613 */ u8 mUnk_613;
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
    /* 650 */ Unk02012ef4F mVelocity;
    /* 65c */ s32 mVerticalVelocity;
    /* 660 */ s32 mState63VelocityZ;
    /* 664 */ s32 mJumpMoveSpeed;
    /* 668 */ u8 mMoveSpeedEasing;
    /* 669 */ u8 mUnk_669[0x3];
    /* 66c */ s32 mMoveSpeed;
    /* 670 */ s32 mDrawOffsetX;
    /* 674 */ s32 mDrawOffsetY;
    /* 678 */ s32 mDrawOffsetZ;
    /* 67c */ s32 mMotion;
    /* 680 */ u16 mUnk_680;
    /* 682 */ u8 mUnk_682[0x2];
    /* 684 */ s32 mUnk_684;
    /* 688 */ u16 mUnk_688;
    /* 68a */ u8 mUnk_68a[0x2];
    /* 68c */ BillboardAnimator mAnimator;
    /* 6b4 */ s32 mUnk_6b4;
    /* 6b8 */ BillboardAnimator mRideAnimator;
    /* 6e0 */ Billboard *mExtraBillboard;
    /* 6e4 */ u16 mInputRotationTimer;
    /* 6e6 */ u16 mUnk_6e6;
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
    /* 705 */ u8 mUnk_705[0x3];
    /* 708 */ s32 mJumpRiseSpeed;
    /* 70c */ s32 mJumpGravity;
    /* 710 */ s32 mJumpHeight;
    /* 714 */ s32 mUnk_714;
    /* 718 */ s32 mUnk_718;
    /* 71c */ s32 mUnk_71c;
    /* 720 */ s32 mUnk_720;
    /* 724 */ Vec3 mLandingPos;
    /* 730 */ u32 mLandingFrameCount;
    /* 734 */ s32 mRiseOffset;
    /* 738 */ Vec3 mLadderEndPos;
    /* 744 */ Vec3 mUnk_744;
    /* 750 */ s32 mRideKind;
    /* 754 */ CharacterHandle mRideHandle;
    /* 75c */ u8 mUnk_75c;
    /* 75d */ u8 mUnk_75d[0x3];
    /* 760 */ CachedDataFileRef *mRideDataFile;
    /* 764 */ u8 mUnk_764[0x8];
    /* 76c */ ObjDescEntry *mUnk_76c[31];
    /* 7e8 */ Unk0206a318C mUnk_7e8;
    /* 7f0 */ s32 mCameraLookAtX;
    /* 7f4 */ s32 mCameraLookAtY;
    /* 7f8 */ s32 mCameraLookAtZ;
    /* 7fc */ u8 mCameraLookAtSet;
    /* 7fd */ u8 mUnk_7fd[0x123];
};

struct Unk02003260B {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0c();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual s32 vfunc_18();
    /* 0x04 */ u8 mInUse;
    /* 0x05 */ u8 mUnk_05[0x6f];
};

struct CharacterMgr {
    CharacterMgr(u32 b);
    virtual ~CharacterMgr();

    /* 0x0004 */ u32 mCharacterCount;
    /* 0x0008 */ Player *mCharacters;
    /* 0x000c */ Unk02003260B *mControls;
    /* 0x0010 */ Unk02003ca0 *mCharacterHandles;
    /* 0x0014 */ Unk02003ca0 *mIdCacheHandles;
    /* 0x0018 */ s32 mIdCacheIndex;
    /* 0x001c */ Character *mUsedHead;
    /* 0x0020 */ Character *mFreeHead;
    /* 0x0024 */ s32 mUnk_24;
    /* 0x0028 */ s32 mUnk_28;
    /* 0x002c */ u32 mUnk_2c;
    /* 0x0030 */ Unk02092d04D mOutlineFades[5];
    /* 0x0094 */ Unk020b63a0 mOutlinePaletteVram[5];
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

struct EightWords {
    /* 0x00 */ s32 mWords[8];
};

struct TwelveWords {
    /* 0x00 */ s32 mWords[12];
};

struct Unk02003260Q {
    /* 0x00 */ s32 mEventId;
    /* 0x04 */ u16 mMapId;
    /* 0x06 */ u16 mKind;
    /* 0x08 */ EightWords mCorners;
    /* 0x28 */ TwelveWords mConditions;
};

struct YakumonoMessage {
    /* 0x00 */ s32 mMessageId;
    /* 0x04 */ u16 mMapId;
    /* 0x06 */ u16 mYakumonoId;
    /* 0x08 */ u16 mCharacterId;
    /* 0x0a */ u16 mUnk_0a;
    /* 0x0c */ TwelveWords mUnk_0c;
};

class MapMgr;

struct StatusValues {
    /* 0x00 */ u16 mSleepStatus;
    /* 0x02 */ u16 mUnk_02;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u16 mCondition4Timer;
    /* 0x08 */ u16 mSlowTimer;
    /* 0x0a */ u16 mStatusFlags;
};

struct Unk02003260D {
    /* 0x00 */ s16 mPlayerIndex;
    /* 0x02 */ u8 mUnk_02[2];
    /* 0x04 */ s32 mPlayerKind;
    /* 0x08 */ s32 mRideKind;
    /* 0x0c */ StatusValues mStatusValues;
    /* 0x18 */ Vec3 mPosition;
    /* 0x24 */ s32 mHeading;
    /* 0x28 */ s16 mPlayerIdOrDataIndex;
    /* 0x2a */ s16 mCharacterIndex;
    /* 0x2c */ s32 mSpawnId;
    /* 0x30 */ StatusValues mClearedStatusValues;
};

extern CharacterMgr *gCharacterMgr;
extern u16 data_020f1880;
extern MapMgr *gMapMgr;
extern MissionState *gMissionState;
extern u8 data_020e4554[];
extern u8 data_020e45c4[];
extern u8 data_020e4768[];
extern u8 data_020e4780[];
extern u8 data_020e47a8[];
extern u8 data_020e48a8[];
extern const OutlineColorPulse data_020dc6ac[5];

s32 FindNearbyYakumono(CharacterMgr *mgr, u32 characterId, Vec3 *center, s32 radius);
s32 FindYakumono(CharacterMgr *mgr, u32 characterId);
s32 FindKind2Character(CharacterMgr *mgr, u32 characterId);
s32 SpawnKind2Character(CharacterMgr *mgr, u32 characterId, Vec3 *position);
Character *FindCharacter(CharacterMgr *mgr, u32 characterId);
s32 FindOrAddCharacterHandle(CharacterMgr *mgr, Character *character);
Unk02003260B *FindFreeControl(CharacterMgr *mgr);
inline void *operator new(unsigned long a, CharacterMgr *b) {
    return FindFreeControl(b);
}
Character *TakeFreeCharacter(CharacterMgr *mgr);
class MapCamera;
void UpdateCharacters(CharacterMgr *mgr, MapCamera *views, s32 viewCount);
void UnlinkCharacter(CharacterMgr *mgr, Character *character);
void AddFreeCharacter(CharacterMgr *mgr, Character *character);
void AddActiveCharacter(CharacterMgr *mgr, Character *character);
void DeleteControlClear(Unk02003260B *control);

Character *DeleteCharacterClear(Character *character);
s32 GetCharacterControlScriptId(Character *character);
s32 func_02003d04(Character *character, u32 b, s32 force);
void func_02003d4c(Character *character, s32 paused);
s32 IsCharacterShownOnMap(Character *character);

// callees without a header yet
BOOL IsCharacterHandleValid(void *self);
Vec3 *GetCharacterHandlePosition(CharacterHandle *handle);
Vec3 *SubtractFromVec(Vec3 *vec, const Vec3 &other);
void operator delete(void *block);
void SetColorFadeValue(struct ColorFade *fade, u32 color, u32 alpha);

#include "main/code_020077e0.h"
#include "main/code_02053a20.h"

#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
