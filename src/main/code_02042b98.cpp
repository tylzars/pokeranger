#include "main/code_02042b98.h"

u8 Pokemon::GetTimeLimitSeconds() {
    if (mKind == POKEMON_KIND_CAPTURE) {
        return mRecord->mCaptureParams->mTimeLimit;
    }
    return 0;
}
