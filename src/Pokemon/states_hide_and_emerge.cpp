#include "Character/spawns_from_character.h"
#include "Pokemon/segment_chain.h"
#include "Pokemon/pokemon.h"

#pragma thumb on

// Appears from hiding for one animation, then hides again.
void Pokemon::UpdatePeekOutState(Vec3 *velocity) {
    s32 timer;
    switch (mStep) {
        case 0:
            SpawnEffectPairBelow();
            SetGroundEffect(FALSE);
            SetAnimation(POKEMON_ANIM_ATTACK1);
            mHidden = 0;
            SetCollisionEnabled(TRUE);
            PlaySpeciesStreamSound();
            mStep = 1;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SpawnEffectPairBelow();
                mHidden = 1;
                SetCollisionEnabled(FALSE);
                timer = mNoActionTimer;
                if (timer < 180) {
                    mNoActionTimer = 180;
                }
                SetAnimation(POKEMON_ANIM_STAND);
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

void Pokemon::UpdatePeekDelayState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            mStateTimer = GetSightActionTime();
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                SetState(POKEMON_STATE_PEEK_OUT);
            }
            break;
    }
}

void Pokemon::UpdateSinkState(Vec3 *velocity) {
    if ((mUpdateFrames & 15) == 0) {
        SpawnEffectPairBelow();
    }
    switch (mStep) {
        case 0:
            SetAnimation(POKEMON_ANIM_STAND_ABILITY);
            mStep = 1;
            break;
        case 1:
            velocity->y = -0x200;
            if (velocity->y + GetPosition()->y < -0x8000) {
                SetPosition(GetPosition()->x, 0, GetPosition()->z);
                mHidden = 1;
                mDrawFlags &= ~BILLBOARD_FLAG_CLIPPED;
                SetState(POKEMON_STATE_MOVE);
            } else {
                mHidden = 0;
                mClipHeight = -GetPosition()->y >> 9;
                mDrawFlags |= BILLBOARD_FLAG_CLIPPED;
                SetGroundEffect(TRUE);
            }
            break;
    }
}

// Launches from below the ground, clipped until it is above it, and lands back with collision on.
void Pokemon::UpdateEmergeState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetGroundEffect(FALSE);
            SpawnEffectPairBelow();
            SetAnimation(POKEMON_ANIM_ABILITY_STAND);
            mVelocityY = GetJumpVelocity();
            SetPosition(GetPosition()->x, -0x8000, GetPosition()->z);
            mStep = 1;
            break;
        case 1:
            mVelocityY += mBaseFallAccel;
            velocity->y = mVelocityY;
            mHidden = 0;
            if (velocity->y + GetPosition()->y < 0) {
                mClipHeight = -GetPosition()->y >> 9;
                mDrawFlags |= BILLBOARD_FLAG_CLIPPED;
            } else {
                mDrawFlags &= ~BILLBOARD_FLAG_CLIPPED;
                mStep = 2;
            }
            break;
        case 2:
            mVelocityY += mBaseFallAccel;
            velocity->y = mVelocityY;
            if (velocity->y < 0) {
                if (velocity->y + GetPosition()->y <= 0) {
                    velocity->y = -GetPosition()->y;
                    SetCollisionEnabled(TRUE);
                    SpawnEffectPairBelow();
                    SetState(POKEMON_STATE_MOVE);
                }
            }
            break;
    }
}

// Leaps out from below the ground.
void Pokemon::UpdateLeapOutState(Vec3 *velocity) {
    s32 spawned = 0;
    s32 anyAbove = 0;
    u32 i;
    s32 timer;
    Vec3 position;
    Vec3 position2;
    Vec3 *segment;
    switch (mStep) {
        case 0:
            if (mAbilityStandDesc != 0) {
                SetAnimation(POKEMON_ANIM_ABILITY_STAND);
            } else {
                SetAnimation(POKEMON_ANIM_WALK);
            }
            SetGroundEffect(FALSE);
            SpawnEffectPairBelow();
            mVelocityY = GetJumpVelocity();
            SetPosition(GetPosition()->x, -0x8000, GetPosition()->z);
            PickMoveTarget(this);
            mTurnHeading = mHeading;
            FaceHeading();
            mHidden = 0;
            mStep = 1;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                if (GetAnimation() == POKEMON_ANIM_ABILITY_STAND) {
                    SetAnimation(POKEMON_ANIM_WALK);
                }
            }
            if (mSegmentChain != NULL) {
                for (i = 0; i < mSegmentChain->mData->mSegmentCount; i++) {
                    segment = GetSegmentPosition(mSegmentChain, i);
                    if (segment->y > 0) {
                        if (mSegmentChain->mData != NULL && i <= mSegmentChain->mData->mSegmentCount) {
                            mSegmentChain->mSegments[i].mBillboard->mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
                        }
                    } else {
                        if (mSegmentChain->mData != NULL && i <= mSegmentChain->mData->mSegmentCount) {
                            mSegmentChain->mSegments[i].mBillboard->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
                        }
                        if (spawned == 0 && (mUpdateFrames & 15) == 0) {
                            spawned = 1;
                            position.x = segment->x;
                            position.y = segment->y;
                            position.z = segment->z;
                            SpawnEffectPairAt(&position);
                        }
                    }
                }
            }
            mVelocityY += mBaseFallAccel;
            velocity->y = mVelocityY;
            AddHeadingStep(velocity, GetRunSpeed(), mTurnHeading);
            if (velocity->y < 0) {
                if (velocity->y + GetPosition()->y <= 0) {
                    SpawnEffectPairBelow();
                    if (mSegmentChain != NULL) {
                        mHidden = 1;
                        mStep = 3;
                    } else {
                        velocity->y = -GetPosition()->y;
                        if (mStandAbilityDesc != 0) {
                            SetAnimation(POKEMON_ANIM_STAND_ABILITY);
                            mStep = 2;
                        } else {
                            mStep = 10;
                        }
                    }
                }
            }
            break;
        case 2:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mStep = 10;
            }
            break;
        case 3:
            mVelocityY += mBaseFallAccel;
            velocity->y = mVelocityY;
            for (i = spawned; i < mSegmentChain->mData->mSegmentCount; i++) {
                segment = GetSegmentPosition(mSegmentChain, i);
                if (segment->y > 0) {
                    anyAbove = 1;
                    if (mSegmentChain->mData != NULL && i <= mSegmentChain->mData->mSegmentCount) {
                        mSegmentChain->mSegments[i].mBillboard->mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
                    }
                    if (spawned == 0 && (mUpdateFrames & 15) == 0) {
                        spawned = 1;
                        position2.x = segment->x;
                        position2.y = segment->y;
                        position2.z = segment->z;
                        SpawnEffectPairAt(&position2);
                    }
                } else {
                    if (mSegmentChain->mData != NULL && i <= mSegmentChain->mData->mSegmentCount) {
                        mSegmentChain->mSegments[i].mBillboard->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
                    }
                }
            }
            if (anyAbove == 0) {
                velocity->y = -GetPosition()->y;
                mStep = 10;
            }
            break;
        case 10:
            mHidden = 1;
            timer = mNoActionTimer;
            if (timer < 240) {
                mNoActionTimer = 240;
            }
            SetState(POKEMON_STATE_DECIDE);
            break;
    }
}
