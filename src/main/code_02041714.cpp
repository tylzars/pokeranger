#include "main/code_02041714.h"

s32 Pokemon::GetAnimation() {
    s32 r = mAnimation;
    if (r == 4) {
        r = 3;
    }
    return r;
}
