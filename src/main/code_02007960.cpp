#include "main/code_02007960.h"
#include "main/code_02005214.h"
#include "main/code_020021e8.h"

#pragma thumb on

void UpdateBillboardDirection(BillboardAnimator *anim) {
    u8 current;
    s32 wanted;
    Billboard *billboard = anim->mBillboard;
    if (billboard != NULL) {
        if (anim->mIsDirectionSet != 0 && anim->mPrevAnimId == anim->mAnimId) {
            return;
        }
        current = billboard->mUnk_2a0.mAnimIndex;
        wanted = func_02005214(current, anim->mAngle, anim->mDirectionMode);
        if (current != wanted) {
            func_020021e8(&anim->mBillboard->mUnk_2a0, (u32) anim->mBillboard->mUnk_30, wanted);
            anim->mIsDirectionSet = TRUE;
        }
    }
}
