#include "main/code_0206a944.h"
#include "main/code_020697bc.h"
#include "types.h"
#include "main/code_02064440.h"
#include "main/code_02064824.h"
#include "main/code_0200710c.h"
#include "main/code_02007048.h"
#include "main/code_02007010.h"
#include "main/code_02006fb8.h"
#include "main/code_020021e8.h"
#include "main/code_020b11c4.h"
#include "main/code_0206d444.h"
#include "main/code_0206e29c.h"
#include "main/code_0206f9cc.h"
#include "main/code_0206e34c.h"
#include "main/code_0206bfb4.h"
#include "main/code_0206f0d0.h"
#include "main/code_02003260.h"
#include "main/code_0206b158.h"
#include "main/code_02047210.h"

#pragma thumb off

// Makes a live effect from an emitter and the effect tables; NULL if none is free or the file fails.
EffectControl *SpawnEmitterEffect(EffectMgr *manager, EffectEmitter *emitter) {
    EffectReqCsvRow *request;
    ObjDescEntry *data;
    EffectCsvRow *row;
    EffectControl *effect;
    u32 endKind;
    u32 life;

    effect = manager->mFreeList;
    if (effect != NULL) {
        request = GetEffectReqCsvRow(gEffectCsvTables, emitter->mEffectId);
        data =
            FindOrLoadEffectFile(manager->mFileCache.mCache, BuildEffectReqFilePath(gEffectCsvTables, request)->mText);
        if (data != NULL) {
            row = GetEffectCsvRow(gEffectCsvTables, emitter->mEffectId);
            StartDivide(row->mHitExtentPercent << 12, 100);
            if (emitter->mEffectId == 0x12a || emitter->mEffectId == 300) {
                GetBillboardTexture(*effect)->mFlags |= TEXTURE_VRAM_LARGE_PALETTE;
            }
            SetBillboardData(effect, data);
            ResetBillboardAnim(effect);
            effect->mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
            SetBillboardPosition(*effect, emitter->mPos);
            effect->mTintColor = 0x7fff;
            effect->mAngle = 0;
            effect->mEffectId = emitter->mEffectId;
            // A lifetime given by the emitter wins over the table's.
            life = emitter->mLifeFrameCount;
            if (life != 0xffff) {
                effect->mLifeTimer = life;
                effect->mHalfLifeFrameCount = life >> 1;
            } else {
                life = row->mLifeFrameCount;
                effect->mLifeTimer = life;
                effect->mHalfLifeFrameCount = life >> 1;
            }
            effect->mSpinAngle = 0;
            effect->mSpinSpeed = row->mSpinSpeed;
            effect->mVelocity.x = emitter->mVelocity.x;
            effect->mVelocity.y = emitter->mVelocity.y;
            effect->mVelocity.z = emitter->mVelocity.z;
            effect->mOffset.x = emitter->mOffset.x;
            effect->mOffset.y = emitter->mOffset.y;
            effect->mOffset.z = emitter->mOffset.z;
            effect->mHitExtentScale = GetDivideQuotient();
            StartDivide(row->mHitHoleExtentPercent << 12, 100);
            effect->mFadeAlpha = row->mStartAlpha;
            effect->mEndAlpha = row->mEndAlpha;
            effect->mFadeDelayTimer = row->mFadeDelayFrameCount;
            effect->mFadeTimer = row->mFadeFrameCount;
            effect->mAlphaMax = emitter->mAlphaMax;
            if (effect->mFadeAlpha > effect->mAlphaMax) {
                SetEffectBaseAlpha(effect, effect->mAlphaMax);
            } else {
                SetEffectBaseAlpha(effect, effect->mFadeAlpha);
            }
            effect->mAnimId = 0;
            SetAnim(&effect->mAnim, effect->mData, effect->mAnimId);
            effect->mHitHoleExtentScale = GetDivideQuotient();
            StartDivide(row->mStartSizePercent << 16, 100);
            effect->mColorAnimId = row->mColorAnimId;
            effect->mStopAnimAtEnd = row->mStopAnimAtEnd;
            if (effect->mColorAnimId == 0) {
                effect->mColorAnim = NULL;
            } else {
                effect->mColorAnim = StartEffectColorAnim(gEffectColorAnimPool, row->mColorAnimId - 1);
            }
            effect->mEmitCount = request->mEmitCount;
            effect->mHitKindBits = request->mHitTypeBits;
            effect->mTrailEffectId = request->mTrailEffectId;
            effect->mEndEffectId = request->mEndEffectId;
            effect->mEndHitEffectId = request->mEndHitEffectId;
            effect->mStartSize = GetDivideQuotient();
            StartDivide(row->mEndSizePercent << 16, 100);
            effect->mResizeTimer = row->mResizeFrameCount;
            effect->mEffectScaleX = emitter->mScaleX;
            effect->mEffectScaleY = emitter->mScaleY;
            effect->mEffectScaleZ = emitter->mScaleZ;
            effect->mSizeZ = effect->mStartSize;
            effect->mSizeY = effect->mSizeZ;
            effect->mSizeX = effect->mSizeY;
            RefreshEffectScale(effect);
            ClearEffectSteering(effect);
            effect->mPlayRate = emitter->mPlayRate;
            effect->mPlayRateSum = 0;
            effect->mPlayingSoundSerial = emitter->mPlayingSoundId;
            emitter->mPlayingSoundId = 0;
            effect->mEndSoundId = emitter->mEndSoundId;
            emitter->mEndSoundId = 0xffff;
            effect->mAliveFrames = 0;
            effect->mDepthLayer = row->mDepthLayer;
            effect->mUnk_337_0 = request->mUnk_00_11;
            effect->mMoveKind = request->mMoveKind;
            effect->mEmitPattern = request->mEmitPattern;
            effect->mHitOffsetX = request->mHitOffsetX << 9;
            effect->mHitOffsetZ = -(request->mHitOffsetZ << 9);
            effect->mState = EFFECT_STATE_ACTIVE;
            effect->mFinishRequested = 0;
            effect->mResizeKind = row->mResizeKind;
            effect->mEndSize = GetDivideQuotient();
            // The emitter may also override what happens when the effect ends.
            endKind = emitter->mEndKind;
            if (endKind != 6) {
                effect->mEndKind = (u8) endKind;
            } else {
                endKind = row->mEndKind;
                effect->mEndKind = (u8) endKind;
            }
            effect->mSpinKind = row->mSpinKind;
            effect->mVariant = row->mBeamWidthKind;
            if ((row->mOptionBits & EFFECT_OPTION_SHADOW) != 0) {
                effect->mUseShadow = TRUE;
            } else {
                effect->mUseShadow = FALSE;
            }
            if ((row->mOptionBits & EFFECT_OPTION_HIT_AREA_FOLLOWS_ANIM) != 0) {
                effect->mHitAreaFollowsAnim = TRUE;
            } else {
                effect->mHitAreaFollowsAnim = FALSE;
            }
            if ((row->mOptionBits & EFFECT_OPTION_ANIM_OFFSET) != 0) {
                effect->mUseAnimOffset = TRUE;
            } else {
                effect->mUseAnimOffset = FALSE;
            }
            if ((row->mOptionBits & EFFECT_OPTION_END_EFFECTS_SCALED) != 0) {
                effect->mEndEffectsScaled = TRUE;
            } else {
                effect->mEndEffectsScaled = FALSE;
            }
            effect->mHitAreaDisabled = emitter->mHitAreaDisabled;
            effect->mCullPending = FALSE;
            if (emitter->mCullDisabled != 0 || row->mCullDisabled != 0) {
                effect->mCullDisabled = TRUE;
            } else {
                effect->mCullDisabled = FALSE;
            }
            effect->mHitBonus = emitter->mHitBonus;
            effect->mUseSoundQueue = emitter->mUseSoundQueue;
            effect->mKeptOnHit = emitter->mKeptOnHit;
            RemoveEffectFromList(effect, &manager->mFreeList);
            AddEffectToList(effect, &manager->mActiveList);
            manager->mFreeCount--;
            effect->mMgr = manager;
            CharacterHandle ownerRef = emitter->mOwner;
            effect->mOwner.mCharacter = ownerRef.mCharacter;
            effect->mOwner.mSerial = ownerRef.mSerial;
            if (emitter != NULL) {
                effect->mSerial = emitter->mSerial;
            } else {
                effect->mSerial = 0;
            }
            InitEffectMotion(effect);
            AddEffectHitArea(manager, emitter, effect);
            if (emitter->mUseAngle != 0) {
                SetEffectAnimByHeading(effect, emitter->mAngle);
            } else if (IsCharacterHandleValid(&emitter->mOwner) != FALSE) {
                Character *character = emitter->mOwner.GetCharacter();
                SetEffectAnimByOwnerAnim(effect, character->mAnim.mAnimIndex, character->mFacingMode);
            }
            if (emitter->mHidden != 0) {
                effect->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
            }
            return effect;
        }
    }
    // The effect was not made, so its sound must not keep playing.
    if (emitter->mPlayingSoundId != 0) {
        StopEffectSound(gEffectSoundQueue, emitter->mPlayingSoundId, 0);
        emitter->mPlayingSoundId = 0;
    }
    return NULL;
}
