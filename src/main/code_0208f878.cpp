#include "main/code_0208f878.h"
#include "main/code_02029f5c.h"
#include "main/code_0208fdcc.h"

#pragma thumb on

void func_0208f878(Unk0208f878 *a, s32 b) {
    if (a->mUnk_c94 != 0) {
        func_02029f5c(a->mUnk_c94, b);
    }
    func_0208fdcc((Unk0208fc40 *) &a->mUnk_c24, b);
    if (a->mUnk_c90 != 0) {
        if (a->mUnk_cc0 != 0) {
            func_02029f5c(a->mUnk_c90, b);
        } else {
            func_02029f5c(a->mUnk_c90, 1);
        }
    }
}
