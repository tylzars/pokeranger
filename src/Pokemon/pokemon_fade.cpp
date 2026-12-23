#include "Pokemon/pokemon_fade.h"

#pragma thumb on

// One fade step per call, out or in by the direction set.
void Pokemon::AdvanceFade() {
    u32 level = mAlpha;
    switch (mActionEffectTimer) {
        case 1:
            if (level > 1) {
                mAlpha = level - 1;
                SetShadowAlphaRate(&mShadow, level - 1);
                if (level - 1 == 0) {
                    mHidden = 1;
                }
            }
            break;
        case 2:
            if (level < 31) {
                mAlpha = level + 1;
                SetShadowAlphaRate(&mShadow, level + 1);
                if (level + 1 >= 31) {
                    mAlpha = 30;
                }
                mHidden = 0;
            }
            break;
    }
}
