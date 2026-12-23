#include "main/code_0206a944.h"
#include "main/code_02047210.h"
#include "main/code_0206e29c.h"
#include "main/code_0206e32c.h"
#include "main/code_0206f9cc.h"
#include "main/code_02065300.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void StopActiveEffect(EffectControl *effect) {
    if (effect->mState != EFFECT_STATE_ACTIVE) {
        return;
    }
    MarkEffectFinished(effect);
    if (effect->mPlayingSoundSerial != 0) {
        StopEffectSound(gEffectSoundQueue, effect->mPlayingSoundSerial, 0);
    }
    if (effect->mColorAnim != NULL) {
        StopEffectColorAnim(gEffectColorAnimPool, effect->mColorAnim);
        effect->mColorAnim = NULL;
    }
    if (effect->mTargetMask != 0) {
        if (effect->mMgr->mHitAreas != NULL) {
            RequestHitAreaRemovalBySerial(&effect->mMgr->mHitAreas->mActiveList, effect->mHitAreaSerial);
        }
    }
}
