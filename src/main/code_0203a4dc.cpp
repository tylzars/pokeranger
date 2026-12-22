#include "main/code_0203a4dc.h"
#include "main/code_02041714.h"
#include "main/code_020415d8.h"
#include "main/code_020375f0.h"
#include "main/code_0206efd8.h"
#include "main/code_0206eca8.h"

// In state 11 with animation 3, starts the move effect at the set call count.
void UnkStruct_020346f0::func_0203a4dc() {
    if (mState == 11) {
        if (GetAnimation() == 3 && mUnk_6da == mUnk_4b8->mUnk_28->mUnk_02) {
            if (func_0206efd8(&mUnk_564) == 0 || IsEffectTimerZero(&mUnk_564) == 0) {
                SpawnRecordEffect(&mUnk_564, GetFacing(), 0, 0);
            }
        }
        mUnk_6da++;
    }
}
