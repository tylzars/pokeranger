#pragma once

#include "types.h"
#include "main/code_0206f484.h"
#include "main/code_020b4f84.h"

struct Unk0206f0a8 {
    /* 00 */ EffectColorAnim *mAnims;
    /* 04 */ EffectColorAnimList mUsedList;
    /* 08 */ EffectColorAnimList mFreeList;
    /* 0c */ Unk020b4f84 *mScriptTable;
    /* 10 */ void *mScriptFile;
};

void StopEffectColorAnim(Unk0206f0a8 *pool, EffectColorAnim *anim);
