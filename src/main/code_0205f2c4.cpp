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

void func_0205f4e0(Unk020519ccC *set, Unk0205f2c4J *point) {
    StartMapWeatherWCircle(&set->mUnk_03c4);
    set->mUnk_03c4.mFadeToBlack = 0;
    Unk0205f2c4J center = *point;
    set->mUnk_03c4.mCenter.x = center.mUnk_00;
    set->mUnk_03c4.mCenter.y = center.mUnk_04;
}

void func_0205f42c(Unk020519ccC *set) {
    if (set->mUnk_0040 == 0) {
        NopMapWeatherKomorebi(&set->mUnk_0050);
        UpdateMapWeatherKiri3(&set->mUnk_007c);
        ScrollMapWeatherKiri(&set->mUnk_00a8);
        ScrollMapWeatherKiri(&set->mUnk_00e0);
        UpdateMapWeatherPulseKiri(&set->mUnk_0118);
        UpdateMapWeatherKaze(&set->mUnk_014c);
        UpdateMapWeatherSandstorm(&set->mUnk_0208);
        ((MapWeatherSmokeWhite *) &set->mUnk_0244)->Update();
        ((MapWeatherSmokeWhite *) &set->mUnk_02a4)->Update();
        ((MapWeatherSmokeWhite *) &set->mUnk_0304)->Update();
        ((MapWeatherSmokeWhite *) &set->mUnk_0364)->Update();
        UpdateMapWeatherWCircle(&set->mUnk_03c4);
        UpdateMapWeatherNoise(&set->mUnk_03e4);
        UpdateMapWeatherKiriZentai(&set->mUnk_0408);
        UpdateWipeFileBuffers(set);
    }
}

void func_0205f37c(Unk020519ccC *set) {
    if (set->mUnk_0040 == 0) {
        AnimateMapWeatherKomorebi(&set->mUnk_0050);
        AnimateMapWeatherKiri3(&set->mUnk_007c);
        NopMapWeatherKiri(&set->mUnk_00a8);
        NopMapWeatherKiri(&set->mUnk_00e0);
        AnimateMapWeatherPulseKiri(&set->mUnk_0118);
        AnimateMapWeatherKaze(&set->mUnk_014c);
        AnimateMapWeatherSandstorm(&set->mUnk_0208);
        ((MapWeatherSmokeWhite *) &set->mUnk_0244)->Animate();
        ((MapWeatherSmokeWhite *) &set->mUnk_02a4)->Animate();
        ((MapWeatherSmokeWhite *) &set->mUnk_0304)->Animate();
        ((MapWeatherSmokeWhite *) &set->mUnk_0364)->Animate();
        NopMapWeatherWCircle(&set->mUnk_03c4);
        AnimateMapWeatherNoise(&set->mUnk_03e4);
        AnimateMapWeatherKiriZentai(&set->mUnk_0408);
    }
}

void func_0205f2cc(Unk020519ccC *set) {
    DrawMapWeatherWCircle(&set->mUnk_03c4);
    DrawMapWeatherNoise(&set->mUnk_03e4);
    ((MapWeatherSmokeWhite *) &set->mUnk_0244)->Draw();
    ((MapWeatherSmokeWhite *) &set->mUnk_02a4)->Draw();
    ((MapWeatherSmokeWhite *) &set->mUnk_0304)->Draw();
    ((MapWeatherSmokeWhite *) &set->mUnk_0364)->Draw();
    if (set->mUnk_0041 == 0) {
        DrawMapWeatherKomorebi(&set->mUnk_0050);
        DrawMapWeatherKiri3(&set->mUnk_007c);
        DrawMapWeatherKiri(&set->mUnk_00a8);
        DrawMapWeatherKiri(&set->mUnk_00e0);
        DrawMapWeatherPulseKiri(&set->mUnk_0118);
        DrawMapWeatherKaze(&set->mUnk_014c);
        DrawMapWeatherSandstorm(&set->mUnk_0208);
        DrawMapWeatherKiriZentai(&set->mUnk_0408);
    }
}

ScrollPathSet *GetScrollPathSet() {
    return &gScrollPathSet;
}
