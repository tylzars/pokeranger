#include "main/code_0205f51c.h"
#include "main/code_02003260.h"
#include "main/code_02047210.h"

void StartWhiteSmoke(MapWeatherSet *view, Vec3 *position) {
    if (position != 0) {
        view->mWhiteSmoke.mHasPosition = 1;
        view->mWhiteSmoke.mPosition.x = position->x;
        view->mWhiteSmoke.mPosition.y = position->y;
        view->mWhiteSmoke.mPosition.z = position->z;
    } else {
        view->mWhiteSmoke.mHasPosition = 0;
    }
    view->mWhiteSmoke.mPulses = 0;
    view->mWhiteSmoke.mAutoFadeOut = 1;
    view->mWhiteSmoke.mHoldTimer = 20;
    view->mWhiteSmoke.StartFadeIn(120);
}

static inline BOOL func_0205f5f4_inline(Unk02003260P *record) {
    if (record != 0) {
        if (record->mUnk_0d != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

void StartDarkGraySmoke(MapWeatherSet *view, Vec3 *position) {
    if (position != 0) {
        view->mDarkGraySmoke.mHasPosition = 1;
        view->mDarkGraySmoke.mPosition.x = position->x;
        view->mDarkGraySmoke.mPosition.y = position->y;
        view->mDarkGraySmoke.mPosition.z = position->z;
    } else {
        view->mDarkGraySmoke.mHasPosition = 0;
    }
    Unk02003260P *record = view->mMap->mUnk_1a68;
    if (func_0205f5f4_inline(record)) {
        view->mDarkGraySmoke.mDrawsTint = 0;
    }
    view->mDarkGraySmoke.mPulses = 0;
    view->mDarkGraySmoke.mAutoFadeOut = 1;
    view->mDarkGraySmoke.mHoldTimer = 20;
    view->mDarkGraySmoke.StartFadeIn(120);
}

void StartMagentaSmoke(MapWeatherSet *view, Vec3 *position) {
    if (position != 0) {
        view->mMagentaSmoke.mHasPosition = 1;
        view->mMagentaSmoke.mPosition.x = position->x;
        view->mMagentaSmoke.mPosition.y = position->y;
        view->mMagentaSmoke.mPosition.z = position->z;
    } else {
        view->mMagentaSmoke.mHasPosition = 0;
    }
    view->mMagentaSmoke.mPulses = 0;
    view->mMagentaSmoke.mAutoFadeOut = 1;
    view->mMagentaSmoke.mHoldTimer = 20;
    view->mMagentaSmoke.StartFadeIn(120);
}

void StartGraySmoke(MapWeatherSet *view, Vec3 *position) {
    if (position != 0) {
        view->mGraySmoke.mHasPosition = 1;
        view->mGraySmoke.mPosition.x = position->x;
        view->mGraySmoke.mPosition.y = position->y;
        view->mGraySmoke.mPosition.z = position->z;
    } else {
        view->mGraySmoke.mHasPosition = 0;
    }
    view->mGraySmoke.mPulses = 0;
    view->mGraySmoke.mAutoFadeOut = 1;
    view->mGraySmoke.mHoldTimer = 20;
    view->mGraySmoke.StartFadeIn(120);
}
