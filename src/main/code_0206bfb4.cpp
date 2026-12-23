#include "main/code_0206a944.h"
#include "main/code_0206bfb4.h"
#include "main/code_02048acc.h"
#include "main/code_0206f520.h"
#include "main/code_0206fa00.h"
#include "fixed_vector_math.h"
#include "main/code_020655e0.h"
#include "main/code_02066774.h"
#include "main/code_02066e28.h"
#include "main/code_02069c40.h"
#include "main/code_0206e29c.h"
#include "main/code_02006fc8.h"
#include "main/code_020071b0.h"
#include "main/code_02069c98.h"
#include "main/code_0206cb2c.h"
#include "main/code_0206d4e8.h"
#include "main/code_020698d4.h"
#include "main/code_020b2bd4.h"

#pragma thumb off

inline Unk02048accH::Unk02048accH() {
    mSeed = 7;
    mValue = 7;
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

enum Unk0206c838A { Unk0206c838A_0 };

void DrawEffect(EffectControl *effect, s32 tint) {
    CharacterHandle ownerRef;
    CharacterHandle *ownerRefPtr;
    Unk02003260A *owner;
    s32 alpha;
    s32 depth;
    s32 ownerNumber;
    u16 color;
    s32 green;
    s32 red;
    s32 blue;
    Unk0206c838A greenProduct;
    if (effect->mUnk_339_0 == EFFECT_STATE_FREE) {
        return;
    }
    if (IsEffectInViewOrCull(effect) == 0) {
        return;
    }
    alpha = GetEffectBaseAlpha(effect);
    if (alpha == 0) {
        return;
    }
    ownerRefPtr = &ownerRef;
    ownerRef.mCharacter = (Unk02003260A *) effect->mUnk_34c;
    ownerRef.mSerial = effect->mUnk_350;
    owner = IsCharacterHandleValid(ownerRefPtr) != 0 ? ownerRefPtr->mCharacter : 0;
    if (owner != 0) {
        if ((u32) (owner->GetCharacterKind() - 3) <= 1) {
            ownerNumber = owner->GetCharacterId();
            if (ownerNumber == 30 || ownerNumber == 31 || ownerNumber == 178) {
                if (effect->mUnk_2b6 == 101 && (owner->mUnk_8c & 0x200) != 0) {
                    return;
                }
            }
            if (ownerNumber == 58) {
                if (effect->mUnk_2b6 == 100 && (owner->mUnk_8c & 0x200) != 0) {
                    return;
                }
            }
            if (ownerNumber == 59) {
                if (effect->mUnk_2b6 == 0x176 && (owner->mUnk_8c & 0x200) != 0) {
                    return;
                }
            }
            if (ownerNumber == 124) {
                if (effect->mUnk_2b6 == 0x13f && (owner->mUnk_8c & 0x200) != 0) {
                    return;
                }
            }
            if (ownerNumber == 125) {
                if (effect->mUnk_2b6 == 0x179 && (owner->mUnk_8c & 0x200) != 0) {
                    return;
                }
            }
        }
    }
    if (effect->mUnk_336 != 1) {
        depth = GetLayerSortDepth(effect->mUnk_336);
    } else {
        depth = effect->vfunc_08()->z;
    }
    color = effect->mUnk_332;
    StartDivide((tint & 31) * (color & 31), 31);
    greenProduct = (Unk0206c838A) (((tint & 0x3e0) >> 5) * ((color & 0x3e0) >> 5));
    red = GetDivideQuotient();
    StartDivide((s32) greenProduct, 31);
    blue = ((tint & 0x7c00) >> 10) * ((color & 0x7c00) >> 10);
    green = GetDivideQuotient();
    blue = FX_DivS32(blue, 31);
    SetBillboardColor(effect, (u16) (red | (green << 5) | (blue << 10)));
    SetZSortPolygonAttr(effect, 0, 0, 3, 0, (u8) alpha, 0);
    DrawOrAddZSort(effect, depth, 3);
}

void AdvanceEffectAtPlayRate(EffectControl *effect) {
    s16 *playRateSum;
    if (effect->mUnk_339_0 == EFFECT_STATE_FREE) {
        return;
    }
    effect->mPlayRateSum = effect->mPlayRateSum + effect->mUnk_328;
    playRateSum = &effect->mPlayRateSum;
    while (effect->mPlayRateSum >= 0x1000) {
        AdvanceEffectAnimAndEnd(effect);
        AdvanceEffectBase(effect);
        *playRateSum = *playRateSum - 0x1000;
    }
}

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
    effect->mUnk_340 = RandomBelow(effect->mUnk_364->mRandom, 0x100) + 0x200;
    effect->mUnk_344 = RandomBelow(effect->mUnk_364->mRandom, 0xd6) + 0x8e;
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
    switch (effect->mUnk_337_4) {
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
        if ((u32) (GetHeadingQuadrant(heading) - 2) <= 1) {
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

void SetEffectAnimByOwnerAnim(EffectControl *effect, s32 ownerAnimIndex, s32 directionMode) {
    s32 animId = 0;
    if (effect->mVariant == 1) {
        switch (directionMode) {
            case 0:
            case 1:
            case 2:
            case 3:
                break;
            case 4:
                if (ownerAnimIndex > 1) {
                    animId = 1;
                }
                break;
            case 5:
                break;
        }
        effect->mAnimId = (u8) animId;
        SetAnim(&effect->mAnim, effect->mData, effect->mAnimId);
    } else if (effect->mVariant == 2) {
        switch (directionMode) {
            case 0:
                break;
            case 1:
                animId = ownerAnimIndex >> 1;
                break;
            case 2:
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
            case 3:
                animId = ownerAnimIndex;
                break;
            case 4:
                animId = ownerAnimIndex;
                break;
            case 5:
                if (ownerAnimIndex != 0) {
                    animId = 3;
                }
                break;
        }
        effect->mAnimId = (u8) animId;
        SetAnim(&effect->mAnim, effect->mData, effect->mAnimId);
    }
}

void ConstructEffectEmitter(Unk0206e77c *emitter) {
    emitter->mOwner = 0;
}

Unk020519ccH::Unk020519ccH(s32 effectCount, s32 emitterCount, s32 fileCacheSize, HitAreaPool *hitAreas)
    : mHitAreas(hitAreas), mUnk_0008(0), mActiveList(0), mLastActive(0), mFindMatchIndex(0), mEffectCount(effectCount),
      mEmitterCount(emitterCount), mSpawnRequestCount(0), mFreeCount(mEffectCount), mFileCache(fileCacheSize) {
    u32 i;
    u32 j;
    for (i = 0; i < mEffectCount; i++) {
        new EffectControl(this);
    }
    mEmitters = (Unk0206e77c *) __cxa_vec_new(mEmitterCount, 0x60, 0, (void (*)(void *)) ConstructEffectEmitter, 0);
    for (j = 0; j < mEmitterCount; j++) {
        u32 byteOffset = j * 96;
        ((Unk0206e77c *) ((u8 *) mEmitters + byteOffset))->mEffectId = 0;
    }
    if (gMapMgr != 0) {
        mRandom = &gMapMgr->mUnk_04;
    } else {
        mRandom = new Unk02048accH();
    }
    data_020f46b8.mUnk_00 = 0;
}

Unk020519ccH::~Unk020519ccH() {
    EffectControl *effect;
    EffectControl *next;
    if (gMapMgr == 0) {
        ::operator delete(mRandom);
    }
    RemoveAllPolygonEffects(gPolygonEffectMgr);
    FreeBlock(mEmitters);
    for (effect = mActiveList; effect != 0; effect = next) {
        next = effect->mUnk_360;
        delete effect;
    }
    for (effect = mUnk_0008; effect != 0; effect = next) {
        next = effect->mUnk_360;
        delete effect;
    }
}

void UpdateEffectMgr(Unk020519ccH *mgr) {
    EffectControl *effect;
    EffectControl *nextEffect;
    if (gEffectSequencePool != 0) {
        AdvanceEffectSequences(gEffectSequencePool, mgr);
    }
    if (gPolygonEffectMgr != 0) {
        UpdatePolygonEffects(gPolygonEffectMgr);
    }
    AdvanceEffectEmitters(mgr);
    for (effect = mgr->mActiveList; effect != 0; effect = nextEffect) {
        nextEffect = effect->mUnk_360;
        AdvanceActiveEffect(effect);
        if (effect->mUnk_339_0 == EFFECT_STATE_ENDED) {
            effect->mUnk_339_0 = EFFECT_STATE_FREE;
            RemoveEffectFromList(effect, &mgr->mActiveList);
            AddEffectToList(effect, &mgr->mUnk_0008);
            mgr->mFreeCount++;
        }
    }
    AdvanceEffectSoundQueue(gEffectSoundQueue);
    mgr->mSpawnRequestCount = 0;
}

void AdvanceAllEffectsAtPlayRate(Unk020519ccH *mgr) {
    EffectControl *effect;
    EffectControl *lastEffect = 0;
    for (effect = mgr->mActiveList; effect != 0; effect = effect->mUnk_360) {
        AdvanceEffectAtPlayRate(effect);
        lastEffect = effect;
    }
    mgr->mLastActive = lastEffect;
}

void DrawAllEffects(Unk020519ccH *mgr, s32 tint) {
    EffectControl *effect;
    for (effect = mgr->mLastActive; effect != 0; effect = effect->mUnk_35c) {
        DrawEffect(effect, tint);
    }
    if (gPolygonEffectMgr != 0) {
        AddPolygonEffectsToZSort(gPolygonEffectMgr);
    }
}

void DrawParticleEffects(Unk020519ccH *mgr, s32 tint) {
    DrawParticlePolygonEffects(gPolygonEffectMgr);
}

Unk020f46b8 data_020f46b8;
