#include "main/code_02042ce8.h"
#include "main/code_0203f27c.h"

#pragma thumb on

u32 Pokemon::GetSightAction() {
    if (mKind == 0) {
        return mRecord->mFieldParams->mSightAction;
    }
    if (mKind == 2) {
        return mRecord->mCaptureParams->mSightAction;
    }
    return 0;
}

int Pokemon::GetSightActionTime() {
    if (mKind == 0) {
        return mRecord->mFieldParams->mSightActionTime;
    }
    if (mKind == 2) {
        return mRecord->mCaptureParams->mSightActionTime;
    }
    return 0;
}

int Pokemon::GetCaptureAction() {
    if (mKind == 2) {
        return mRecord->mCaptureParams->mCaptureAction;
    }
    return 0;
}

u32 Pokemon::GetCaptureActionTime() {
    if (mKind == 2) {
        return mRecord->mCaptureParams->mCaptureActionTime;
    }
    return 0;
}
