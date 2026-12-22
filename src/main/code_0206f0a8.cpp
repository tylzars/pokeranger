#include "main/code_0206f0a8.h"

#pragma thumb on

void StopEffectColorAnim(Unk0206f0a8 *pool, EffectColorAnim *anim) {
    if (anim->mScript) {
        anim->mScript = NULL;
        RemoveEffectColorAnim(anim, &pool->mUsedList);
        PushEffectColorAnim(anim, &pool->mFreeList);
    }
}
