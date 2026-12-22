#include "main/code_0205f738.h"

#pragma thumb on

void func_0205f738(Unk0205f738 *view, int shown, int frames) {
    if (frames == -1) {
        frames = MAP_WEATHER_DEFAULT_FADE_FRAMES;
    }
    if (shown) {
        view->mUnk_45 = 1;
        FadeInMapWeatherPulseKiri(&view->mPulseKiri, frames);
    } else {
        view->mUnk_45 = 0;
        FadeOutMapWeatherPulseKiri(&view->mPulseKiri, frames);
    }
}
