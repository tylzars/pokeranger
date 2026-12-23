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
    HitAreaView *area;
    s32 extent;
    s32 holeExtent;
    s32 scale;
    if (effect->mUnk_302 != 0) {
        Vec3 pos = *effect->vfunc_08();
        area = GetEffectHitArea(effect);
        if (area != NULL) {
            area->mKindBits = effect->mHitKindBits;
            area->mTargetMask = effect->mUnk_302;
            pos.x += effect->mUnk_308;
            pos.z += effect->mUnk_30a;
            area->mPos.x = pos.x;
            area->mPos.y = pos.y;
            area->mPos.z = pos.z;
            holeExtent = effect->mUnk_2cc >> 4;
            extent = holeExtent;
            if (effect->mUnk_30c != 0x1000) {
                extent = MUL_FIXED12_ROUNDED(extent, effect->mUnk_30c);
            }
            scale = effect->mUnk_2e8;
            if (scale != 0x1000) {
                extent = MUL_FIXED12_ROUNDED(extent, scale);
            }
            if (effect->mUnk_310 != 0x1000) {
                holeExtent = MUL_FIXED12_ROUNDED(holeExtent, effect->mUnk_310);
            }
            if (scale != 0x1000) {
                holeExtent = MUL_FIXED12_ROUNDED(holeExtent, scale);
            }
            area->mExtent = extent;
            area->mHoleExtent = holeExtent;
            area->mScaledExtent = MUL_FIXED12_ROUNDED(area->mScale, area->mExtent);
            area->mScaledHoleExtent = MUL_FIXED12_ROUNDED(area->mScale, area->mHoleExtent);
            s32 *velocity = &effect->mUnk_2c0.x;
            area->mVelocity.x = velocity[0];
            area->mVelocity.y = velocity[1];
            area->mVelocity.z = velocity[2];
            area->mEffect = effect;
        }
    }
}

void AdvanceActiveEffect(EffectControl *effect) {
    switch (effect->mUnk_339_0) {
        case EFFECT_STATE_FREE:
            return;
        case EFFECT_STATE_ACTIVE:
            AdvanceEffectMotion(effect);
            UpdateEffectHitArea(effect);
            effect->mUnk_334++;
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
        effect->mUnk_339_3 = EFFECT_FINISH_REQUESTED;
    }
}

void AdvanceEffectStraight(EffectControl *effect) {
    Vec3 pos = *effect->vfunc_08();
    pos.x += effect->mUnk_2c0.x;
    pos.y += effect->mUnk_2c0.y;
    pos.z += effect->mUnk_2c0.z;
    SetBillboardPosition(effect, &pos);
}

void AdvanceEffectArcPos(EffectControl *effect, s32 isUp) {
    Vec3 pos = *effect->vfunc_08();
    pos.x += effect->mUnk_2c0.x >> 1;
    pos.z += effect->mUnk_2c0.z >> 1;
    if (isUp != 0) {
        pos.y += effect->mUnk_340;
    } else {
        pos.y -= effect->mUnk_340;
    }
    SetBillboardPosition(effect, &pos);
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
    Vec3 pos = *effect->vfunc_08();
    pos.x += effect->mUnk_2c0.x;
    pos.y += effect->mUnk_2c0.y;
    pos.z += effect->mUnk_2c0.z;
    SetBillboardPosition(effect, &pos);
    if (effect->mUnk_2b8 == effect->mUnk_2ba) {
        effect->mUnk_2c0.x = effect->mUnk_340;
        effect->mUnk_2c0.y = effect->mUnk_344;
        effect->mUnk_2c0.z = effect->mUnk_348;
    } else if (effect->mUnk_2b8 > effect->mUnk_2ba) {
        effect->mUnk_340 = -effect->mUnk_2c0.x;
        effect->mUnk_344 = -effect->mUnk_2c0.y;
        effect->mUnk_348 = -effect->mUnk_2c0.z;
        effect->mUnk_2c0.x -= FX_DivS32(effect->mUnk_2c0.x, effect->mUnk_2b8 - effect->mUnk_2ba);
        effect->mUnk_2c0.y -= FX_DivS32(effect->mUnk_2c0.y, effect->mUnk_2b8 - effect->mUnk_2ba);
        effect->mUnk_2c0.z -= FX_DivS32(effect->mUnk_2c0.z, effect->mUnk_2b8 - effect->mUnk_2ba);
    } else {
        effect->mUnk_2c0.x += effect->mUnk_340;
        effect->mUnk_2c0.y += effect->mUnk_344;
        effect->mUnk_2c0.z += effect->mUnk_348;
    }
}

void AdvanceEffectWave(EffectControl *effect) {
    s32 wave;
    s32 offsetY;
    s32 phase;
    if (effect->mUnk_2b6 != 0x127) {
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
        effect->mUnk_339_3 = EFFECT_FINISH_REQUESTED;
    }
}

void AdvanceEffectSlowing(EffectControl *effect) {
    AdvanceEffectStraight(effect);
    effect->mUnk_2c0.x -= FX_DivS32(effect->mUnk_2c0.x, effect->mUnk_340);
    effect->mUnk_2c0.y -= FX_DivS32(effect->mUnk_2c0.y, effect->mUnk_340);
    effect->mUnk_2c0.z -= FX_DivS32(effect->mUnk_2c0.z, effect->mUnk_340);
    if ((u32) effect->mUnk_340 > 1) {
        effect->mUnk_340--;
    }
}

void AddEffectAnimOffset(EffectControl *effect, Pokemon *owner, Vec3 *pos) {
    if (effect->mUnk_33b_7 == 0) {
        return;
    }
    pos->x += (effect->mAnim.mOffsetX >> 8) << 9;
    pos->y += (effect->mAnim.mOffsetY >> 8) << 9;
    if (owner != NULL) {
        pos->y -= (owner->mAnim.mOffsetY >> 8) << 9;
    }
}

void AdvanceEffectFollowOwner(EffectControl *effect) {
    Pokemon *owner = (Pokemon *) (IsCharacterHandleValid(&effect->mUnk_34c) != 0 ? effect->mUnk_34c : 0);
    if (owner != NULL) {
        Vec3 pos = *owner->vfunc_08();
        pos.x += effect->mUnk_2d8.x;
        pos.y += effect->mUnk_2d8.y;
        pos.z += effect->mUnk_2d8.z;
        AddEffectAnimOffset(effect, owner, &pos);
        SetBillboardPosition(effect, &pos);
        SetEffectAnimByOwnerAnim(effect, owner->mAnim.mAnimIndex, owner->mFacingMode);
    }
}

void AdvanceEffectFollowOwnerXz(EffectControl *effect) {
    Pokemon *owner = (Pokemon *) (IsCharacterHandleValid(&effect->mUnk_34c) != 0 ? effect->mUnk_34c : 0);
    if (owner != NULL) {
        Vec3 pos = *effect->vfunc_08();
        Vec3 target = *owner->vfunc_08();
        target.x += effect->mUnk_2d8.x;
        target.y = pos.y;
        target.z += effect->mUnk_2d8.z;
        AddEffectAnimOffset(effect, NULL, &target);
        SetBillboardPosition(effect, &target);
        SetEffectAnimByOwnerAnim(effect, owner->mAnim.mAnimIndex, owner->mFacingMode);
    }
}

void AdvanceEffectMotion(EffectControl *effect) {
    u32 i;
    s32 size;
    Unk020f4730 *shadows;
    Shadow *shadow;
    AdvanceEffectSteering(effect);
    if (effect->mUnk_33a_7 != 0 && gShadowMgr != NULL) {
        Vec3 pos = *effect->vfunc_08();
        size = effect->mUnk_2cc >> 4;
        if (effect->mUnk_2e8 != 0x1000) {
            size = MUL_FIXED12_ROUNDED(size, effect->mUnk_2e8);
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
    switch (effect->mUnk_337_4) {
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
