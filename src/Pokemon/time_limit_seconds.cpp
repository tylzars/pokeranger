#include "Pokemon/time_limit_seconds.h"

u8 Pokemon::GetTimeLimitSeconds() {
    if (mKind == POKEMON_KIND_CAPTURE) {
        return mRecord->mCaptureParams->mTimeLimit;
    }
    return 0;
}
