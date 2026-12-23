#pragma once

#include "types.h"
#include "main/code_020655e0.h"
#include "main/code_02064824.h"
#include "main/code_0206a7d4.h"
#include "main/code_0206a318.h"
#include "main/code_020b2bfc.h"

typedef struct Unk0206a944 {
    /* 00 */ HitAreaList *mHitAreas;
    /* 04 */ Unk0206a318B *mEmitters;
    /* 08 */ Unk020655e0B *mFreeList;
    /* 0c */ Unk020655e0B *mActiveList;
    /* 10 */ u8 pad_10[0xa];
    /* 1a */ u16 mEmitterCount;
    /* 1c */ u8 pad_1c[2];
    /* 1e */ u16 mFreeCount;
    /* 20 */ RandomState *mRandom;
    /* 24 */ u8 pad_24[4];
    /* 28 */ EffectFileCache *mFileCache;
} Unk0206a944;

Unk020655e0B *SpawnEmitterEffect(Unk0206a944 *manager, Unk0206a318B *emitter);
