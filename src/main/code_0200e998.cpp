#include "main/code_0200e998.h"
#include "main/code_0200f410.h"

#pragma thumb off

void Player::EnterState24() {
    mState = 24;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FLY);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    Vec3 position = *GetCharacterHandlePosition(&mRideHandle);
    SetupJumpTo(&position);
}

void Player::EnterState25(Vec3 *goal) {
    Vec3 start;
    ReleaseRide();
    mState = 25;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FLY);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    if (GetProbeTerrainBitsAt(*this, GetPosition(), 4) != 0) {
        start = *GetPosition();
    } else {
        start = *GetPosition();
        start.x += 0x6000;
        mPos.x = start.x;
        mPos.y = start.y;
        mPos.z = start.z;
    }
    SpawnOrMoveLaplace(mAccessMap, &start);
    SetupJumpTo(goal);
}

void Player::EnterState9() {
    mState = 9;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_POSE);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    CreatePoseKoBillboard();
}

void Player::EnterState10() {
    mState = 10;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_POSE);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    CreatePoseKoBillboard();
}

void Player::EnterState52() {
    mState = 52;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
}

void Player::EnterState53() {
    mState = 53;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_WALK);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
}

void Player::EnterState54() {
    mState = 54;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_WALK);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
}

void Player::EnterState62() {
    mState = 62;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
}

void Player::EnterState55() {
    mState = 55;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_WALK);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
    SetHiddenByState(TRUE);
    SetupRiseOffset();
}

void Player::EnterState56() {
    mState = 56;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
}

void Player::EnterState57() {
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

void Player::EnterState58() {
    mState = 58;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
}

void Player::EnterState59() {
    mState = 59;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
}

void EnterState60(Player *self, Vec3 *goal, s32 riseHeight, s32 startDelay, s32 hideDelay) {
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

void EnterState61(Player *self, s32 startDelay, s32 endDelay) {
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

void Player::EnterState63() {
    mState = 63;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_RUN);
    ResetStateFields();
    mHitAreaEnabled = TRUE;
    mTerrainEnabled = TRUE;
}

void Player::EnterState11() {
    mState = 11;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FALL);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
}

void Player::EnterState12() {
    mState = 12;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = FALSE;
}

void Player::EnterState13() {
    mState = 13;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_CATCH);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = FALSE;
    SetCharacterHeading(this, -0x25b3);
}

void Player::EnterState14() {
    mState = 14;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = FALSE;
    SetCharacterHeading(this, 0x3244);
}

void Player::EnterState15() {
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

void Player::EnterState16(s32 waitFrames) {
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

void Player::EnterState17() {
    mState = 17;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FALL);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
}

void Player::EnterState37(Vec3 *goal) {
    Vec3 offset;
    Vec3 position;
    mState = 37;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_DAMAGE);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
    SetHiddenByState(FALSE);
    offset = *goal;
    position = *GetPosition();
    SubtractFromVec(&offset, position);
    if (VEC_Mag(&offset) > 0) {
        SetCharacterHeading(this, FX_Atan2(offset.x, offset.z));
    }
}

void Player::EnterState26() {
    mState = 26;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_SLEEP);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    SetCharacterTurnEnabled(this, FALSE);
}

void Player::EnterState27() {
    mState = 27;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    SetCharacterTurnEnabled(this, FALSE);
    SetCharacterHeading(this, 0x3244);
}

void Player::EnterState28() {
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

void Player::EnterState29() {
    mState = 29;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_HOVER);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
    mUnk_6ec = 0;
    mUnk_6e8 = 0x2000;
    mStatusValues.mStatusFlags = mStatusValues.mStatusFlags | 1;
}

s32 Player::EnterState32() {
    mState = 32;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FALL);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
}
