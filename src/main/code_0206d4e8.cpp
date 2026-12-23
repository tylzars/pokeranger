#include "main/code_0206d4e8.h"
#include "main/code_0206cb2c.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02007010.h"
#include "main/code_0206bfb4.h"
#include "fixed_vector_math.h"
#include "main/code_02047210.h"
#include "main/code_02090a0c.h"

#pragma thumb off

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

void AdvanceEffectArcPos(EffectControl *effect, s32 isUp) {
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
        phase = effect->mUnk_348;
        if (phase < 0) {
            phase = -phase;
        }
        wave = gSinCosTable[((((phase << 16) / 0x6488) & 0xffff) >> 4) * 2 + 1];
    } else if (effect->mUnk_348 >= 0) {
        wave = gSinCosTable[((((effect->mUnk_348 << 16) / 0x6488) & 0xffff) >> 4) * 2];
    } else {
        wave = -gSinCosTable[((((-effect->mUnk_348 << 16) / 0x6488) & 0xffff) >> 4) * 2];
    }
    offsetY = MUL_FIXED12_ROUNDED(wave, effect->mUnk_340);
    effect->mUnk_348 = effect->mUnk_348 + effect->mUnk_344;
    phase = effect->mUnk_348;
    if (phase > 0x6488) {
        SetupEffectWave(effect);
        effect->mUnk_348 = phase - 0x6488;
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
    Character *owner = IsCharacterHandleValid(&effect->mOwner) != 0 ? effect->mOwner.mCharacter : 0;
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
    Character *owner = IsCharacterHandleValid(&effect->mOwner) != 0 ? effect->mOwner.mCharacter : 0;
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
            if (shadows->mUnk_98[i] == 0) {
                shadows->mUnk_98[i] = 1;
                shadows->mUnk_94[i].mHidden = 0;
                SetShadowSize(&shadows->mUnk_94[i], size);
                SetShadowAlphaRate(&shadows->mUnk_94[i], 0x20);
                shadow = &shadows->mUnk_94[i];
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
