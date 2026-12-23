#include "main/code_0200e998.h"
#include "main/code_0200f410.h"

#pragma thumb off

void UnkStruct_02007bc4::EnterState24() {
    mState = 24;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FLY);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    Vec3 position = *GetCharacterHandlePosition(&mRideHandle);
    SetupJumpTo(&position);
}

void UnkStruct_02007bc4::EnterState25(Vec3 *goal) {
    Vec3 start;
    ReleaseRide();
    mState = 25;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FLY);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    if (GetProbeTerrainBitsAt(&mProbe, vfunc_130(), 4) != 0) {
        start = *vfunc_130();
    } else {
        start = *vfunc_130();
        start.x += 0x6000;
        mPosX = start.x;
        mPosY = start.y;
        mPosZ = start.z;
    }
    SpawnOrMoveLaplace(mMap, &start);
    SetupJumpTo(goal);
}

void UnkStruct_02007bc4::EnterState9() {
    mState = 9;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_POSE);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    CreatePoseKoBillboard();
}

void UnkStruct_02007bc4::EnterState10() {
    mState = 10;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_POSE);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    CreatePoseKoBillboard();
}

void UnkStruct_02007bc4::EnterState52() {
    mState = 52;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
}

void UnkStruct_02007bc4::EnterState53() {
    mState = 53;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_WALK);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
}

void UnkStruct_02007bc4::EnterState54() {
    mState = 54;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_WALK);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
}

void UnkStruct_02007bc4::EnterState62() {
    mState = 62;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
}

void UnkStruct_02007bc4::EnterState55() {
    mState = 55;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_WALK);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
    func_02004204(TRUE);
    func_02012574();
}

void UnkStruct_02007bc4::EnterState56() {
    mState = 56;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
}

void UnkStruct_02007bc4::EnterState57() {
    mState = 57;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
    mRiseOffset = 0x2800;
    mColorBlend = 30;
    mAlpha = 0;
}

void UnkStruct_02007bc4::EnterState58() {
    mState = 58;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
}

void UnkStruct_02007bc4::EnterState59() {
    mState = 59;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
}

void EnterState60(UnkStruct_02007bc4 *self, Vec3 *goal, s32 riseHeight, s32 startDelay, s32 hideDelay) {
    self->mState = 60;
    self->mStateFrames = 0;
    self->SetMotion(PLAYER_MOTION_STAND);
    self->ResetStateFields();
    self->mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(self, FALSE);
    self->mTerrainEnabled = TRUE;
    self->mRiseOffset = 0;
    self->mTargetX = goal->x;
    self->mTargetY = goal->y;
    self->mTargetZ = goal->z;
    self->mRiseHeight = riseHeight;
    if (startDelay == 0) {
        startDelay = 1;
    }
    self->mRiseOrEndDelayTimer = startDelay;
    self->mHideOrStartDelay = hideDelay;
}

void EnterState61(UnkStruct_02007bc4 *self, s32 startDelay, s32 endDelay) {
    self->mState = 61;
    self->mStateFrames = 0;
    self->SetMotion(PLAYER_MOTION_WALK);
    self->ResetStateFields();
    self->mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(self, FALSE);
    self->mTerrainEnabled = TRUE;
    self->mRiseOffset = 0x4000;
    if (startDelay == 0) {
        startDelay = 1;
    }
    self->mHideOrStartDelay = startDelay;
    self->mRiseOrEndDelayTimer = endDelay;
}

void UnkStruct_02007bc4::EnterState63() {
    mState = 63;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_RUN);
    ResetStateFields();
    mHitAreaEnabled = TRUE;
    mTerrainEnabled = TRUE;
}

void UnkStruct_02007bc4::EnterState11() {
    mState = 11;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FALL);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
}

void UnkStruct_02007bc4::EnterState12() {
    mState = 12;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = FALSE;
}

void UnkStruct_02007bc4::EnterState13() {
    mState = 13;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_CATCH);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = FALSE;
    SetCharacterHeading(this, -0x25b3);
}

void UnkStruct_02007bc4::EnterState14() {
    mState = 14;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = FALSE;
    SetCharacterHeading(this, 0x3244);
}

void UnkStruct_02007bc4::EnterState15() {
    mState = 15;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FLY);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = FALSE;
    mVerticalVelocity = 0;
    SetCharacterHeading(this, 0x3244);
}

void UnkStruct_02007bc4::EnterState16(s32 waitFrames) {
    mState = 16;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_LANDING);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
    mLandingFrameCount = waitFrames;
    SetCharacterHeading(this, 0x3244);
}

void UnkStruct_02007bc4::EnterState17() {
    mState = 17;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FALL);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
}

void UnkStruct_02007bc4::EnterState37(Vec3 *goal) {
    Vec3 offset;
    Vec3 position;
    mState = 37;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_DAMAGE);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
    func_02004204(FALSE);
    offset = *goal;
    position = *vfunc_130();
    SubtractFromVec(&offset, &position);
    if (VEC_Mag(&offset) > 0) {
        SetCharacterHeading(this, FX_Atan2(offset.x, offset.z));
    }
}

void UnkStruct_02007bc4::EnterState26() {
    mState = 26;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_SLEEP);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    SetCharacterTurnEnabled(this, FALSE);
}

void UnkStruct_02007bc4::EnterState27() {
    mState = 27;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    SetCharacterTurnEnabled(this, FALSE);
    SetCharacterHeading(this, 0x3244);
}

void UnkStruct_02007bc4::EnterState28() {
    mState = 28;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    SetCharacterTurnEnabled(this, FALSE);
    mInvincibleTimer = 120;
    mInvincible = TRUE;
}

void UnkStruct_02007bc4::EnterState29() {
    mState = 29;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_HOVER);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
    mUnk_6ec = 0;
    mUnk_6e8 = 0x2000;
    mStatusFlags = mStatusFlags | 1;
}

s32 UnkStruct_02007bc4::EnterState32() {
    mState = 32;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FALL);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
}
