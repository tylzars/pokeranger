#pragma once

#include "types.h"
#include "main/code_0206f484.h"
#include "main/code_020b4f84.h"

struct EffectColorAnimPool {
    /* 00 */ EffectColorAnim *mAnims;
    /* 04 */ EffectColorAnimList mUsedList;
    /* 08 */ EffectColorAnimList mFreeList;
    /* 0c */ DataFile *mScriptTable;
    /* 10 */ void *mScriptFile;
};

void StopEffectColorAnim(EffectColorAnimPool *pool, EffectColorAnim *anim);
