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

void UnkStruct_020346f0::StopEffects() {
    PolygonEffect *p;
    PolygonEffect *q;
    EffectEmitter *r;
    StopRecordEffect();
    p = mUnk_610.mEffect;
    if (!(p != NULL && mUnk_610.mId == p->mId && p->mPresent != 0)) {
        p = NULL;
    }
    if (p != NULL) {
        RemovePolygonEffectByRef(&mUnk_610);
        q = NULL;
        mUnk_610.mEffect = q;
        if (q != NULL) {
            mUnk_610.mId = q->mId;
        } else {
            mUnk_610.mId = 0;
        }
    }
    if (IsEffectAlive(&mStateEffect) != 0) {
        StopEffect(&mStateEffect);
        r = NULL;
        mStateEffect.mUnk_00 = r;
        if (r != NULL) {
            mStateEffect.mUnk_04 = r->mSerial;
        } else {
            mStateEffect.mUnk_04 = 0;
        }
    }
    SetSizedEffect14e(0);
    SetSizedEffect158(0);
    SetEffecte0(0);
    SetEffectd7(0);
    SetEffect152(0);
    SetEffectc9(0);
    SetEffectca(0);
    mUnk_2b7 &= ~ANIM_FLAG_PAUSED;
}
