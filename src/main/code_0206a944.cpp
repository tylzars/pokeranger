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

EffectControl *SpawnEmitterEffect(Unk0206a944 *manager, EffectEmitter *emitter) {
    EffectReqCsvRow *request;
    ObjDescEntry *data;
    EffectCsvRow *row;
    EffectControl *effect;
    u32 endKind;
    u32 life;

    effect = manager->mFreeList;
    if (effect != NULL) {
        request = GetEffectReqCsvRow(gEffectCsvTables, emitter->mEffectId);
        data = FindOrLoadEffectFile(manager->mFileCache, BuildEffectReqFilePath(gEffectCsvTables, request)->mText);
        if (data != NULL) {
            row = GetEffectCsvRow(gEffectCsvTables, emitter->mEffectId);
            StartDivide(row->mHitExtentPercent << 12, 100);
            if (emitter->mEffectId == 0x12a || emitter->mEffectId == 300) {
                GetBillboardTexture(effect)->mFlags |= 0x20;
            }
            SetBillboardData(effect, data);
            ResetBillboardAnim(effect);
            effect->mDrawFlags &= ~1;
            SetBillboardPosition(effect, &emitter->mPos);
            effect->mUnk_332 = 0x7fff;
            effect->mAngle = 0;
            effect->mUnk_2b6 = emitter->mEffectId;
            life = emitter->mLifeFrameCount;
            if (life != 0xffff) {
                effect->mUnk_2b8 = life;
                effect->mUnk_2ba = life >> 1;
            } else {
                life = row->mLifeFrameCount;
                effect->mUnk_2b8 = life;
                effect->mUnk_2ba = life >> 1;
            }
            effect->mUnk_2bc = 0;
            effect->mUnk_2ee = row->mSpinSpeed;
            effect->mUnk_2c0.x = emitter->mVelocity.x;
            effect->mUnk_2c0.y = emitter->mVelocity.y;
            effect->mUnk_2c0.z = emitter->mVelocity.z;
            effect->mUnk_2d8.x = emitter->mOffset.x;
            effect->mUnk_2d8.y = emitter->mOffset.y;
            effect->mUnk_2d8.z = emitter->mOffset.z;
            effect->mUnk_30c = GetDivideQuotient();
            StartDivide(row->mHitHoleExtentPercent << 12, 100);
            effect->mUnk_2f0_0 = row->mStartAlpha;
            effect->mUnk_2f2_0 = row->mEndAlpha;
            effect->mUnk_2f0_5 = row->mFadeDelayFrameCount;
            effect->mUnk_2f2_5 = row->mFadeFrameCount;
            effect->mUnk_2f4_0 = emitter->mAlphaMax;
            if (effect->mUnk_2f0_0 > effect->mUnk_2f4_0) {
                SetEffectBaseAlpha(effect, effect->mUnk_2f4_0);
            } else {
                SetEffectBaseAlpha(effect, effect->mUnk_2f0_0);
            }
            effect->mAnimId = 0;
            SetAnim(&effect->mAnim, effect->mData, effect->mAnimId);
            effect->mUnk_310 = GetDivideQuotient();
            StartDivide(row->mStartSizePercent << 16, 100);
            effect->mUnk_2f6_4 = row->mColorAnimId;
            effect->mStopAnimAtEnd = row->mUnk_0c_31;
            if (effect->mUnk_2f6_4 == 0) {
                effect->mUnk_358 = NULL;
            } else {
                effect->mUnk_358 = StartEffectColorAnim(gEffectColorAnimPool, row->mColorAnimId - 1);
            }
            effect->mEmitCount = request->mEmitCount;
            effect->mHitKindBits = request->mHitTypeBits;
            effect->mUnk_2fc = request->mTrailEffectId;
            effect->mUnk_2fe = request->mEndEffectId;
            effect->mUnk_300 = request->mEndHitEffectId;
            effect->mUnk_314 = GetDivideQuotient();
            StartDivide(row->mEndSizePercent << 16, 100);
            effect->mUnk_2f4_5 = row->mResizeFrameCount;
            effect->mUnk_2e8 = emitter->mScaleX;
            effect->mUnk_2ea = emitter->mScaleY;
            effect->mUnk_2ec = emitter->mScaleZ;
            effect->mUnk_2d4 = effect->mUnk_314;
            effect->mUnk_2d0 = effect->mUnk_2d4;
            effect->mUnk_2cc = effect->mUnk_2d0;
            RefreshEffectScale(effect);
            ClearEffectSteering(effect);
            effect->mUnk_328 = emitter->mPlayRate;
            effect->mPlayRateSum = 0;
            effect->mUnk_32c = emitter->mPlayingSoundId;
            emitter->mPlayingSoundId = 0;
            effect->mUnk_330 = emitter->mEndSoundId;
            emitter->mEndSoundId = 0xffff;
            effect->mUnk_334 = 0;
            effect->mUnk_336 = row->mDepthLayer;
            effect->mUnk_337_0 = request->mUnk_00_11;
            effect->mUnk_337_4 = request->mMoveKind;
            effect->mEmitPattern = request->mEmitPattern;
            effect->mUnk_308 = request->mHitOffsetX << 9;
            effect->mUnk_30a = -(request->mHitOffsetZ << 9);
            effect->mUnk_339_0 = EFFECT_STATE_ACTIVE;
            effect->mUnk_339_3 = 0;
            effect->mUnk_33a_0 = row->mResizeKind;
            effect->mUnk_2e4 = GetDivideQuotient();
            endKind = emitter->mEndKind;
            if (endKind != 6) {
                effect->mUnk_33a_3 = (u8) endKind;
            } else {
                endKind = row->mEndKind;
                effect->mUnk_33a_3 = (u8) endKind;
            }
            effect->mUnk_33b_0 = row->mSpinKind;
            effect->mVariant = row->mBeamWidthKind;
            if ((row->mOptionBits & 1) != 0) {
                effect->mUnk_33a_7 = TRUE;
            } else {
                effect->mUnk_33a_7 = FALSE;
            }
            if ((row->mOptionBits & 2) != 0) {
                effect->mUnk_33a_6 = TRUE;
            } else {
                effect->mUnk_33a_6 = FALSE;
            }
            if ((row->mOptionBits & 8) != 0) {
                effect->mUnk_33b_7 = TRUE;
            } else {
                effect->mUnk_33b_7 = FALSE;
            }
            if ((row->mOptionBits & 4) != 0) {
                effect->mUnk_33b_4 = TRUE;
            } else {
                effect->mUnk_33b_4 = FALSE;
            }
            effect->mUnk_33b_3 = emitter->mHitAreaDisabled;
            effect->mUnk_33b_5 = FALSE;
            if (emitter->mCullDisabled != 0 || row->mCullDisabled != 0) {
                effect->mUnk_33b_6 = TRUE;
            } else {
                effect->mUnk_33b_6 = FALSE;
            }
            effect->mHitBonus = emitter->mHitBonus;
            effect->mUseSoundQueue = emitter->mUseSoundQueue;
            effect->mKeptOnHit = emitter->mKeptOnHit;
            RemoveEffectFromList(effect, &manager->mFreeList);
            AddEffectToList(effect, &manager->mActiveList);
            manager->mFreeCount--;
            effect->mUnk_364 = manager;
            CharacterHandle ownerRef = emitter->mOwner;
            effect->mUnk_34c = (s32) ownerRef.mCharacter;
            effect->mUnk_350 = ownerRef.mSerial;
            if (emitter != NULL) {
                effect->mUnk_354 = emitter->mSerial;
            } else {
                effect->mUnk_354 = 0;
            }
            InitEffectMotion(effect);
            AddEffectHitArea(manager, emitter, effect);
            if (emitter->mUseAngle != 0) {
                SetEffectAnimByHeading(effect, emitter->mAngle);
            } else if (IsCharacterHandleValid(&emitter->mOwner) != 0) {
                Unk02003260A *character =
                    IsCharacterHandleValid(&emitter->mOwner) != 0 ? emitter->mOwner.mCharacter : 0;
                SetEffectAnimByOwnerAnim(effect, character->mUnk_2a8[1], character->mUnk_404);
            }
            if (emitter->mHidden != 0) {
                effect->mDrawFlags |= 1;
            }
            return effect;
        }
    }
    if (emitter->mPlayingSoundId != 0) {
        StopEffectSound(gEffectSoundQueue, emitter->mPlayingSoundId, 0);
        emitter->mPlayingSoundId = 0;
    }
    return NULL;
}
