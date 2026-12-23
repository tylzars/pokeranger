#include "Effect/effect_emitter.h"
#include "Effect/effect_mgr.h"
#include "Effect/effect_sequence.h"
#include "Map/map.h"
#include "Effect/effect_sound_queue_and_flights.h"
#include "fixed_divide_and_square_root.h"
#include "Effect/emitter_release.h"
#include "Memory/new_and_delete.h"
#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Effect/effect_control.h"
#include "Sprite/billboard.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Effect/jagged_beam_create_and_stops.h"
#include "Math/random.h"
#include "Character/character.h"

#pragma thumb off

inline SeededRandomState::SeededRandomState() {
    mSeed = 7;
    mValue = 7;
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
