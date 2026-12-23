#include "Weather/map_weather_and_scroll_paths.h"
#include "Map/scroll_path_points.h"
#include "Weather/map_weather_layers.h"
#include "Map/scroll_path.h"
#include "Map/map.h"
#include "types.h"
#include "Graphics/screen_point.h"

#pragma thumb on

static ScrollPathNode gScrollPathNode = {gScrollPathPoints, NULL, NULL, 0};
static ScrollPathNode *gScrollPathRoots[2] = {&gScrollPathNode, NULL};
static ScrollPathSet gScrollPathSet = {gScrollPathRoots, NULL, 0, 0};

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

ScrollPathSet *GetScrollPathSet() {
    return &gScrollPathSet;
}
