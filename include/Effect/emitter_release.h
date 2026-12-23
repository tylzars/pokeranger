#pragma once

#include "types.h"
#include "Character/character_handle_struct.h"
#include "Effect/emitter_alloc.h"
#include "Effect/effect_file_store.h"
#include "Character/character_handle_struct.h"

struct HitArea;
class EffectControl;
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

void ReleaseEffectEmitter(EffectEmitter *emitter);
