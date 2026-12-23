#include "Weather/map_weather_set.h"
#include "Map/map.h"
#include "Weather/map_weather_layers.h"
#include "Character/character_mgr.h"
#include "Map/map_params.h"
#include "Map/scroll_path_points.h"
#include "Map/scroll_path.h"
#include "types.h"
#include "Graphics/screen_point.h"

void SetMapWeatherPulseKiri(MapWeatherLayers *view, BOOL shown, s32 frames) {
    if (frames == -1) {
        frames = MAP_WEATHER_DEFAULT_FADE_FRAMES;
    }
    if (shown) {
        view->mPulseKiriOn = 1;
        FadeInMapWeatherPulseKiri(&view->mPulseKiri, frames);
    } else {
        view->mPulseKiriOn = 0;
        FadeOutMapWeatherPulseKiri(&view->mPulseKiri, frames);
    }
}

void SetMapWeatherKaze(MapWeatherSet *set, BOOL shown, s32 frames) {
    if (frames == -1) {
        frames = MAP_WEATHER_DEFAULT_FADE_FRAMES;
    }
    if (shown != 0) {
        set->mKazeOn = 1;
        StartMapWeatherKaze(&set->mKaze, frames);
    } else {
        set->mKazeOn = 0;
        StopMapWeatherKaze(&set->mKaze, frames);
    }
}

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

void StartMapWeatherWCircleAt(MapWeatherSet *set, ScreenPoint *point) {
    StartMapWeatherWCircle(&set->mWCircle);
    set->mWCircle.mFadeToBlack = FALSE;
    ScreenPoint center = *point;
    set->mWCircle.mCenter.x = center.mX;
    set->mWCircle.mCenter.y = center.mY;
}

void UpdateMapWeather(MapWeatherSet *set) {
    if (set->mUpdateDisabled == 0) {
        NopMapWeatherKomorebi(&set->mKomorebi);
        UpdateMapWeatherKiri3(&set->mKiri3);
        ScrollMapWeatherKiri(&set->mKiriWhite);
        ScrollMapWeatherKiri(&set->mKiriBlack);
        UpdateMapWeatherPulseKiri(&set->mPulseKiri);
        UpdateMapWeatherKaze(&set->mKaze);
        UpdateMapWeatherSandstorm(&set->mSandstorm);
        set->mWhiteSmoke.Update();
        set->mDarkGraySmoke.Update();
        set->mMagentaSmoke.Update();
        set->mGraySmoke.Update();
        UpdateMapWeatherWCircle(&set->mWCircle);
        UpdateMapWeatherNoise(&set->mNoise);
        UpdateMapWeatherKiriZentai(&set->mKiriZentai);
        UpdateWipeFileBuffers(set);
    }
}

void AnimateMapWeather(MapWeatherSet *set) {
    if (set->mUpdateDisabled == 0) {
        AnimateMapWeatherKomorebi(&set->mKomorebi);
        AnimateMapWeatherKiri3(&set->mKiri3);
        NopMapWeatherKiri(&set->mKiriWhite);
        NopMapWeatherKiri(&set->mKiriBlack);
        AnimateMapWeatherPulseKiri(&set->mPulseKiri);
        AnimateMapWeatherKaze(&set->mKaze);
        AnimateMapWeatherSandstorm(&set->mSandstorm);
        set->mWhiteSmoke.Animate();
        set->mDarkGraySmoke.Animate();
        set->mMagentaSmoke.Animate();
        set->mGraySmoke.Animate();
        NopMapWeatherWCircle(&set->mWCircle);
        AnimateMapWeatherNoise(&set->mNoise);
        AnimateMapWeatherKiriZentai(&set->mKiriZentai);
    }
}

// mLayersHidden hides all but the circle, noise and smoke.
void DrawMapWeather(MapWeatherSet *set) {
    DrawMapWeatherWCircle(&set->mWCircle);
    DrawMapWeatherNoise(&set->mNoise);
    set->mWhiteSmoke.Draw();
    set->mDarkGraySmoke.Draw();
    set->mMagentaSmoke.Draw();
    set->mGraySmoke.Draw();
    if (set->mLayersHidden == 0) {
        DrawMapWeatherKomorebi(&set->mKomorebi);
        DrawMapWeatherKiri3(&set->mKiri3);
        DrawMapWeatherKiri(&set->mKiriWhite);
        DrawMapWeatherKiri(&set->mKiriBlack);
        DrawMapWeatherPulseKiri(&set->mPulseKiri);
        DrawMapWeatherKaze(&set->mKaze);
        DrawMapWeatherSandstorm(&set->mSandstorm);
        DrawMapWeatherKiriZentai(&set->mKiriZentai);
    }
}
