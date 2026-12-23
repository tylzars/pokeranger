#pragma once

#include "types.h"
#include "main/code_0205f778.h"
#include "main/code_0205f2c4.h"

class MapWeatherLayers;

void SetMapWeatherPulseKiri(MapWeatherLayers *view, BOOL shown, s32 frames);
void SetMapWeatherKiriBlackLevel(MapWeatherLayers *view, s32 level);
void SetMapWeatherKiriBlackVisible(MapWeatherLayers *view, BOOL shown);
void SetMapWeatherKiriWhiteLevel(MapWeatherLayers *view, s32 level);
void SetMapWeatherKiriWhiteVisible(MapWeatherLayers *view, BOOL shown);
void SetMapWeatherKomorebiOffset(MapWeatherLayers *view, s32 offsetX, s32 offsetY);
void SetMapWeatherKomorebiLevel(MapWeatherLayers *view, s32 level);
