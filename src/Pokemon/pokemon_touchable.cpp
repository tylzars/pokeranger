#include "Pokemon/pokemon_touchable.h"

void Pokemon::SetTouchable(BOOL enabled) {
    s32 kind = mKind;
    if (kind == POKEMON_KIND_FIELD || kind == POKEMON_KIND_FOLLOWER || kind == POKEMON_KIND_ASSIST) {
        if (enabled != 0) {
            mTouchFlags |= TOUCH_TARGET_FLAG_TOUCHABLE;
        } else {
            mTouchFlags &= ~TOUCH_TARGET_FLAG_TOUCHABLE;
        }
    } else {
        mTouchFlags &= ~TOUCH_TARGET_FLAG_TOUCHABLE;
    }
}
