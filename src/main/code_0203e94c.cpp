#include "main/code_02066e28.h"
#include "main/code_0203e94c.h"
#include "main/code_02041a28.h"
#include "main/code_02041ab0.h"
#include "main/code_02041b14.h"
#include "main/code_02041bf4.h"
#include "main/code_0204186c.h"
#include "main/code_0204198c.h"
#include "main/code_02042acc.h"
#include "main/code_0206e858.h"
#include "main/code_0206efd8.h"
#include "main/code_02067cc0.h"
#include "main/code_0206b4ac.h"

void Pokemon::StopEffects() {
    PolygonEffect *effect;
    PolygonEffect *noEffect;
    EffectEmitter *noEmitter;
    StopRecordEffect();
    effect = mPolygonEffect.mEffect;
    if (!(effect != NULL && mPolygonEffect.mId == effect->mId && effect->mPresent != 0)) {
        effect = NULL;
    }
    if (effect != NULL) {
        RemovePolygonEffectByRef(&mPolygonEffect);
        noEffect = NULL;
        mPolygonEffect.mEffect = noEffect;
        if (noEffect != NULL) {
            mPolygonEffect.mId = noEffect->mId;
        } else {
            mPolygonEffect.mId = 0;
        }
    }
    if (IsEffectAlive(&mStateEffect) != FALSE) {
        StopEffect(&mStateEffect);
        noEmitter = NULL;
        mStateEffect.mEmitter = noEmitter;
        if (noEmitter != NULL) {
            mStateEffect.mSerial = noEmitter->mSerial;
        } else {
            mStateEffect.mSerial = 0;
        }
    }
    SetSizedEffect14e(0);
    SetSizedEffect158(0);
    SetEffecte0(0);
    SetEffectd7(0);
    SetEffect152(0);
    SetEffectc9(0);
    SetEffectca(0);
    mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
}
