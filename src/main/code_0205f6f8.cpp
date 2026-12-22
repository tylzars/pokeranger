#include "main/code_0205f6f8.h"
#include "main/code_0205f778.h"
#include "main/code_02047210.h"
#include "main/code_020346f0.h"

#pragma thumb on

void func_0205f6f8(Unk020519ccC *set, s32 shown, s32 frames) {
    if (frames == -1) {
        frames = MAP_WEATHER_DEFAULT_FADE_FRAMES;
    }
    if (shown != 0) {
        set->mUnk_0046 = 1;
        StartMapWeatherKaze(&set->mUnk_014c, frames);
    } else {
        set->mUnk_0046 = 0;
        StopMapWeatherKaze(&set->mUnk_014c, frames);
    }
}
