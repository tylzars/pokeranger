#include "main/code_0200e998.h"
#include "main/code_0200f410.h"
#include "main/code_020b132c.h"

#pragma thumb off

void Player::EnterLaplaceJumpOnState() {
    mState = PLAYER_STATE_LAPLACE_JUMP_ON;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FLY);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    Vec3 position = *GetCharacterHandlePosition(&mRideHandle);
    SetupJumpTo(&position);
}

// Off terrain flag 4 the player is first moved in +x, and Laplace is brought to that spot.
void Player::EnterLaplaceJumpOffState(Vec3 *goal) {
    Vec3 start;
    ReleaseRide();
    mState = PLAYER_STATE_LAPLACE_JUMP_OFF;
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

void Player::EnterPoseState() {
    mState = PLAYER_STATE_POSE;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_POSE);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    CreatePoseKoBillboard();
}

void Player::EnterHeldPoseState() {
    mState = PLAYER_STATE_HELD_POSE;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_POSE);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    CreatePoseKoBillboard();
}

void Player::EnterArriveWaitState() {
    mState = PLAYER_STATE_ARRIVE_WAIT;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
}

void Player::EnterWalkInState() {
    mState = PLAYER_STATE_WALK_IN;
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

void Player::EnterExitWaitState() {
    mState = PLAYER_STATE_EXIT_WAIT;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
}

void Player::EnterSlideInState() {
    mState = PLAYER_STATE_SLIDE_IN;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_WALK);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
    SetHiddenByState(TRUE);
    SetupRiseOffset();
}

void Player::EnterFadeOutState() {
    mState = PLAYER_STATE_FADE_OUT;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
}

void Player::EnterFadeInState() {
    mState = PLAYER_STATE_FADE_IN;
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

void Player::EnterSpinInState() {
    mState = PLAYER_STATE_SPIN_IN;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
}

void Player::EnterSpinOutState() {
    mState = PLAYER_STATE_SPIN_OUT;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
}

void EnterExitWalkState(Player *self, Vec3 *goal, s32 riseHeight, s32 startDelay, s32 hideDelay) {
    self->mState = PLAYER_STATE_EXIT_WALK;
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

void EnterDelayedSlideInState(Player *self, s32 startDelay, s32 endDelay) {
    self->mState = PLAYER_STATE_DELAYED_SLIDE_IN;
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

void Player::EnterAutoRunState() {
    mState = PLAYER_STATE_AUTO_RUN;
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

void Player::EnterStandHoldState() {
    mState = PLAYER_STATE_STAND_HOLD;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = FALSE;
}

void Player::EnterCatchHoldState() {
    mState = PLAYER_STATE_CATCH_HOLD;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_CATCH);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = FALSE;
    SetCharacterHeading(this, -0x25b3);
}

void Player::EnterDropWaitState() {
    mState = PLAYER_STATE_DROP_WAIT;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = FALSE;
    SetCharacterHeading(this, RADIANS_HALF_TURN);
}

void Player::EnterDropFallState() {
    mState = PLAYER_STATE_DROP_FALL;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FLY);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = FALSE;
    mVerticalVelocity = 0;
    SetCharacterHeading(this, RADIANS_HALF_TURN);
}

void Player::EnterDropLandState(s32 waitFrames) {
    mState = PLAYER_STATE_DROP_LAND;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_LANDING);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
    mLandingFrameCount = waitFrames;
    SetCharacterHeading(this, RADIANS_HALF_TURN);
}

void Player::EnterFallHideState() {
    mState = PLAYER_STATE_FALL_HIDE;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FALL);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
}

void Player::EnterLaunchState(Vec3 *goal) {
    Vec3 offset;
    mState = PLAYER_STATE_LAUNCH;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_DAMAGE);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
    SetHiddenByState(FALSE);
    offset = *goal;
    SubtractVecCopy(&offset, *GetPosition());
    if (VEC_Mag(&offset) > 0) {
        SetCharacterHeading(this, FX_Atan2(offset.x, offset.z));
    }
}

void Player::EnterSleepState() {
    mState = PLAYER_STATE_SLEEP;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_SLEEP);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    SetCharacterTurnEnabled(this, FALSE);
}

void Player::EnterStandFaceDownState() {
    mState = PLAYER_STATE_STAND_FACE_DOWN;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    SetCharacterTurnEnabled(this, FALSE);
    SetCharacterHeading(this, RADIANS_HALF_TURN);
}

void Player::EnterRideSpinState() {
    mState = PLAYER_STATE_RIDE_SPIN;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    SetCharacterTurnEnabled(this, FALSE);
    mInvincibleTimer = 120;
    mInvincible = TRUE;
}

void Player::EnterHoverState() {
    mState = PLAYER_STATE_HOVER;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_HOVER);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
    mUnk_6ec = 0;
    mUnk_6e8 = 0x2000;
    mStatusValues.mStatusFlags = mStatusValues.mStatusFlags | PLAYER_STATUS_FLAG_HOVERING;
}

s32 Player::EnterCharacterJumpState() {
    mState = PLAYER_STATE_CHARACTER_JUMP;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FALL);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
}
