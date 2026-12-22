#include "main/code_0203d61c.h"

#pragma thumb on

// One fade step per call, out or in by the direction set.
void UnkStruct_020346f0::func_0203d61c() {
    u32 b = mUnk_41f;
    switch (mUnk_680) {
        case 1:
            if (b > 1) {
                mUnk_41f = b - 1;
                func_02090bd4(&mUnk_520, b - 1);
                if (b - 1 == 0) {
                    mUnk_65d = 1;
                }
            }
            break;
        case 2:
            if (b < 31) {
                mUnk_41f = b + 1;
                func_02090bd4(&mUnk_520, b + 1);
                if (b + 1 >= 31) {
                    mUnk_41f = 30;
                }
                mUnk_65d = 0;
            }
            break;
    }
}
