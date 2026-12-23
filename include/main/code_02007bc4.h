#pragma once

#include "types.h"
#include "main/code_02003260.h"
#include "main/code_020b132c.h"

struct HitArea;
struct ObjDescEntry;

// Motion numbers of the player.
#define PLAYER_MOTION_STAND 1
#define PLAYER_MOTION_WALK 3
#define PLAYER_MOTION_RUN 4
#define PLAYER_MOTION_DAMAGE 5
#define PLAYER_MOTION_FALL 6
#define PLAYER_MOTION_FLY 7
#define PLAYER_MOTION_LADDER 8
#define PLAYER_MOTION_LANDING 11
#define PLAYER_MOTION_RIDE_WALK 15
#define PLAYER_MOTION_SLEEP 17
#define PLAYER_MOTION_POSE 18
#define PLAYER_MOTION_CATCH 22
#define PLAYER_MOTION_HOVER 23
class UnkStruct_02007bc4;

class UnkStruct_B {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual s32 vfunc_3();
    virtual Vec3 *vfunc_4();

    /* 0x04 */ u8 mKindBits;
    /* 0x05 */ u8 mTargetMask;
    /* 0x06 */ u8 mHitKind;
    /* 0x07 */ u8 mUnk_07[0x2d];
    /* 0x34 */ UnkStruct_02007bc4 *mOwner;
};

class UnkStruct_02007bc4 : public Unk02003260A {
public:
    virtual void vfunc_134(s32 a);
    virtual s32 vfunc_138();
    virtual void vfunc_13c();
    virtual Vec3 *vfunc_140();
    virtual void vfunc_144();
    virtual void vfunc_148();
    virtual void vfunc_14c(struct HitArea *a);
    virtual void vfunc_150(struct HitArea *a, UnkStruct_02007bc4 *b);
    virtual s32 vfunc_154(UnkStruct_02007bc4 *a);
    virtual void vfunc_158();
    virtual void vfunc_15c();
    virtual void vfunc_160();
    virtual void vfunc_164();
    virtual void vfunc_168();
    virtual void EndStateHold();
    virtual s32 vfunc_170(UnkStruct_02007bc4 *a);
    virtual void vfunc_174();
    virtual void vfunc_178();
    virtual void vfunc_17c();
    virtual void vfunc_180();
    virtual void vfunc_184();
    virtual void vfunc_188(s32 a);
    virtual s32 vfunc_18c();
    virtual void vfunc_190(s32 a);
    virtual void vfunc_194();
    virtual s32 IsBusy();

    void StartPendingLadderClimb();
    BOOL StartHover(s32 param_1);
    void StopCharacterJump();
    s32 StartCharacterJump();
    void SetSecondPose(s32 param_1);
    void StopPose();
    void UpdateCurrentState();
    void func_020090d8();
    void func_0200a03c();
    void StartPose(s32 param_1);
    BOOL StopRide(Vec3 *param_1, s32 param_2, s32 param_3);
    Unk02003260A *PlaceRidePokemon();
    BOOL StartRide(Unk02003260A *param_1);
    s32 func_02008744(Vec3 *param_1);
    s32 func_02008878();
    BOOL IsStateHoldOver();
    s32 EndStateHoldAndRemove(Unk02003260A *a);
    s32 StopAndEnterState14();
    s32 HoldInState13();
    s32 HoldInState12();
    s32 RequestSpawnMapChange(s32 a);
    s32 StopAndEnterState11();
    void CollideWithHitAreas();
    void func_02004204(s32 b);
    void SetDamageFlash(s32 b);
    void func_02004fb0(s32 b);
    void func_02004fdc(s32 b);
    s32 func_020051a8();
    void func_0200cedc();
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
    s32 TryEnterState(s32 b);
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
    s32 func_020105f4(s32 b);
    void func_02010718(s32 b);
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
    void func_02012630(s32 b);
    void UpdateOccasionalMotion();
    void ResetOccasionalMotionTimer(s32 b);
    void SetMotion(s32 b);
    BOOL ApplyMotion(s32 b);
    void func_02012a88(Vec3 *b);
    void SetupMoveParams();
    void SetupProbeRadius();
    void SetupBodyRadius();
    BOOL IsOccasionalMotionAllowed();
    s32 GetOccasionalMotion(s32 b);
    void SetRideHeading(s32 b);
};
