#pragma once

#include "types.h"
#include "main/code_020655e0.h"
#include "main/code_02064824.h"
#include "main/code_0206a7d4.h"
#include "main/code_0206a318.h"
#include "main/code_020b2bfc.h"

typedef struct Unk0206a944 {
    /* 00 */ HitAreaList *mHitAreas;
    /* 04 */ EffectEmitter *mEmitters;
    /* 08 */ EffectControl *mFreeList;
    /* 0c */ EffectControl *mActiveList;
    /* 10 */ u8 pad_10[0xa];
    /* 1a */ u16 mEmitterCount;
    /* 1c */ u8 pad_1c[2];
    /* 1e */ u16 mFreeCount;
    /* 20 */ RandomState *mRandom;
    /* 24 */ u8 pad_24[4];
    /* 28 */ EffectFileCache *mFileCache;
} Unk0206a944;

EffectControl *SpawnEmitterEffect(Unk0206a944 *manager, EffectEmitter *emitter);
