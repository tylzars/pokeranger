#include "main/code_0208f674.h"

#pragma thumb on

void func_0208f674(Unk0208f674 *a, u8 b) {
    if (a->mUnk_0cc1 == 1) {
        a->mUnk_0c8d = b;
        if ((a->mUnk_0cc4 & 0x20) != 0) {
            if (b == 0) {
                func_02029ab4(&a->mUnk_0c24, a->mUnk_0c04, 0x20);
            } else {
                func_02029ab4(&a->mUnk_0c24, a->mUnk_00->mUnk_0c->mUnk_00, 0x20);
            }
        } else {
            if (b == 0) {
                func_02029b14(&a->mUnk_0c24, a->mUnk_0c04, 0x20);
            } else {
                func_02029b14(&a->mUnk_0c24, a->mUnk_00->mUnk_0c->mUnk_00, 0x20);
            }
        }
    }
}
