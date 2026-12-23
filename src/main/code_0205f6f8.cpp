#include "main/code_0205f6f8.h"
#include "main/code_0205f778.h"
#include "main/code_02047210.h"
#include "main/code_020346f0.h"

#pragma thumb on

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
