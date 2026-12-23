#include "main/code_02041714.h"

s32 Pokemon::GetAnimation() {
    s32 anim = mAnimation;
    if (anim == 4) {
        anim = 3;
    }
    return anim;
}
