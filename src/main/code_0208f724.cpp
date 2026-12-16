#include "main/code_0208f724.h"
#include "main/code_02029e68.h"

#pragma thumb on

void func_0208f724(UnkStruct_0208802cD *p, s32 q) {
    if (p->mUnk_cc1 == 1) {
        func_02029e7c(&p->mUnk_0c24, q);
        if (p->mUnk_c94 != 0) {
            func_02029e7c(p->mUnk_c94, q);
        }
    }
}
