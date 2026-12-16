#include "main/code_0203d61c.h"

#pragma thumb on

void func_0203d61c(UnkStruct_020346f0 *a) {
    u32 b = a->mUnk_41f;
    switch (a->mUnk_680) {
        case 1:
            if (b > 1) {
                a->mUnk_41f = b - 1;
                func_02090bd4(&a->mUnk_520, b - 1);
                if (b - 1 == 0) {
                    a->mUnk_65d = 1;
                }
            }
            break;
        case 2:
            if (b < 31) {
                a->mUnk_41f = b + 1;
                func_02090bd4(&a->mUnk_520, b + 1);
                if (b + 1 >= 31) {
                    a->mUnk_41f = 30;
                }
                a->mUnk_65d = 0;
            }
            break;
    }
}
