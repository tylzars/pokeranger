#pragma once

#include "types.h"
#include "Effect/effect_file_store.h"

class EffectMgr;
class EffectControl;
struct EffectEmitter;
struct HitArea;
class Character;

class HitAreaPool;
struct SeededRandomState;

class EffectMgr {
public:
    EffectMgr(s32 effectCount, s32 emitterCount, s32 fileCacheSize, HitAreaPool *hitAreas);
    ~EffectMgr();

    /* 0000 */ HitAreaPool *mHitAreas;
    /* 0004 */ EffectEmitter *mEmitters;
    /* 0008 */ EffectControl *mFreeList;
    /* 000c */ EffectControl *mActiveList;
    /* 0010 */ EffectControl *mLastActive;
    /* 0014 */ s32 mFindMatchIndex;
    /* 0018 */ u16 mEffectCount;
    /* 001a */ u16 mEmitterCount;
    /* 001c */ u16 mSpawnRequestCount;
    /* 001e */ u16 mFreeCount;
    /* 0020 */ SeededRandomState *mRandom;
    /* 0024 */ EffectFileStore mFileCache;
};

s32 GetLayerSortDepth(s32 layer);
void DrawEffect(EffectControl *effect, s32 tint);
void AdvanceEffectAtPlayRate(EffectControl *effect);
void InitEffectArc(EffectControl *effect);
void InitEffectArcToGround(EffectControl *effect);
void InitEffectOutAndBack(EffectControl *effect);
void InitEffectSlowing(EffectControl *effect);
void InitEffectMotion(EffectControl *effect);
void SetEffectAnimByHeading(EffectControl *effect, s32 heading);
void SetEffectAnimByOwnerAnim(EffectControl *effect, s32 ownerAnimIndex, s32 directionMode);
void UpdateEffectMgr(EffectMgr *mgr);
void AdvanceAllEffectsAtPlayRate(EffectMgr *mgr);
void DrawAllEffects(EffectMgr *mgr, s32 tint);
void DrawParticleEffects(EffectMgr *mgr, s32 tint);

typedef struct EffectMgrState {
    EffectMgrState() {
        mUnk_50 = 0;
    }
    /* 00 */ u16 mUnk_00;
    /* 02 */ u8 pad_02[0x4e];
    /* 50 */ s32 mUnk_50;
    /* 54 */ u8 pad_54[0xc];
} EffectMgrState;

extern EffectMgrState gEffectMgrState;
