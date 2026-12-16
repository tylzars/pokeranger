#include "main/code_02062718.h"
#include "main/code_02029f5c.h"
#include "main/code_02062280.h"
#include "main/code_020623e4.h"

#pragma thumb on

void func_02062718(Unk02062244 *a, s32 b) {
    u32 c;
    if (a->mUnk_58 != 0) {
        func_02029f5c(a->mUnk_58, b);
        func_02029f5c(a->mUnk_5c, b);
        if (b != 0) {
            for (c = 0; c < 2; c++) {
                func_02029f5c((&a->mUnk_60)[c], 1);
            }
            for (c = 0; c < 2; c++) {
                func_02029f5c((&a->mUnk_68)[c], 1);
            }
            for (c = 0; c < 15; c++) {
                func_02029f5c(a->mUnk_b0[c], 1);
                func_02029f5c(a->mUnk_74[c], 1);
            }
            for (c = 0; c < 5; c++) {
                func_02029f5c(a->mUnk_ec[c], 1);
            }
            func_02029f5c(a->mUnk_70, 1);
        } else {
            func_020625b0(a, a->mUnk_100, a->mUnk_100, 0);
            func_020623e4(a, a->mUnk_100, 1);
            func_02062280(a, (u16) a->mUnk_10a);
            func_02062244(a);
        }
    }
}
