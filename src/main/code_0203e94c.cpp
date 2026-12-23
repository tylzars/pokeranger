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
    Unk0206a318B *r;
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
    if (IsEffectAlive(&mUnk_56c) != 0) {
        StopEffect(&mUnk_56c);
        r = NULL;
        mUnk_56c.mUnk_00 = r;
        if (r != NULL) {
            mUnk_56c.mUnk_04 = r->mUnk_4c;
        } else {
            mUnk_56c.mUnk_04 = 0;
        }
    }
    SetSizedEffect14e(0);
    SetSizedEffect158(0);
    func_02041ab0(0);
    func_02041a28(0);
    SetEffect152(0);
    func_020418e0(0);
    func_0204186c(0);
    mUnk_2b7 &= ~1;
}
