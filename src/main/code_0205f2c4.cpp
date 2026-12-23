#include "main/code_0205f2c4.h"
#include "main/code_020db5d8.h"
#include "main/code_0205f778.h"
#include "main/code_0205ed84.h"
#include "main/code_02047210.h"
#include "main/code_020346f0.h"

#pragma thumb on

static ScrollPathNode gScrollPathNode = {(ScrollPathPoint *) &gScrollPathPoints, 0, 0, 0};
static ScrollPathNode *gScrollPathRoots[2] = {&gScrollPathNode, 0};
static ScrollPathSet gScrollPathSet = {gScrollPathRoots, 0, 0, 0};

void StartMapWeatherWCircleAt(MapWeatherSet *set, ScreenPoint *point) {
    StartMapWeatherWCircle(&set->mWCircle);
    set->mWCircle.mFadeToBlack = 0;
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
        ((MapWeatherSmokeWhite *) &set->mWhiteSmoke)->Update();
        ((MapWeatherSmokeWhite *) &set->mDarkGraySmoke)->Update();
        ((MapWeatherSmokeWhite *) &set->mMagentaSmoke)->Update();
        ((MapWeatherSmokeWhite *) &set->mGraySmoke)->Update();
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
        ((MapWeatherSmokeWhite *) &set->mWhiteSmoke)->Animate();
        ((MapWeatherSmokeWhite *) &set->mDarkGraySmoke)->Animate();
        ((MapWeatherSmokeWhite *) &set->mMagentaSmoke)->Animate();
        ((MapWeatherSmokeWhite *) &set->mGraySmoke)->Animate();
        NopMapWeatherWCircle(&set->mWCircle);
        AnimateMapWeatherNoise(&set->mNoise);
        AnimateMapWeatherKiriZentai(&set->mKiriZentai);
    }
}

void DrawMapWeather(MapWeatherSet *set) {
    DrawMapWeatherWCircle(&set->mWCircle);
    DrawMapWeatherNoise(&set->mNoise);
    ((MapWeatherSmokeWhite *) &set->mWhiteSmoke)->Draw();
    ((MapWeatherSmokeWhite *) &set->mDarkGraySmoke)->Draw();
    ((MapWeatherSmokeWhite *) &set->mMagentaSmoke)->Draw();
    ((MapWeatherSmokeWhite *) &set->mGraySmoke)->Draw();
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
