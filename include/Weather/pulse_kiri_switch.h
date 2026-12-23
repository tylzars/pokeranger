#pragma once

#include "types.h"
#include "Weather/map_weather_layers.h"
#include "Weather/map_weather_and_scroll_paths.h"

class MapWeatherLayers;

void SetMapWeatherPulseKiri(MapWeatherLayers *view, BOOL shown, s32 frames);
void SetMapWeatherKiriBlackLevel(MapWeatherLayers *view, s32 level);
void SetMapWeatherKiriBlackVisible(MapWeatherLayers *view, BOOL shown);
void SetMapWeatherKiriWhiteLevel(MapWeatherLayers *view, s32 level);
void SetMapWeatherKiriWhiteVisible(MapWeatherLayers *view, BOOL shown);
void SetMapWeatherKomorebiOffset(MapWeatherLayers *view, s32 offsetX, s32 offsetY);
void SetMapWeatherKomorebiLevel(MapWeatherLayers *view, s32 level);
