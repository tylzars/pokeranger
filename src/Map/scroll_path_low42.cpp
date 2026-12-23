#include "Weather/map_weather_and_scroll_paths.h"
#include "Map/scroll_path_points.h"
#include "Weather/map_weather_layers.h"
#include "Map/scroll_path.h"
#include "Map/map.h"
#include "types.h"
#include "Graphics/screen_point.h"

#pragma thumb on

static ScrollPathNode gScrollPathNode = {gScrollPathPoints, NULL, NULL, 0};
static ScrollPathNode *gScrollPathRoots[2] = {&gScrollPathNode, NULL};
static ScrollPathSet gScrollPathSet = {gScrollPathRoots, NULL, 0, 0};

ScrollPathSet *GetScrollPathSet() {
    return &gScrollPathSet;
}
