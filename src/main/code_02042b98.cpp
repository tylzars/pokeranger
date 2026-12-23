#include "main/code_02042b98.h"

u8 Pokemon::GetTimeLimitSeconds() {
    if (mKind == 2) {
        return mRecord->mCaptureParams->mTimeLimit;
    }
    return 0;
}
