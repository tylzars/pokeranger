#include "main/code_0208fb60.h"
#include "main/code_02029d60.h"

#pragma thumb on

void UnkStruct_0208fbf8::func_0208fb60() {
    if (mUnk_0c94 != 0) {
        if (mUnk_0c94 != 0) {
            mUnk_0c94->vfunc_04();
        }
        mUnk_0c94 = 0;
    }
    func_02029de4(&mUnk_0c24);
    func_02029d60(&mUnk_0c24);
    if (mUnk_0c90 != 0) {
        func_02029de4(mUnk_0c90);
        func_02029d60(mUnk_0c90);
        if (mUnk_0c90 != 0) {
            mUnk_0c90->vfunc_04();
        }
        mUnk_0c90 = 0;
    }
    mUnk_0cc1 = 0;
}
