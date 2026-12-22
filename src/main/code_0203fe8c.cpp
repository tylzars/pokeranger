#include "main/code_0203fe8c.h"
#include "main/code_02040fe0.h"

void UnkStruct_020346f0::func_0203fe8c() {
    mUnk_2b6 = 1;
    func_02040fe0(1);
    mUnk_652 = 0;
    mUnk_629 = 0;
    mUnk_6c8 = 0;
    mUnk_6cc = mUnk_604;
    mUnk_666 = 0;
    mUnk_668 = 0;
    mUnk_66a = 0;
    mUnk_675 = 0;
    mUnk_66f = 0;
    mUnk_670 = 0;
    mUnk_671 = 0;
    mUnk_679 = mUnk_4b8->mUnk_28->mUnk_09;
    if (mUnk_4a0 == 0) {
        mUnk_2be = 1;
        return;
    }
    if (mUnk_4a0 == 2) {
        if (mUnk_4a4 == 0x22) {
            mUnk_6a0 = mUnk_4b8->mUnk_28->mUnk_07;
            mUnk_2be = 2;
        } else {
            mUnk_2be = 0;
        }
        mUnk_62c = mUnk_4b8->mUnk_24->mUnk_09;
        mUnk_628 = 1;
        return;
    }
    if (mUnk_4a0 == 1) {
        mUnk_65c = 0;
        if (mUnk_643 != 0) {
            mUnk_643 = 0;
            mUnk_644 = 1;
        }
    }
}
