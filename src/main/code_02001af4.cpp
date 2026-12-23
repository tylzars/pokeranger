#include "main/code_02001af4.h"

u16 GetHeldKeys(InputState *state) {
    return state->mHeldKeys;
}

u32 GetPressedKeys(InputState *state) {
    return state->mPressedKeys;
}
