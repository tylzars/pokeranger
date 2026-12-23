#include "main/code_020079b0.h"
#include "main/code_02005214.h"

void ResetBillboardAnimator(BillboardAnimator *anim) {
    anim->mBillboard = 0;
    anim->mIsDirectionSet = FALSE;
    anim->mAnimId = -1;
    anim->mPrevAnimId = -1;
    anim->mFrameIndex = 0;
    anim->mPrevFrameIndex = 0;
    anim->mPlayRate = 0x1000;
    anim->mFrameFraction = 0;
    anim->mAngle = 0;
    anim->mDirectionMode = FACING_MODE_NONE;
    anim->mUnk_24 = 0;
}
