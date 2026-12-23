#include "Weather/smoke_starts.h"
#include "Character/character_mgr.h"
#include "Map/map_params.h"
#include "Map/map.h"

void StartWhiteSmoke(MapWeatherSet *view, Vec3 *position) {
    if (position != NULL) {
        view->mWhiteSmoke.mHasPosition = TRUE;
        view->mWhiteSmoke.mPosition.x = position->x;
        view->mWhiteSmoke.mPosition.y = position->y;
        view->mWhiteSmoke.mPosition.z = position->z;
    } else {
        view->mWhiteSmoke.mHasPosition = FALSE;
    }
    view->mWhiteSmoke.mPulses = 0;
    view->mWhiteSmoke.mAutoFadeOut = TRUE;
    view->mWhiteSmoke.mHoldTimer = 20;
    view->mWhiteSmoke.StartFadeIn(120);
}

static inline BOOL IsSmokeMapWithoutExtras(MapParams *record) {
    if (record != NULL) {
        if (record->mExtrasDisabled != 0) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

void StartDarkGraySmoke(MapWeatherSet *view, Vec3 *position) {
    if (position != NULL) {
        view->mDarkGraySmoke.mHasPosition = TRUE;
        view->mDarkGraySmoke.mPosition.x = position->x;
        view->mDarkGraySmoke.mPosition.y = position->y;
        view->mDarkGraySmoke.mPosition.z = position->z;
    } else {
        view->mDarkGraySmoke.mHasPosition = FALSE;
    }
    MapParams *record = view->mMap->mParams;
    if (IsSmokeMapWithoutExtras(record)) {
        view->mDarkGraySmoke.mDrawsTint = FALSE;
    }
    view->mDarkGraySmoke.mPulses = 0;
    view->mDarkGraySmoke.mAutoFadeOut = TRUE;
    view->mDarkGraySmoke.mHoldTimer = 20;
    view->mDarkGraySmoke.StartFadeIn(120);
}

void StartMagentaSmoke(MapWeatherSet *view, Vec3 *position) {
    if (position != NULL) {
        view->mMagentaSmoke.mHasPosition = TRUE;
        view->mMagentaSmoke.mPosition.x = position->x;
        view->mMagentaSmoke.mPosition.y = position->y;
        view->mMagentaSmoke.mPosition.z = position->z;
    } else {
        view->mMagentaSmoke.mHasPosition = FALSE;
    }
    view->mMagentaSmoke.mPulses = 0;
    view->mMagentaSmoke.mAutoFadeOut = TRUE;
    view->mMagentaSmoke.mHoldTimer = 20;
    view->mMagentaSmoke.StartFadeIn(120);
}

void StartGraySmoke(MapWeatherSet *view, Vec3 *position) {
    if (position != NULL) {
        view->mGraySmoke.mHasPosition = TRUE;
        view->mGraySmoke.mPosition.x = position->x;
        view->mGraySmoke.mPosition.y = position->y;
        view->mGraySmoke.mPosition.z = position->z;
    } else {
        view->mGraySmoke.mHasPosition = FALSE;
    }
    view->mGraySmoke.mPulses = 0;
    view->mGraySmoke.mAutoFadeOut = TRUE;
    view->mGraySmoke.mHoldTimer = 20;
    view->mGraySmoke.StartFadeIn(120);
}
