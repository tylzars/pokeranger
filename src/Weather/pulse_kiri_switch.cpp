#include "Weather/pulse_kiri_switch.h"
#include "Map/map.h"

#pragma thumb on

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
