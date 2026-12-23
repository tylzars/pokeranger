#include "main/code_0205f51c.h"
#include "main/code_02003260.h"
#include "main/code_02047210.h"

void StartWhiteSmoke(MapWeatherSmokeView *view, Vec3 *position) {
    if (position != 0) {
        view->mWhiteSmokeHasPosition = 1;
        view->mWhiteSmokeX = position->x;
        view->mWhiteSmokeY = position->y;
        view->mWhiteSmokeZ = position->z;
    } else {
        view->mWhiteSmokeHasPosition = 0;
    }
    view->mWhiteSmokePulses = 0;
    view->mWhiteSmokeAutoFadeOut = 1;
    view->mWhiteSmokeHoldTimer = 20;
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

void StartDarkGraySmoke(MapWeatherSmokeView *view, Vec3 *position) {
    if (position != 0) {
        view->mDarkGraySmokeHasPosition = 1;
        view->mDarkGraySmokeX = position->x;
        view->mDarkGraySmokeY = position->y;
        view->mDarkGraySmokeZ = position->z;
    } else {
        view->mDarkGraySmokeHasPosition = 0;
    }
    Unk02003260P *record = view->mMap->mUnk_1a68;
    if (func_0205f5f4_inline(record)) {
        view->mDarkGraySmokeDrawsTint = 0;
    }
    view->mDarkGraySmokePulses = 0;
    view->mDarkGraySmokeAutoFadeOut = 1;
    view->mDarkGraySmokeHoldTimer = 20;
    view->mDarkGraySmoke.StartFadeIn(120);
}

void StartMagentaSmoke(MapWeatherSmokeView *view, Vec3 *position) {
    if (position != 0) {
        view->mMagentaSmokeHasPosition = 1;
        view->mMagentaSmokeX = position->x;
        view->mMagentaSmokeY = position->y;
        view->mMagentaSmokeZ = position->z;
    } else {
        view->mMagentaSmokeHasPosition = 0;
    }
    view->mMagentaSmokePulses = 0;
    view->mMagentaSmokeAutoFadeOut = 1;
    view->mMagentaSmokeHoldTimer = 20;
    view->mMagentaSmoke.StartFadeIn(120);
}

void StartGraySmoke(MapWeatherSmokeView *view, Vec3 *position) {
    if (position != 0) {
        view->mGraySmokeHasPosition = 1;
        view->mGraySmokeX = position->x;
        view->mGraySmokeY = position->y;
        view->mGraySmokeZ = position->z;
    } else {
        view->mGraySmokeHasPosition = 0;
    }
    view->mGraySmokePulses = 0;
    view->mGraySmokeAutoFadeOut = 1;
    view->mGraySmokeHoldTimer = 20;
    view->mGraySmoke.StartFadeIn(120);
}
