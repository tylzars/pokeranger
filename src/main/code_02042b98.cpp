#include "main/code_02042b98.h"

u8 UnkStruct_020346f0::GetTimeLimitSeconds() {
    if (mKind == 2) {
        return mRecord->mUnk_30->mTimeLimit;
    }
    return 0;
}
