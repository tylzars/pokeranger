#include "main/code_02001af4.h"

u16 GetHeldKeys(Unk02001af4 *state) {
    return state->mHeldKeys;
}

u32 GetPressedKeys(Unk02001af4 *state) {
    return ((Unk02001af4 *) &state->mDisabled)->mPressedKeys;
}
