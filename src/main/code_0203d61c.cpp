#include "main/code_0203d61c.h"

#pragma thumb on

// One fade step per call, out or in by the direction set.
void UnkStruct_020346f0::AdvanceFade() {
    u32 level = mUnk_41f;
    switch (mUnk_680) {
        case 1:
            if (level > 1) {
                mUnk_41f = level - 1;
                SetShadowAlphaRate(&mUnk_520, level - 1);
                if (level - 1 == 0) {
                    mUnk_65d = 1;
                }
            }
            break;
        case 2:
            if (level < 31) {
                mUnk_41f = level + 1;
                SetShadowAlphaRate(&mUnk_520, level + 1);
                if (level + 1 >= 31) {
                    mUnk_41f = 30;
                }
                mUnk_65d = 0;
            }
            break;
    }
}
