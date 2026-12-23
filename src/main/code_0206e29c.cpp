#include "main/code_0206a944.h"
#include "main/code_0206e29c.h"
#include "main/code_0206e32c.h"
#include "main/code_0206f9cc.h"
#include "main/code_02065300.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void StopActiveEffect(EffectControl *effect) {
    if (effect->mUnk_339_0 != EFFECT_STATE_ACTIVE) {
        return;
    }
    MarkEffectFinished(effect);
    if (effect->mUnk_32c != 0) {
        StopEffectSound(gEffectSoundQueue, effect->mUnk_32c, 0);
    }
    if (effect->mUnk_358 != NULL) {
        StopEffectColorAnim(gEffectColorAnimPool, effect->mUnk_358);
        effect->mUnk_358 = NULL;
    }
    if (effect->mUnk_302 != 0) {
        if (effect->mUnk_364->mHitAreas != NULL) {
            RequestHitAreaRemovalBySerial(effect->mUnk_364->mHitAreas, effect->mUnk_304);
        }
    }
}
