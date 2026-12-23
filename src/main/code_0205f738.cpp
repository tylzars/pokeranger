#include "main/code_0205f738.h"
#include "main/code_02047210.h"

#pragma thumb on

void SetMapWeatherPulseKiri(MapWeatherLayers *view, int shown, int frames) {
    if (frames == -1) {
        frames = MAP_WEATHER_DEFAULT_FADE_FRAMES;
    }
    if (shown) {
        view->mPulseKiriOn = 1;
        FadeInMapWeatherPulseKiri((PulseKiriView *) &view->mPulseKiri, frames);
    } else {
        view->mPulseKiriOn = 0;
        FadeOutMapWeatherPulseKiri((PulseKiriView *) &view->mPulseKiri, frames);
    }
}
