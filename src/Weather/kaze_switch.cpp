#include "Weather/kaze_switch.h"
#include "Weather/map_weather_layers.h"
#include "Map/map.h"
#include "Pokemon/states_fly_away_and_circle.h"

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
