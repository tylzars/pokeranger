#include "main/code_02007960.h"
#include "main/code_02005214.h"
#include "main/code_02007048.h"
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
        current = billboard->mAnim.mAnimIndex;
        wanted = GetDirectionAnimIndex(current, anim->mAngle, anim->mDirectionMode);
        if (current != wanted) {
            SetAnim(&anim->mBillboard->mAnim, anim->mBillboard->mData, wanted);
            anim->mIsDirectionSet = TRUE;
        }
    }
}
