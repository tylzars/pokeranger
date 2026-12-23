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

Unk020655e0B *SpawnEmitterEffect(Unk0206a944 *manager, Unk0206a318B *emitter) {
    Unk0206a944B *request;
    Unk02007048B *chars;
    Unk0206a944C *row;
    Unk020655e0B *effect;
    u32 endKind;
    u32 life;

    effect = manager->mFreeList;
    if (effect != NULL) {
        request = (Unk0206a944B *) GetEffectReqCsvRow(gEffectCsvTables, emitter->mUnk_00);
        chars = FindOrLoadEffectFile(
            manager->mFileCache,
            BuildEffectReqFilePath((EffectPathView *) gEffectCsvTables, (const char *) request)->mText);
        if (chars != NULL) {
            row = (Unk0206a944C *) GetEffectCsvRow(gEffectCsvTables, emitter->mUnk_00);
            StartDivide(row->mHitExtentPercent << 12, 100);
            if (emitter->mUnk_00 == 0x12a || emitter->mUnk_00 == 300) {
                GetBillboardTexture((Billboard *) effect)->mFlags |= 0x20;
            }
            SetBillboardData((Billboard *) effect, chars);
            ResetBillboardAnim((Billboard *) effect);
            effect->mUnk_84 &= ~1;
            SetBillboardPosition(effect, &emitter->mUnk_04);
            effect->mUnk_332 = 0x7fff;
            effect->mUnk_80 = 0;
            effect->mUnk_2b6 = emitter->mUnk_00;
            life = emitter->mUnk_2a;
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
            effect->mUnk_2c0 = emitter->mUnk_1c.x;
            effect->mUnk_2c4 = emitter->mUnk_1c.y;
            effect->mUnk_2c8 = emitter->mUnk_1c.z;
            effect->mUnk_2d8.x = emitter->mUnk_10.x;
            effect->mUnk_2d8.y = emitter->mUnk_10.y;
            effect->mUnk_2d8.z = emitter->mUnk_10.z;
            effect->mUnk_30c = GetDivideQuotient();
            StartDivide(row->mHitHoleExtentPercent << 12, 100);
            effect->mUnk_2f0_0 = row->mStartAlpha;
            effect->mUnk_2f2_0 = row->mEndAlpha;
            effect->mUnk_2f0_5 = row->mFadeDelayFrameCount;
            effect->mUnk_2f2_5 = row->mFadeFrameCount;
            effect->mUnk_2f4_0 = emitter->mUnk_3e_0;
            if (effect->mUnk_2f0_0 > effect->mUnk_2f4_0) {
                func_020669d0((EffectBase *) effect, effect->mUnk_2f4_0);
            } else {
                func_020669d0((EffectBase *) effect, effect->mUnk_2f0_0);
            }
            effect->mUnk_2f6_0 = 0;
            func_020021e8(&effect->mUnk_2a0, effect->mUnk_30, effect->mUnk_2f6_0);
            effect->mUnk_310 = GetDivideQuotient();
            StartDivide(row->mStartSizePercent << 16, 100);
            effect->mUnk_2f6_4 = row->mColorAnimId;
            effect->mUnk_338_4 = row->mUnk_0c_31;
            if (effect->mUnk_2f6_4 == 0) {
                effect->mUnk_358 = NULL;
            } else {
                effect->mUnk_358 = StartEffectColorAnim(gEffectColorAnimPool, row->mColorAnimId - 1);
            }
            effect->mUnk_2f6_10 = request->mUnk_2d;
            effect->mUnk_2f8 = request->mUnk_04;
            effect->mUnk_2fc = request->mTrailEffectId;
            effect->mUnk_2fe = request->mEndEffectId;
            effect->mUnk_300 = request->mEndHitEffectId;
            effect->mUnk_314 = GetDivideQuotient();
            StartDivide(row->mEndSizePercent << 16, 100);
            effect->mUnk_2f4_5 = row->mResizeFrameCount;
            effect->mUnk_2e8 = emitter->mUnk_34;
            effect->mUnk_2ea = emitter->mUnk_36;
            effect->mUnk_2ec = emitter->mUnk_38;
            effect->mUnk_2d4 = effect->mUnk_314;
            effect->mUnk_2d0 = effect->mUnk_2d4;
            effect->mUnk_2cc = effect->mUnk_2d0;
            RefreshEffectScale(effect);
            ClearEffectSteering(effect);
            effect->mUnk_328 = emitter->mUnk_42;
            effect->mUnk_32a = 0;
            effect->mUnk_32c = emitter->mUnk_48;
            emitter->mUnk_48 = 0;
            effect->mUnk_330 = emitter->mUnk_44;
            emitter->mUnk_44 = 0xffff;
            effect->mUnk_334 = 0;
            effect->mUnk_336 = row->mDepthLayer;
            effect->mUnk_337_0 = request->mUnk_00_11;
            effect->mUnk_337_4 = request->mMoveKind;
            effect->mUnk_338_0 = request->mEmitPattern;
            effect->mUnk_308 = request->mHitOffsetX << 9;
            effect->mUnk_30a = -(request->mHitOffsetZ << 9);
            effect->mUnk_339_0 = 1;
            effect->mUnk_339_3 = 0;
            effect->mUnk_33a_0 = row->mResizeKind;
            effect->mUnk_2e4 = GetDivideQuotient();
            endKind = emitter->mUnk_3d_4;
            if (endKind != 6) {
                effect->mUnk_33a_3 = (u8) endKind;
            } else {
                endKind = row->mEndKind;
                effect->mUnk_33a_3 = (u8) endKind;
            }
            effect->mUnk_33b_0 = row->mSpinKind;
            effect->mUnk_33c = row->mUnk_13_4;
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
            effect->mUnk_33b_3 = emitter->mUnk_3e_6;
            effect->mUnk_33b_5 = FALSE;
            if (emitter->mUnk_3e_7 != 0 || row->mCullDisabled != 0) {
                effect->mUnk_33b_6 = TRUE;
            } else {
                effect->mUnk_33b_6 = FALSE;
            }
            effect->mUnk_33f_0 = emitter->mUnk_41_0;
            effect->mUnk_33f_7 = emitter->mUnk_41_7;
            effect->mUnk_33e = emitter->mUnk_40;
            RemoveEffectFromList(effect, &manager->mFreeList);
            AddEffectToList(effect, &manager->mActiveList);
            manager->mFreeCount--;
            effect->mUnk_364 = (Unk020655e0D *) manager;
            Unk02003260G ownerRef = emitter->mUnk_50;
            effect->mUnk_34c = (s32) ownerRef.mUnk_00;
            effect->mUnk_350 = ownerRef.mUnk_04;
            if (emitter != NULL) {
                effect->mUnk_354 = emitter->mUnk_4c;
            } else {
                effect->mUnk_354 = 0;
            }
            func_0206c508(effect);
            AddEffectHitArea(manager, emitter, effect);
            if (emitter->mUnk_3d_7 != 0) {
                func_0206c440(effect, emitter->mUnk_30);
            } else if (IsCharacterHandleValid(&emitter->mUnk_50) != 0) {
                Unk02003260A *character = IsCharacterHandleValid(&emitter->mUnk_50) != 0 ? emitter->mUnk_50.mUnk_00 : 0;
                func_0206c2fc(effect, character->mUnk_2a8[1], character->mUnk_404);
            }
            if (emitter->mUnk_3e_5 != 0) {
                effect->mUnk_84 |= 1;
            }
            return effect;
        }
    }
    if (emitter->mUnk_48 != 0) {
        StopEffectSound(gEffectSoundQueue, emitter->mUnk_48, 0);
        emitter->mUnk_48 = 0;
    }
    return NULL;
}
