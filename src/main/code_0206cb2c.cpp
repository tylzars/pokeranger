#include "main/code_0206a944.h"
#include "main/code_0206cb2c.h"
#include "main/code_02003260.h"
#include "main/code_02048acc.h"
#include "main/code_0206e6c0.h"
#include "main/code_0206e29c.h"
#include "main/code_0206fa4c.h"
#include "main/code_020020d4.h"
#include "main/code_020346f0.h"
#include "main/code_020b2bb8.h"
#include "main/code_0206a390.h"
#include "main/code_02065244.h"
#include "main/code_0206d444.h"
#include "fixed_vector_math.h"

#pragma thumb off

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
        case 0:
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
        case 0:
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
                    SetHitAreaEnabled(effect->mMgr->mHitAreas, effect->mHitAreaSerial, 0);
                }
            } else if (effect->mHitAreaDisabled == 0) {
                if (effect->mMgr->mHitAreas != NULL) {
                    SetHitAreaEnabled(effect->mMgr->mHitAreas, effect->mHitAreaSerial, 1);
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
            owner = IsCharacterHandleValid(&effect->mOwner) != 0 ? effect->mOwner.mCharacter : 0;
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
    owner = IsCharacterHandleValid(&effect->mOwner) != 0 ? effect->mOwner.mCharacter : 0;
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
        if (AdvanceEffectColorAnim(effect->mColorAnim) == 0) {
            effect->mColorAnim = NULL;
        }
    }
    s32 animEnding = IsAnimEnding(&effect->mAnim, effect->mData);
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
    if (IsPointInMapView(view, effect->GetPosition()) != 0) {
        return TRUE;
    }
    effect->mCullPending = TRUE;
    return FALSE;
}
