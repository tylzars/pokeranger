#include "Effect/effect_control.h"
#include "Effect/effect_emitter.h"
#include "Effect/effect_base.h"
#include "Map/map.h"
#include "fixed_arctangent.h"
#include "fixed_divide_and_square_root.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Effect/effect_sound_queue.h"
#include "Collision/hit_area.h"
#include "types.h"
#include "Math/arc_cosine.h"
#include "Math/vector_math.h"
#include "Sprite/billboard.h"
#include "Character/character_mgr.h"
#include "Character/character.h"
#include "Math/sin_cos.h"
#include "Effect/effect_mgr.h"
#include "Graphics/shadow_settings.h"
#include "Effect/emitter_functions.h"
#include "Sprite/anim_player.h"
#include "Math/random.h"
#include "Effect/effect_sequence.h"
#include "Memory/new_and_delete.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Effect/jagged_beam_create_and_stops.h"

#pragma thumb off

// Heading of the horizontal part of a vector.
s16 GetVectorHeading(Vec3 *vector) {
    return FX_Atan2(-vector->x, -vector->z);
}

u8 GetHeadingQuadrant(s32 heading) {
    if (heading < -RADIANS_QUARTER_TURN) {
        return 3;
    }
    if (heading < 0) {
        return 2;
    }
    if (heading < RADIANS_QUARTER_TURN) {
        return 1;
    }
    return 0;
}

// Unit vector on the ground plane for a heading quadrant.
void GetQuadrantDirection(Vec3 *direction, s32 quadrant) {
    direction->y = 0;
    switch (quadrant) {
        case 0:
            direction->x = 0xfffff225;
            direction->z = 0x800;
            break;
        case 1:
            direction->x = 0xfffff225;
            direction->z = -0x800;
            break;
        case 2:
            direction->x = 0xddb;
            direction->z = -0x800;
            break;
        case 3:
            direction->x = 0xddb;
            direction->z = 0x800;
            break;
    }
}

// Turns the emitter velocity to the point at the same speed; new effects live until they reach it.
void AimEmitterAtPoint(EffectEmitter *emitter, Vec3 *point) {
    Vec3 offset;
    s32 speed;
    if (emitter != NULL) {
        offset.x = point->x - emitter->mPos.x;
        offset.y = 0;
        offset.z = point->z - emitter->mPos.z;
        if (offset.x != 0 || offset.z != 0) {
            offset.y = point->y - emitter->mPos.y;
            speed = VEC_Mag(&emitter->mVelocity);
            if (speed != 0) {
                emitter->mLifeFrameCount = FX_DivS32(VEC_Mag(&offset), speed);
                VEC_Normalize(&offset, &offset);
                offset.x = MUL_FIXED12_ROUNDED(offset.x, speed);
                offset.y = MUL_FIXED12_ROUNDED(offset.y, speed);
                offset.z = MUL_FIXED12_ROUNDED(offset.z, speed);
                emitter->mVelocity.x = offset.x;
                emitter->mVelocity.y = offset.y;
                emitter->mVelocity.z = offset.z;
                emitter->mAngle = GetVectorHeading(&offset);
                emitter->mUseAngle = 1;
            } else {
                emitter->mLifeFrameCount = 0;
                emitter->mUseAngle = 0;
            }
        }
    }
}

HitArea *GetEffectHitArea(EffectControl *effect) {
    if (effect->mMgr->mHitAreas == NULL) {
        return NULL;
    }
    return FindHitArea(&effect->mMgr->mHitAreas->mActiveList, effect->mHitAreaSerial);
}

void AddEffectToList(EffectControl *effect, EffectControl **head) {
    if (*head != NULL) {
        (*head)->mPrevEffect = effect;
        effect->mNextEffect = *head;
    } else {
        effect->mNextEffect = NULL;
    }
    effect->mPrevEffect = NULL;
    *head = effect;
}

void RemoveEffectFromList(EffectControl *effect, EffectControl **head) {
    if (effect->mNextEffect != NULL) {
        effect->mNextEffect->mPrevEffect = effect->mPrevEffect;
    }
    if (effect->mPrevEffect != NULL) {
        effect->mPrevEffect->mNextEffect = effect->mNextEffect;
        return;
    }
    if (*head == effect) {
        *head = effect->mNextEffect;
    }
}

EffectControl::EffectControl(EffectMgr *system) {
    mEffectId = 0;
    mLifeTimer = 0;
    mState = EFFECT_STATE_FREE;
    mOwner.mCharacter = 0;
    mSerial = 0;
    mColorAnim = NULL;
    mPrevEffect = NULL;
    AddEffectToList(this, &system->mFreeList);
}

EffectControl::~EffectControl() {}

void MarkEffectFinished(EffectControl *effect) {
    effect->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    effect->mState = EFFECT_STATE_ENDED;
}

void StopActiveEffect(EffectControl *effect) {
    if (effect->mState != EFFECT_STATE_ACTIVE) {
        return;
    }
    MarkEffectFinished(effect);
    if (effect->mPlayingSoundSerial != 0) {
        StopEffectSound(gEffectSoundQueue, effect->mPlayingSoundSerial, 0);
    }
    if (effect->mColorAnim != NULL) {
        StopEffectColorAnim(gEffectColorAnimPool, effect->mColorAnim);
        effect->mColorAnim = NULL;
    }
    if (effect->mTargetMask != 0) {
        if (effect->mMgr->mHitAreas != NULL) {
            RequestHitAreaRemovalBySerial(&effect->mMgr->mHitAreas->mActiveList, effect->mHitAreaSerial);
        }
    }
}

void SetEffectHitCallback(EffectControl *effect, void (*callback)(HitArea *, HitArea *)) {
    HitArea *area;
    if (effect->mTargetMask == 0) {
        return;
    }
    area = GetEffectHitArea(effect);
    if (area != NULL) {
        area->mHitCallback = callback;
    }
}

void ClearEffectSteering(EffectControl *effect) {
    effect->mSteerMode = EFFECT_STEER_NONE;
    effect->mTurnPerFrame = 0;
}

void SetEffectSteerDirection(EffectControl *effect, Vec3 *direction, s32 turns) {
    effect->mSteerMode = EFFECT_STEER_DIRECTION;
    effect->mSteerDirection.x = direction->x;
    effect->mSteerDirection.y = direction->y;
    effect->mSteerDirection.z = direction->z;
    effect->mSteerDirection.y = 0;
    VEC_Normalize(&effect->mSteerDirection, &effect->mSteerDirection);
    effect->mTurnPerFrame = MUL_FIXED12_ROUNDED(turns, RADIANS_FULL_TURN);
}

static inline s32 MulByInverseLength(s32 dot, s32 inverse) {
    return MUL_FIXED12_ROUNDED(dot, inverse);
}

// Turns or moves an effect's velocity toward its steering direction or point.
void AdvanceEffectSteering(EffectControl *effect) {
    s32 invLenOrRate;
    s32 crossOrDist;
    s32 dot;
    s32 turnOrRatio;
    switch (effect->mSteerMode) {
        case EFFECT_STEER_NONE:
            break;
        case EFFECT_STEER_DIRECTION:
            if (effect->mVelocity.x == 0 && effect->mVelocity.z == 0) {
                return;
            }
            if (effect->mTurnPerFrame == 0) {
                return;
            }
            // The angle to turn comes from the dot product and its side from the cross product.
            invLenOrRate = ComputeInverseSqrt(MUL_FIXED12_ROUNDED(effect->mVelocity.x, effect->mVelocity.x) +
                                              MUL_FIXED12_ROUNDED(effect->mVelocity.z, effect->mVelocity.z));
            crossOrDist = MUL_FIXED12_ROUNDED(effect->mSteerDirection.x, effect->mVelocity.z) -
                          MUL_FIXED12_ROUNDED(effect->mSteerDirection.z, effect->mVelocity.x);
            dot = MUL_FIXED12_ROUNDED(effect->mSteerDirection.x, effect->mVelocity.x) +
                  MUL_FIXED12_ROUNDED(effect->mSteerDirection.z, effect->mVelocity.z);
            dot = MulByInverseLength(dot, invLenOrRate);
            turnOrRatio = 0;
            if (dot >= 0) {
                if (dot < 0x1000) {
                    turnOrRatio = LookupArcCos(dot >> 2);
                }
            } else {
                if (dot <= -0x1000) {
                    turnOrRatio = RADIANS_HALF_TURN;
                } else {
                    turnOrRatio = RADIANS_HALF_TURN - LookupArcCos(-dot >> 2);
                }
            }
            if (turnOrRatio > effect->mTurnPerFrame) {
                turnOrRatio = effect->mTurnPerFrame;
            } else {
                effect->mTurnPerFrame = 0;
            }
            if (crossOrDist < 0) {
                RotateVecY(&effect->mVelocity, -turnOrRatio);
            } else {
                RotateVecY(&effect->mVelocity, turnOrRatio);
            }
            break;
        case EFFECT_STEER_POINT:
            if (effect->mVelocity.x == 0 && effect->mVelocity.z == 0) {
                return;
            }
            if (effect->mTurnPerFrame == 0) {
                return;
            }
            {
                Vec3 pos = *effect->GetPosition();
                pos.x = effect->mSteerDirection.x - pos.x;
                pos.z = effect->mSteerDirection.z - pos.z;
                crossOrDist = FX_Sqrt(MUL_FIXED12_ROUNDED(pos.x, pos.x) + MUL_FIXED12_ROUNDED(pos.z, pos.z));
                // When steering to a point the turn value serves as the speed.
                invLenOrRate = effect->mTurnPerFrame;
                if (crossOrDist < invLenOrRate) {
                    pos.x = effect->mSteerDirection.x;
                    pos.z = effect->mSteerDirection.z;
                    SetBillboardPosition(*effect, pos);
                    effect->mVelocity.z = 0;
                    effect->mVelocity.x = effect->mVelocity.z;
                    effect->mTurnPerFrame = 0;
                } else {
                    turnOrRatio = DivideFixed(pos.x, crossOrDist);
                    effect->mVelocity.x = MUL_FIXED12_ROUNDED(turnOrRatio, invLenOrRate);
                    invLenOrRate = effect->mTurnPerFrame;
                    turnOrRatio = DivideFixed(pos.z, crossOrDist);
                    effect->mVelocity.z = MUL_FIXED12_ROUNDED(turnOrRatio, invLenOrRate);
                }
            }
            break;
    }
}

// Keeps the hit area of an effect at its place, with its current size and speed.
void UpdateEffectHitArea(EffectControl *effect) {
    HitArea *area;
    s32 extent;
    s32 holeExtent;
    s32 scale;
    if (effect->mTargetMask != 0) {
        Vec3 pos = *effect->GetPosition();
        area = GetEffectHitArea(effect);
        if (area != NULL) {
            area->mKindBits = effect->mHitKindBits;
            area->mTargetMask = effect->mTargetMask;
            pos.x += effect->mHitOffsetX;
            pos.z += effect->mHitOffsetZ;
            area->mPos.x = pos.x;
            area->mPos.y = pos.y;
            area->mPos.z = pos.z;
            holeExtent = effect->mSizeX >> 4;
            extent = holeExtent;
            if (effect->mHitExtentScale != 0x1000) {
                extent = MUL_FIXED12_ROUNDED(extent, effect->mHitExtentScale);
            }
            scale = effect->mEffectScaleX;
            if (scale != 0x1000) {
                extent = MUL_FIXED12_ROUNDED(extent, scale);
            }
            if (effect->mHitHoleExtentScale != 0x1000) {
                holeExtent = MUL_FIXED12_ROUNDED(holeExtent, effect->mHitHoleExtentScale);
            }
            if (scale != 0x1000) {
                holeExtent = MUL_FIXED12_ROUNDED(holeExtent, scale);
            }
            area->mExtent = extent;
            area->mHoleExtent = holeExtent;
            area->mScaledExtent = MUL_FIXED12_ROUNDED(area->mScale, area->mExtent);
            area->mScaledHoleExtent = MUL_FIXED12_ROUNDED(area->mScale, area->mHoleExtent);
            s32 *velocity = &effect->mVelocity.x;
            area->mVelocity.x = velocity[0];
            area->mVelocity.y = velocity[1];
            area->mVelocity.z = velocity[2];
            area->mEffect = effect;
        }
    }
}

void AdvanceActiveEffect(EffectControl *effect) {
    switch (effect->mState) {
        case EFFECT_STATE_FREE:
            return;
        case EFFECT_STATE_ACTIVE:
            AdvanceEffectMotion(effect);
            UpdateEffectHitArea(effect);
            effect->mAliveFrames++;
            break;
        case EFFECT_STATE_ENDED:
            break;
    }
}

void AdvanceEffectArcSpeed(EffectControl *effect) {
    effect->mUnk_348 += effect->mUnk_340;
    if (effect->mUnk_348 > 0) {
        effect->mUnk_340 -= effect->mUnk_344;
    } else {
        effect->mFinishRequested = EFFECT_FINISH_REQUESTED;
    }
}

void AdvanceEffectStraight(EffectControl *effect) {
    Vec3 pos = *effect->GetPosition();
    pos.x += effect->mVelocity.x;
    pos.y += effect->mVelocity.y;
    pos.z += effect->mVelocity.z;
    SetBillboardPosition(*effect, pos);
}

void AdvanceEffectArcPos(EffectControl *effect, BOOL isUp) {
    Vec3 pos = *effect->GetPosition();
    pos.x += effect->mVelocity.x >> 1;
    pos.z += effect->mVelocity.z >> 1;
    if (isUp != 0) {
        pos.y += effect->mUnk_340;
    } else {
        pos.y -= effect->mUnk_340;
    }
    SetBillboardPosition(*effect, pos);
}

void AdvanceEffectArcUp(EffectControl *effect) {
    AdvanceEffectArcPos(effect, TRUE);
    AdvanceEffectArcSpeed(effect);
}

void AdvanceEffectArcDown(EffectControl *effect) {
    AdvanceEffectArcPos(effect, FALSE);
    AdvanceEffectArcSpeed(effect);
}

// Slows evenly until half of its life is left, then speeds up evenly back the way it came.
void AdvanceEffectOutAndBack(EffectControl *effect) {
    Vec3 pos = *effect->GetPosition();
    pos.x += effect->mVelocity.x;
    pos.y += effect->mVelocity.y;
    pos.z += effect->mVelocity.z;
    SetBillboardPosition(*effect, pos);
    if (effect->mLifeTimer == effect->mHalfLifeFrameCount) {
        effect->mVelocity.x = effect->mUnk_340;
        effect->mVelocity.y = effect->mUnk_344;
        effect->mVelocity.z = effect->mUnk_348;
    } else if (effect->mLifeTimer > effect->mHalfLifeFrameCount) {
        effect->mUnk_340 = -effect->mVelocity.x;
        effect->mUnk_344 = -effect->mVelocity.y;
        effect->mUnk_348 = -effect->mVelocity.z;
        effect->mVelocity.x -= FX_DivS32(effect->mVelocity.x, effect->mLifeTimer - effect->mHalfLifeFrameCount);
        effect->mVelocity.y -= FX_DivS32(effect->mVelocity.y, effect->mLifeTimer - effect->mHalfLifeFrameCount);
        effect->mVelocity.z -= FX_DivS32(effect->mVelocity.z, effect->mLifeTimer - effect->mHalfLifeFrameCount);
    } else {
        effect->mVelocity.x += effect->mUnk_340;
        effect->mVelocity.y += effect->mUnk_344;
        effect->mVelocity.z += effect->mUnk_348;
    }
}

void AdvanceEffectWave(EffectControl *effect) {
    s32 wave;
    s32 offsetY;
    s32 phase;
    if (effect->mEffectId != 0x127) {
        wave = LookupCos(effect->mUnk_348);
    } else {
        wave = LookupSin(effect->mUnk_348);
    }
    offsetY = MUL_FIXED12_ROUNDED(wave, effect->mUnk_340);
    effect->mUnk_348 = effect->mUnk_348 + effect->mUnk_344;
    phase = effect->mUnk_348;
    if (phase > RADIANS_FULL_TURN) {
        SetupEffectWave(effect);
        effect->mUnk_348 = phase - RADIANS_FULL_TURN;
    }
    AdvanceEffectStraight(effect);
    effect->mBillboardPos.y += offsetY;
}

void AdvanceEffectArcToGround(EffectControl *effect) {
    AdvanceEffectArcPos(effect, TRUE);
    effect->mUnk_348 += effect->mUnk_340;
    if (effect->mUnk_348 > 0 || effect->mBillboardPos.y > 0) {
        effect->mUnk_340 -= effect->mUnk_344;
    } else {
        effect->mFinishRequested = EFFECT_FINISH_REQUESTED;
    }
}

void AdvanceEffectSlowing(EffectControl *effect) {
    AdvanceEffectStraight(effect);
    effect->mVelocity.x -= FX_DivS32(effect->mVelocity.x, effect->mUnk_340);
    effect->mVelocity.y -= FX_DivS32(effect->mVelocity.y, effect->mUnk_340);
    effect->mVelocity.z -= FX_DivS32(effect->mVelocity.z, effect->mUnk_340);
    if ((u32) effect->mUnk_340 > 1) {
        effect->mUnk_340--;
    }
}

void AddEffectAnimOffset(EffectControl *effect, Character *owner, Vec3 *pos) {
    if (effect->mUseAnimOffset == 0) {
        return;
    }
    pos->x += (effect->mAnim.mOffsetX >> 8) << 9;
    pos->y += (effect->mAnim.mOffsetY >> 8) << 9;
    if (owner != NULL) {
        pos->y -= (owner->mAnim.mOffsetY >> 8) << 9;
    }
}

void AdvanceEffectFollowOwner(EffectControl *effect) {
    Character *owner = effect->mOwner.GetCharacter();
    if (owner != NULL) {
        Vec3 pos = *owner->GetPosition();
        pos.x += effect->mOffset.x;
        pos.y += effect->mOffset.y;
        pos.z += effect->mOffset.z;
        AddEffectAnimOffset(effect, owner, &pos);
        SetBillboardPosition(*effect, pos);
        SetEffectAnimByOwnerAnim(effect, owner->mAnim.mAnimIndex, owner->mFacingMode);
    }
}

void AdvanceEffectFollowOwnerXz(EffectControl *effect) {
    Character *owner = effect->mOwner.GetCharacter();
    if (owner != NULL) {
        Vec3 pos = *effect->GetPosition();
        Vec3 target = *owner->GetPosition();
        target.x += effect->mOffset.x;
        target.y = pos.y;
        target.z += effect->mOffset.z;
        AddEffectAnimOffset(effect, NULL, &target);
        SetBillboardPosition(*effect, target);
        SetEffectAnimByOwnerAnim(effect, owner->mAnim.mAnimIndex, owner->mFacingMode);
    }
}

// Moves an effect one frame by its kind of motion and lays a shadow under it if it uses one.
void AdvanceEffectMotion(EffectControl *effect) {
    u32 i;
    s32 size;
    ShadowMgr *shadows;
    Shadow *shadow;
    AdvanceEffectSteering(effect);
    if (effect->mUseShadow != 0 && gShadowMgr != NULL) {
        Vec3 pos = *effect->GetPosition();
        size = effect->mSizeX >> 4;
        if (effect->mEffectScaleX != 0x1000) {
            size = MUL_FIXED12_ROUNDED(size, effect->mEffectScaleX);
        }
        pos.y = 0;
        shadows = gShadowMgr;
        for (i = 0; i < 12; i++) {
            if (shadows->mShadowQueued[i] == 0) {
                shadows->mShadowQueued[i] = 1;
                shadows->mShadows[i].mHidden = 0;
                SetShadowSize(&shadows->mShadows[i], size);
                SetShadowAlphaRate(&shadows->mShadows[i], 0x20);
                shadow = &shadows->mShadows[i];
                shadow->mPosition.x = pos.x;
                shadow->mPosition.y = pos.y;
                shadow->mPosition.z = pos.z;
                break;
            }
        }
    }
    switch (effect->mMoveKind) {
        case EFFECT_MOVE_STRAIGHT:
            AdvanceEffectStraight(effect);
            break;
        case EFFECT_MOVE_ARC_UP:
            AdvanceEffectArcUp(effect);
            break;
        case EFFECT_MOVE_ARC_DOWN:
            AdvanceEffectArcDown(effect);
            break;
        case EFFECT_MOVE_OUT_AND_BACK:
            AdvanceEffectOutAndBack(effect);
            break;
        case EFFECT_MOVE_WAVE:
            AdvanceEffectWave(effect);
            break;
        case EFFECT_MOVE_ARC_TO_GROUND:
            AdvanceEffectArcToGround(effect);
            break;
        case EFFECT_MOVE_SLOWING:
            AdvanceEffectSlowing(effect);
            break;
        case EFFECT_MOVE_FOLLOW_OWNER:
            AdvanceEffectFollowOwner(effect);
            break;
        case EFFECT_MOVE_FOLLOW_OWNER_XZ:
            AdvanceEffectFollowOwnerXz(effect);
            break;
    }
}

void RefreshEffectScale(EffectControl *effect) {
    s32 sizeX;
    s32 sizeY;
    s32 sizeZ;
    if (effect->mEffectScaleX == 0x1000) {
        sizeX = effect->mSizeX;
    } else {
        sizeX = MUL_FIXED12_ROUNDED(effect->mSizeX, effect->mEffectScaleX);
    }
    if (effect->mEffectScaleY == 0x1000) {
        sizeY = effect->mSizeY;
    } else {
        sizeY = MUL_FIXED12_ROUNDED(effect->mSizeY, effect->mEffectScaleY);
    }
    if (effect->mEffectScaleZ == 0x1000) {
        sizeZ = effect->mSizeZ;
    } else {
        sizeZ = MUL_FIXED12_ROUNDED(effect->mSizeZ, effect->mEffectScaleZ);
    }
    effect->mScale.x = sizeX;
    effect->mScale.y = sizeY;
    effect->mScale.z = sizeZ;
}

s32 AdvanceEffectEndCondition(EffectControl *effect, s32 animEnding) {
    BOOL isOver = FALSE;
    switch (effect->mEndKind) {
        case EFFECT_END_LIFE:
            if (effect->mLifeTimer != 0) {
                effect->mLifeTimer = effect->mLifeTimer - 1;
                if (effect->mLifeTimer == 0) {
                    isOver = TRUE;
                }
            }
            break;
        case EFFECT_END_ANIM_LOOPS:
            if (animEnding != 0) {
                if (effect->mLifeTimer != 0) {
                    effect->mLifeTimer = effect->mLifeTimer - 1;
                    if (effect->mLifeTimer == 0) {
                        isOver = TRUE;
                    }
                }
            }
            break;
        case EFFECT_END_RESIZED:
            if (effect->mResizeKind != 0) {
                if (effect->mResizeTimer == 0) {
                    isOver = TRUE;
                }
            }
            break;
        case EFFECT_END_FADED:
            if (effect->mFadeAlpha == effect->mEndAlpha) {
                isOver = TRUE;
            }
            break;
    }
    return isOver;
}

void AdvanceEffectSpin(EffectControl *effect) {
    switch (effect->mSpinKind) {
        case EFFECT_SPIN_NONE:
            break;
        case EFFECT_SPIN_SUBTRACT:
            effect->mSpinAngle = effect->mSpinAngle - effect->mSpinSpeed;
            effect->mAngle = effect->mSpinAngle;
            break;
        case EFFECT_SPIN_ADD:
            effect->mSpinAngle = effect->mSpinAngle + effect->mSpinSpeed;
            effect->mAngle = effect->mSpinAngle;
            break;
        case 3:
            break;
    }
}

void AdvanceEffectResize(EffectControl *effect) {
    switch (effect->mResizeKind) {
        case EFFECT_RESIZE_NONE:
            break;
        case EFFECT_RESIZE_BOTH:
            if (effect->mResizeTimer != 0) {
                effect->mSizeX = effect->mSizeX - FX_DivS32(effect->mSizeX - effect->mEndSize, effect->mResizeTimer);
                effect->mSizeY = effect->mSizeX;
                effect->mResizeTimer--;
                if (effect->mResizeTimer == 0) {
                    effect->mSizeX = effect->mEndSize;
                    effect->mSizeY = effect->mEndSize;
                }
                RefreshEffectScale(effect);
            }
            break;
        case EFFECT_RESIZE_Y:
            if (effect->mResizeTimer != 0) {
                effect->mSizeY = effect->mSizeY - FX_DivS32(effect->mSizeY - effect->mEndSize, effect->mResizeTimer);
                effect->mResizeTimer--;
                if (effect->mResizeTimer == 0) {
                    effect->mSizeY = effect->mEndSize;
                }
                RefreshEffectScale(effect);
            }
            break;
        case EFFECT_RESIZE_X:
            if (effect->mResizeTimer != 0) {
                effect->mSizeX = effect->mSizeX - FX_DivS32(effect->mSizeX - effect->mEndSize, effect->mResizeTimer);
                effect->mResizeTimer--;
                if (effect->mResizeTimer == 0) {
                    effect->mSizeX = effect->mEndSize;
                }
                RefreshEffectScale(effect);
            }
            break;
    }
}

void AdvanceEffectAlpha(EffectControl *effect) {
    if (effect->mFadeDelayTimer != 0) {
        effect->mFadeDelayTimer--;
    } else if (effect->mFadeTimer != 0) {
        effect->mFadeAlpha =
            (u8) (FX_DivS32((effect->mFadeTimer - 1) * (effect->mFadeAlpha - effect->mEndAlpha), effect->mFadeTimer) +
                  effect->mEndAlpha);
        effect->mFadeTimer--;
        if (effect->mFadeTimer == 0) {
            effect->mFadeAlpha = effect->mEndAlpha;
        }
        if (effect->mTargetMask != 0) {
            if (effect->mFadeAlpha <= 10) {
                if (effect->mMgr->mHitAreas != NULL) {
                    SetHitAreaEnabled(&effect->mMgr->mHitAreas->mActiveList, effect->mHitAreaSerial, FALSE);
                }
            } else if (effect->mHitAreaDisabled == 0) {
                if (effect->mMgr->mHitAreas != NULL) {
                    SetHitAreaEnabled(&effect->mMgr->mHitAreas->mActiveList, effect->mHitAreaSerial, TRUE);
                }
            }
        }
    }
    if (effect->mAlphaMax > effect->mFadeAlpha) {
        SetEffectBaseAlpha(effect, effect->mFadeAlpha);
    } else {
        SetEffectBaseAlpha(effect, effect->mAlphaMax);
    }
}

void SpawnTrailEffect(EffectControl *effect) {
    Character *owner;
    if (effect->mTrailEffectId != 0) {
        if (RandomBelow(effect->mMgr->mRandom, 6) == 0) {
            Vec3 pos = *effect->GetPosition();
            pos.x += RandomSigned(effect->mMgr->mRandom, 0x1000);
            pos.z += RandomSigned(effect->mMgr->mRandom, 0x1000);
            owner = effect->mOwner.GetCharacter();
            SpawnEffect(effect->mMgr, effect->mTrailEffectId, owner, &pos, NULL, NULL, 0x14, 0, 0, 6);
        }
    }
}

void SpawnEffectAtObject(EffectControl *effect, u32 effectId, u16 targetMask) {
    EffectEmitter *child;
    Character *owner;
    Vec3 pos = *effect->GetPosition();
    Vec3 direction;
    GetQuadrantDirection(&direction, effect->mAnimId);
    owner = effect->mOwner.GetCharacter();
    child = SpawnEffect(effect->mMgr, effectId, owner, &pos, &direction, NULL, 0xffff, targetMask, 0, 6);
    if (child != NULL) {
        if (effect->mEndEffectsScaled == 1) {
            child->mScaleX = effect->mEffectScaleX;
            child->mScaleY = effect->mEffectScaleY;
            child->mScaleZ = effect->mEffectScaleZ;
        }
        if (effect->mCullDisabled == 1) {
            child->mCullDisabled = TRUE;
        }
    }
}

void FinishEffect(EffectControl *effect) {
    StopActiveEffect(effect);
    if (effect->mEndSoundId != 0xffff) {
        QueueEffectSound(gEffectSoundQueue, effect->mEndSoundId);
    }
    if (effect->mEndEffectId != 0) {
        SpawnEffectAtObject(effect, effect->mEndEffectId, 0);
    }
    if (effect->mEndHitEffectId != 0) {
        SpawnEffectAtObject(effect, effect->mEndHitEffectId, effect->mTargetMask);
    }
}

void ShiftEffectHitArea(EffectControl *effect) {
    HitArea *area;
    if (effect->mTargetMask != 0 && effect->mHitAreaFollowsAnim != 0) {
        area = GetEffectHitArea(effect);
        if (area != NULL) {
            Vec3 pos = area->mPos;
            pos.x += effect->mAnim.mOffsetY >> 8;
            pos.z += effect->mAnim.mOffsetY >> 8;
            area->mPos.x = pos.x;
            area->mPos.y = pos.y;
            area->mPos.z = pos.z;
        }
    }
}

void AdvanceEffectAnimAndEnd(EffectControl *effect) {
    BOOL isOver;
    effect->GetPosition();
    isOver = FALSE;
    if (effect->mColorAnim != NULL) {
        effect->mTintColor = effect->mColorAnim->mColor[0] | (effect->mColorAnim->mColor[1] << 5) |
                             (effect->mColorAnim->mColor[2] << 10);
        if (AdvanceEffectColorAnim(effect->mColorAnim) == FALSE) {
            effect->mColorAnim = NULL;
        }
    }
    s32 animEnding = effect->mAnim.IsAnimEnding(effect->mData);
    if (animEnding != 0) {
        if (effect->mStopAnimAtEnd == 1) {
            effect->mAnim.mFlags |= ANIM_FLAG_PAUSED;
        }
    }
    if (AdvanceEffectEndCondition(effect, animEnding) != 0) {
        isOver = TRUE;
    } else if (effect->mFinishRequested != 0) {
        isOver = TRUE;
    } else if (effect->mCullPending == 1) {
        effect->mEndSoundId = 0xffff;
        effect->mEndEffectId = 0;
        effect->mEndHitEffectId = 0;
        isOver = TRUE;
    }
    if (isOver == FALSE) {
        AdvanceEffectSpin(effect);
        AdvanceEffectResize(effect);
        AdvanceEffectAlpha(effect);
        SpawnTrailEffect(effect);
        ShiftEffectHitArea(effect);
    } else {
        FinishEffect(effect);
    }
}

// FALSE also marks the object to end
BOOL IsEffectInViewOrCull(EffectControl *effect) {
    if (gMapMgr == NULL) {
        return TRUE;
    }
    if (effect->mCullDisabled != 0) {
        return TRUE;
    }
    Map *view = gMapMgr->mViewMap;
    if (IsPointInMapView(view, effect->GetPosition()) != FALSE) {
        return TRUE;
    }
    effect->mCullPending = TRUE;
    return FALSE;
}

s32 GetLayerSortDepth(s32 layer) {
    switch (layer) {
        case 2:
            return 0x4000;
        case 4:
            return 0x6000;
        case 8:
            return 0x8000;
        case 16:
            return 0x400000;
        case 32:
            return 0x800000;
        case 64:
            return 0x1000000;
    }
    return 0;
}

// Draws one effect, sorted by depth, unless it is free, out of view or fully clear.
void DrawEffect(EffectControl *effect, s32 tint) {
    CharacterHandle ownerRef;
    CharacterHandle *ownerRefPtr;
    Character *owner;
    s32 alpha;
    s32 depth;
    s32 ownerNumber;
    u16 color;
    s32 green;
    s32 red;
    s32 blue;
    EnumInt greenProduct;
    if (effect->mState == EFFECT_STATE_FREE) {
        return;
    }
    if (IsEffectInViewOrCull(effect) == FALSE) {
        return;
    }
    alpha = GetEffectBaseAlpha(effect);
    if (alpha == 0) {
        return;
    }
    ownerRefPtr = &ownerRef;
    ownerRef.mCharacter = effect->mOwner.mCharacter;
    ownerRef.mSerial = effect->mOwner.mSerial;
    owner = ownerRefPtr->GetCharacter();
    if (owner != NULL) {
        s32 kind = owner->GetCharacterKind();
        if (kind == CHARACTER_KIND_FIELD_POKEMON || kind == CHARACTER_KIND_FOLLOWER) {
            // Some species leave one effect of their own undrawn while a draw flag is set on them.
            ownerNumber = owner->GetCharacterId();
            if (ownerNumber == SPECIES_DIGDA || ownerNumber == SPECIES_DAGTRIO || ownerNumber == SPECIES_TUTININ) {
                if (effect->mEffectId == 101 && (owner->mDrawFlags & BILLBOARD_FLAG_HIDDEN_AS_OTHER) != 0) {
                    return;
                }
            }
            if (ownerNumber == SPECIES_BETBETER) {
                if (effect->mEffectId == 100 && (owner->mDrawFlags & BILLBOARD_FLAG_HIDDEN_AS_OTHER) != 0) {
                    return;
                }
            }
            if (ownerNumber == SPECIES_BETBETON) {
                if (effect->mEffectId == 0x176 && (owner->mDrawFlags & BILLBOARD_FLAG_HIDDEN_AS_OTHER) != 0) {
                    return;
                }
            }
            if (ownerNumber == SPECIES_MAGUMAGGU) {
                if (effect->mEffectId == 0x13f && (owner->mDrawFlags & BILLBOARD_FLAG_HIDDEN_AS_OTHER) != 0) {
                    return;
                }
            }
            if (ownerNumber == SPECIES_MAGUKARUGO) {
                if (effect->mEffectId == 0x179 && (owner->mDrawFlags & BILLBOARD_FLAG_HIDDEN_AS_OTHER) != 0) {
                    return;
                }
            }
        }
    }
    if (effect->mDepthLayer != 1) {
        depth = GetLayerSortDepth(effect->mDepthLayer);
    } else {
        depth = effect->GetPosition()->z;
    }
    // The tint and the colour of the effect are multiplied channel by channel.
    color = effect->mTintColor;
    StartDivide((tint & 31) * (color & 31), 31);
    greenProduct = (EnumInt) (((tint & 0x3e0) >> 5) * ((color & 0x3e0) >> 5));
    red = GetDivideQuotient();
    StartDivide(greenProduct, 31);
    blue = ((tint & 0x7c00) >> 10) * ((color & 0x7c00) >> 10);
    green = GetDivideQuotient();
    blue = FX_DivS32(blue, 31);
    SetBillboardColor(*effect, red | (green << 5) | (blue << 10));
    SetZSortPolygonAttr(*effect, 0, 0, 3, 0, (u8) alpha, 0);
    DrawOrAddZSort(*effect, depth, 3);
}

void AdvanceEffectAtPlayRate(EffectControl *effect) {
    s16 *playRateSum;
    if (effect->mState == EFFECT_STATE_FREE) {
        return;
    }
    effect->mPlayRateSum = effect->mPlayRateSum + effect->mPlayRate;
    playRateSum = &effect->mPlayRateSum;
    while (effect->mPlayRateSum >= 0x1000) {
        AdvanceEffectAnimAndEnd(effect);
        AdvanceEffectBase(effect);
        *playRateSum = *playRateSum - 0x1000;
    }
}

// Variants outside 4 to 8 use the values of variant 7.
void InitEffectArc(EffectControl *effect) {
    switch (effect->mVariant) {
        case 4:
            effect->mUnk_340 = 0x199;
            effect->mUnk_344 = 30;
            effect->mUnk_348 = 0;
            break;
        case 5:
            effect->mUnk_340 = 0x332;
            effect->mUnk_344 = 60;
            effect->mUnk_348 = 0;
            break;
        case 6:
            effect->mUnk_340 = 0x597;
            effect->mUnk_344 = 80;
            effect->mUnk_348 = 0;
            break;
        case 7:
            effect->mUnk_340 = 0x7fd;
            effect->mUnk_344 = 100;
            effect->mUnk_348 = 0;
            break;
        case 8:
            effect->mUnk_340 = 0xffa;
            effect->mUnk_344 = 200;
            effect->mUnk_348 = 0;
            break;
        default:
            effect->mUnk_340 = 0x7fd;
            effect->mUnk_344 = 100;
            effect->mUnk_348 = 0;
            break;
    }
}

void InitEffectArcToGround(EffectControl *effect) {
    effect->mUnk_340 = 0;
    effect->mUnk_348 = 0x1000;
    switch (effect->mVariant) {
        case 4:
            effect->mUnk_344 = 12;
            break;
        case 5:
            effect->mUnk_344 = 32;
            break;
        case 6:
            effect->mUnk_344 = 60;
            break;
        case 7:
            effect->mUnk_344 = 100;
            break;
        case 8:
            effect->mUnk_344 = 140;
            break;
        default:
            effect->mUnk_344 = 61;
            break;
    }
}

void InitEffectOutAndBack(EffectControl *effect) {
    effect->mUnk_340 = effect->mUnk_344 = effect->mUnk_348 = 0;
}

void SetupEffectWave(EffectControl *effect) {
    s32 amplitudeScale;
    effect->mUnk_340 = RandomBelow(effect->mMgr->mRandom, 0x100) + 0x200;
    effect->mUnk_344 = RandomBelow(effect->mMgr->mRandom, 0xd6) + 0x8e;
    effect->mUnk_348 = 0;
    switch (effect->mVariant) {
        case 4:
            amplitudeScale = 0x400;
            break;
        case 5:
            amplitudeScale = 0x800;
            break;
        case 6:
            amplitudeScale = 0x1000;
            break;
        case 7:
            amplitudeScale = 0x2000;
            break;
        case 8:
            amplitudeScale = 0x4000;
            break;
    }
    effect->mUnk_340 = MUL_FIXED12_ROUNDED(effect->mUnk_340, amplitudeScale);
}

void InitEffectSlowing(EffectControl *effect) {
    effect->mUnk_340 = effect->mVariant;
}

void InitEffectMotion(EffectControl *effect) {
    switch (effect->mMoveKind) {
        case EFFECT_MOVE_ARC_UP:
        case EFFECT_MOVE_ARC_DOWN:
            InitEffectArc(effect);
            break;
        case EFFECT_MOVE_OUT_AND_BACK:
            InitEffectOutAndBack(effect);
            break;
        case EFFECT_MOVE_WAVE:
            SetupEffectWave(effect);
            break;
        case EFFECT_MOVE_SLOWING:
            InitEffectSlowing(effect);
            break;
        case EFFECT_MOVE_ARC_TO_GROUND:
            InitEffectArcToGround(effect);
            break;
        default:
            effect->mUnk_340 = 0;
            effect->mUnk_344 = 0;
            effect->mUnk_348 = 0;
            break;
    }
}

void SetEffectAnimByHeading(EffectControl *effect, s32 heading) {
    if (effect->mVariant == 1) {
        s32 quadrant = GetHeadingQuadrant(heading);
        if (quadrant == 2 || quadrant == 3) {
            effect->mAnimId = 1;
            SetAnim(&effect->mAnim, effect->mData, effect->mAnimId);
            return;
        }
        effect->mAnimId = 0;
        SetAnim(&effect->mAnim, effect->mData, effect->mAnimId);
        return;
    }
    if (effect->mVariant == 2) {
        effect->mAnimId = GetHeadingQuadrant(heading);
        SetAnim(&effect->mAnim, effect->mData, effect->mAnimId);
    }
}

// Picks the animation of a directional effect to suit the way its owner is facing.
void SetEffectAnimByOwnerAnim(EffectControl *effect, s32 ownerAnimIndex, s32 directionMode) {
    s32 animId = 0;
    if (effect->mVariant == 1) {
        switch (directionMode) {
            case FACING_MODE_NONE:
            case FACING_MODE_EIGHT_WAY:
            case FACING_MODE_SIX_WAY:
            case FACING_MODE_FOUR_WAY:
                break;
            case FACING_MODE_FOUR_WAY_FROM_PREV:
                if (ownerAnimIndex > 1) {
                    animId = 1;
                }
                break;
            case FACING_MODE_TWO_WAY:
                break;
        }
        effect->mAnimId = (u8) animId;
        SetAnim(&effect->mAnim, effect->mData, effect->mAnimId);
    } else if (effect->mVariant == 2) {
        switch (directionMode) {
            case FACING_MODE_NONE:
                break;
            case FACING_MODE_EIGHT_WAY:
                animId = ownerAnimIndex >> 1;
                break;
            case FACING_MODE_SIX_WAY:
                switch (ownerAnimIndex) {
                    case 0:
                    case 1:
                        animId = 0;
                        break;
                    case 2:
                    case 3:
                        animId = 1;
                        break;
                    case 4:
                        animId = 2;
                        break;
                    case 5:
                        animId = 3;
                        break;
                }
                break;
            case FACING_MODE_FOUR_WAY:
                animId = ownerAnimIndex;
                break;
            case FACING_MODE_FOUR_WAY_FROM_PREV:
                animId = ownerAnimIndex;
                break;
            case FACING_MODE_TWO_WAY:
                if (ownerAnimIndex != 0) {
                    animId = 3;
                }
                break;
        }
        effect->mAnimId = (u8) animId;
        SetAnim(&effect->mAnim, effect->mData, effect->mAnimId);
    }
}

#pragma thumb on
