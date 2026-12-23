#include "main/code_02040fe0.h"

void Pokemon::SetTouchable(s32 enabled) {
    s32 kind = mKind;
    if (kind == 0 || kind == 1 || kind == 3) {
        if (enabled != 0) {
            mUnk_0c |= 2;
        } else {
            mUnk_0c &= ~2;
        }
    } else {
        mUnk_0c &= ~2;
    }
}
