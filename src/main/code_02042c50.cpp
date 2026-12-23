#include "main/code_02042c50.h"

u8 Pokemon::GetHeightChangeChance() {
    s32 kind = mKind;
    if (kind == 0) {
        return mRecord->mFieldParams->mHeightChangeChance;
    } else if (kind == 1) {
        return mRecord->mFollowerParams->mHeightChangeChance;
    } else if (kind == 2) {
        return mRecord->mCaptureParams->mHeightChangeChance;
    }
    return mRecord->mFollowerParams->mHeightChangeChance;
}
