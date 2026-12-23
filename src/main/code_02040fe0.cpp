#include "main/code_02040fe0.h"

void Pokemon::SetTouchable(BOOL enabled) {
    s32 kind = mKind;
    if (kind == 0 || kind == 1 || kind == 3) {
        if (enabled != 0) {
            mTouchFlags |= TOUCH_TARGET_FLAG_TOUCHABLE;
        } else {
            mTouchFlags &= ~TOUCH_TARGET_FLAG_TOUCHABLE;
        }
    } else {
        mTouchFlags &= ~TOUCH_TARGET_FLAG_TOUCHABLE;
    }
}
