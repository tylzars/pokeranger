#include "Effect/emitter_effect_spawn.h"
#include "Effect/effect_mgr.h"
#include "Map/map_base_and_mgr_parts.h"
#include "Effect/effect_sequence_mgr.h"
#include "Effect/effect_sound_queue_step.h"
#include "fixed_divide_and_square_root.h"
#include "Collision/hit_area_effect_bonus.h"
#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Effect/effect_emitter.h"
#include "Effect/active_effect_stop.h"
#include "Sprite/billboard_set_color.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Effect/emitter_emit_patterns.h"
#include "Effect/effect_control.h"
#include "Effect/effect_motion_advance.h"
#include "Effect/jagged_beam_create_and_stops.h"
#include "Math/random_below.h"
#include "Character/direction_anim_index.h"

#pragma thumb off

inline SeededRandomState::SeededRandomState() {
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
        if (kind == 3 || kind == 4) {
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

EffectEmitter::EffectEmitter() {
    mOwner.mCharacter = 0;
}

EffectMgr::EffectMgr(s32 effectCount, s32 emitterCount, s32 fileCacheSize, HitAreaPool *hitAreas)
    : mHitAreas(hitAreas), mFreeList(0), mActiveList(0), mLastActive(0), mFindMatchIndex(0), mEffectCount(effectCount),
      mEmitterCount(emitterCount), mSpawnRequestCount(0), mFreeCount(mEffectCount), mFileCache(fileCacheSize) {
    u32 i;
    u32 j;
    for (i = 0; i < mEffectCount; i++) {
        new EffectControl(this);
    }
    mEmitters = new EffectEmitter[mEmitterCount];
    for (j = 0; j < mEmitterCount; j++) {
        mEmitters[j].mEffectId = 0;
    }
    if (gMapMgr != NULL) {
        mRandom = &gMapMgr->mRandom;
    } else {
        mRandom = new SeededRandomState();
    }
    gEffectMgrState.mUnk_00 = 0;
}

EffectMgr::~EffectMgr() {
    EffectControl *effect;
    EffectControl *next;
    if (gMapMgr == 0) {
        ::operator delete(mRandom);
    }
    RemoveAllPolygonEffects(gPolygonEffectMgr);
    FreeBlock(mEmitters);
    for (effect = mActiveList; effect != 0; effect = next) {
        next = effect->mNextEffect;
        delete effect;
    }
    for (effect = mFreeList; effect != 0; effect = next) {
        next = effect->mNextEffect;
        delete effect;
    }
}

void UpdateEffectMgr(EffectMgr *mgr) {
    EffectControl *effect;
    EffectControl *nextEffect;
    if (gEffectSequencePool != NULL) {
        AdvanceEffectSequences(gEffectSequencePool, mgr);
    }
    if (gPolygonEffectMgr != NULL) {
        UpdatePolygonEffects(gPolygonEffectMgr);
    }
    AdvanceEffectEmitters(mgr);
    for (effect = mgr->mActiveList; effect != NULL; effect = nextEffect) {
        nextEffect = effect->mNextEffect;
        AdvanceActiveEffect(effect);
        if (effect->mState == EFFECT_STATE_ENDED) {
            effect->mState = EFFECT_STATE_FREE;
            RemoveEffectFromList(effect, &mgr->mActiveList);
            AddEffectToList(effect, &mgr->mFreeList);
            mgr->mFreeCount++;
        }
    }
    AdvanceEffectSoundQueue(gEffectSoundQueue);
    mgr->mSpawnRequestCount = 0;
}

void AdvanceAllEffectsAtPlayRate(EffectMgr *mgr) {
    EffectControl *effect;
    EffectControl *lastEffect = 0;
    for (effect = mgr->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        AdvanceEffectAtPlayRate(effect);
        lastEffect = effect;
    }
    mgr->mLastActive = lastEffect;
}

void DrawAllEffects(EffectMgr *mgr, s32 tint) {
    EffectControl *effect;
    for (effect = mgr->mLastActive; effect != NULL; effect = effect->mPrevEffect) {
        DrawEffect(effect, tint);
    }
    if (gPolygonEffectMgr != NULL) {
        AddPolygonEffectsToZSort(gPolygonEffectMgr);
    }
}

void DrawParticleEffects(EffectMgr *mgr, s32 tint) {
    DrawParticlePolygonEffects(gPolygonEffectMgr);
}

EffectMgrState gEffectMgrState;
